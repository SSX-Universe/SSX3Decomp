#include "common.h"
#include "filesys.h"
#include "mutex.h"
#include "realmem.h"
#include "string.h"
#include "synctask.h"
#include "thread.h"

// This unit's .data: the disc path prefix FILESYS_setcurrentpath recognises, and the next operation number (1 to
// 0xFFFFF, unnamed).
const char* hostroot[1] = { "cd:" };
int D_00450C0C = 1;

// The per-name size FILESYS_overhead adds 12 bytes to (unnamed global; 0x00450C5C).

// Take a free operation and a free open-file slot (PSP names and signatures; realcore/file/ps2/filesys and
// realcore/file/ps2/filesys).
FILEOPERATION_def* reserveop();
HANDLE_def* reservehandle();
// Reports a failed operation (PSP name and signature).
void iFILE_perror(FILEOPERATION_def* fop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);
#ifdef SKIP_ASM
// Allocates the file system's memory and sets it up (FILESYS_initadr). Returns 0 if it was already set up.
int FILESYS_init(int handles, int names, int ops)
{
    if (gFileDevice.Unknown00 == 0) {
        pFileDeviceMem[0] = gFileSysOpts.malloc(D_00495D28, FILESYS_overhead(handles, names, ops), 0x100);
        return FILESYS_initadr(handles, names, ops, pFileDeviceMem[0]);
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
// Nonzero when the file name table is used (unnamed global).

// Sets up the file system in buffer (FILESYS_overhead bytes) for the given numbers of open files, file names and
// operations (0 picks 16, 1000 and 32). Returns 1, or 0 if it was already set up.
int FILESYS_initadr(int handles, int names, int ops, void* buffer)
{
    int nameTable;
    if (handles == 0) {
        handles = 16;
    }
    if (names == 0) {
        names = 1000;
    }
    if (ops == 0) {
        ops = 32;
    }
    if (gFileDevice.Unknown00 == 0) {
        gFileDevice.Unknown00 = ops;
        gFileDevice.Unknown08 = 0xFF;
        gFileDevice.Unknown04 = handles;
        MUTEX_create(&gFileDevice.Unknown14);
        gFileDevice.Unknown28 = (FILEOPERATION_def*)buffer;
        MEM_fill(gFileDevice.Unknown28, 0, FILESYS_overhead(handles, names, ops));
        gFileDevice.Unknown2C = (char*)(gFileDevice.Unknown28 + gFileDevice.Unknown00);
        if (cdoptions.MediaMode != 0) {
            nameTable = CDVD_init(names, gFileDevice.Unknown2C + gFileDevice.Unknown04 * 0x110);
        } else {
            nameTable = 0;
        }
        FILEDEV_init(handles, nameTable);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_overhead);
#ifdef SKIP_ASM
int FILESYS_overhead(int handles, int names, int ops)
{
    if (handles == 0) {
        handles = 16;
    }
    if (names == 0) {
        names = 1000;
    }
    if (ops == 0) {
        ops = 32;
    }
    // 0x110 is the PS2 HANDLE_def's size; each name takes cdoptions.NameLength + 12 bytes.
    return ops * sizeof(FILEOPERATION_def) + handles * 0x110 + names * (cdoptions.NameLength + 12) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_restore);
#ifdef SKIP_ASM
// Shuts the file system down: frees and closes the added big files, destroys the lock, clears the state and frees
// the memory in pFileDeviceMem.
void FILESYS_restore()
{
    FILEBIG_def* big;

    CDVD_restore();
    for (big = gFileDevice.Unknown34; big != 0; big = big->next) {
        gFileSysOpts.free(big->header);
        FILESYS_closesync(big->handle->info.fh, 0);
    }
    MUTEX_destroy(&gFileDevice.Unknown14);
    MEM_clear(&gFileDevice, sizeof(gFileDevice));
    if (pFileDeviceMem[0] != 0) {
        gFileSysOpts.free(pFileDeviceMem[0]);
        pFileDeviceMem[0] = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
// An operation's status (1 when it succeeded, 0 while it is pending), or -3 if op is not a live operation.
int FILESYS_opstatus(int op)
{
    if (!OPVALID(op)) {
        return -3;
    }
    return gFileDevice.Unknown28[((OP_def*)&op)->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
// An operation's error code.
int FILESYS_operror(int op)
{
    return gFileDevice.Unknown28[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
// An operation's userdata.
void* FILESYS_opuserdata(int op)
{
    return gFileDevice.Unknown28[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &gFileDevice.Unknown28[((OP_def*)&op)->sep.index];
    fop->callback = callback;
    if (fop->status != 0) {
        callback(op, fop->status, fop->userdata);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);
#ifdef SKIP_ASM
// Changes an operation's priority. A queued operation that hasn't started is moved to its new place in the queue
// (kept in priority order, lowest value first).
void FILESYS_priorityop(int op, int priority)
{
    FILEOPERATION_def* fop = &gFileDevice.Unknown28[((OP_def*)&op)->sep.index];
    FILEOPERATION_def* prev;
    int old;
    if (!OPVALID(op)) {
        return;
    }
    MUTEX_lock(&gFileDevice.Unknown14);
    old = fop->priority;
    fop->priority = priority;
    if (gFileDevice.Unknown0C >= 2 && fop != gFileDevice.Unknown24 && fop->status == 0 && old != priority) {
        FILEOPERATION_def* cur = gFileDevice.Unknown30;
        prev = 0;
        if (cur != 0 && cur != fop) {
            prev = cur;
            while ((cur = prev->next) != 0 && cur != fop) {
                prev = cur;
            }
        }
        if (prev != 0) {
            prev->next = fop->next;
        } else {
            gFileDevice.Unknown30 = fop->next;
        }
        prev = 0;
        for (fop->next = gFileDevice.Unknown30; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            gFileDevice.Unknown30 = fop;
        }
    }
    MUTEX_unlock(&gFileDevice.Unknown14);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);
#ifdef SKIP_ASM
// Marks a live operation cancelled (closes and big-file removals can't be cancelled).
void FILESYS_cancelop(int op)
{
    if (OPVALID(op)) {
        switch (((OP_def*)&op)->sep.type) {
        case FOPTYPE_close:
        case FOPTYPE_delbig:
            break;
        default:
            gFileDevice.Unknown28[((OP_def*)&op)->sep.index].cancelled = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);
#ifdef SKIP_ASM
// Waits for an operation to finish, running the synchronous tasks on the main thread and yielding elsewhere.
// Returns its status, or -3 if op is not (or stops being) a live operation.
int FILESYS_waitop(int op)
{
    FILEOPERATION_def* fop = &gFileDevice.Unknown28[((OP_def*)&op)->sep.index];
    if (!OPVALID(op)) {
        return -3;
    }
    if (fop->status == 0) {
        do {
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            } else {
                THREAD_yield(1);
            }
            if (!OPVALID(op)) {
                return -3;
            }
        } while (fop->status == 0);
    }
    return fop->status;
}
#endif

// GCC puts string constants on 8-byte boundaries; the included asm string isn't, so it follows hostroot's "cd:"
// 8-aligned here. Goes away when the strings are written in C.
__asm__(".section .rodata\n.align 3\n.section .text");
INCLUDE_RODATA("realcore/file/ps2/filesys", D_00495D28);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
// The operation table (unnamed global), declared without a size so it is reached by its address, not $gp.
extern FILEOPERATION_def* D_00519AD8[];

void freehandle(HANDLE_def* handle);
void freeop(FILEOPERATION_def* op);

// Finishes an operation and returns its result: the handle for an open or addbig, the byte count for a read or
// write (a write past the end grows the file), the value for a size or exist, else the status. A failed open or
// addbig frees its handle.
int FILESYS_completeop(int op)
{
    FILEOPERATION_def* fop = &D_00519AD8[0][((OP_def*)&op)->sep.index];
    int result = 0;
    switch (fop->status) {
    case 0:
        break;
    case 1:
        switch (fop->op.sep.type) {
        case FOPTYPE_open:
        case FOPTYPE_addbig:
            result = (int)fop->handle;
            break;
        case FOPTYPE_close:
        case FOPTYPE_null:
        case FOPTYPE_delbig:
            result = fop->status;
            break;
        case FOPTYPE_size:
        case FOPTYPE_exist:
            result = fop->value;
            break;
        case FOPTYPE_read:
            result = fop->amount;
            break;
        case FOPTYPE_write: {
            int end;
            result = fop->amount;
            end = result + fop->value;
            if (fop->handle->length < end) {
                fop->handle->length = end;
            }
            break;
        }
        }
        break;
    case -1:
    case -2:
        switch (fop->op.sep.type) {
        case FOPTYPE_open:
        case FOPTYPE_addbig:
            freehandle(fop->handle);
            break;
        }
        break;
    }
    freeop(fop);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_exists);
#ifdef SKIP_ASM
// Queues a check that name exists.
int FILESYS_exists(const char* name, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_exist;
    fop->userdata = userdata;
    fop->value = 1;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = 2;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, 0x100);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);
#ifdef SKIP_ASM
// Queues an open of name. mode goes in the operation's value (bit 0: also look in the added big files).
int FILESYS_open(const char* name, int mode, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_open;
    fop->userdata = userdata;
    fop->value = mode;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = 2;
        iFILE_perror(fop);
    }
    strncpy(fop->handle->name, name, 0x100);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails with error 3 (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = gFileDevice.Unknown34;
    fop->op.sep.type = FOPTYPE_close;
    fop->priority = priority;
    fop->userdata = userdata;
    fop->handle = (HANDLE_def*)handle;
    while (big != 0) {
        if (big->handle == (HANDLE_def*)handle) {
            // The PSP build reports this with REAL_abortmessage first.
            fop->error = 3;
            iFILE_perror(fop);
            break;
        }
        big = big->next;
    }
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);
#ifdef SKIP_ASM
// Queues a read of size bytes at offset, cut short at the end of the file.
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_read;
    fop->userdata = userdata;
    fop->priority = priority;
    if (handle == 0) {
        fop->error = 6;
        iFILE_perror(fop);
    }
    fop->handle = (HANDLE_def*)handle;
    if (fop->handle->length < offset + size) {
        size = fop->handle->length - offset;
    }
    fop->amount = size;
    fop->data = data;
    fop->value = offset;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);
#ifdef SKIP_ASM
// Queues a write of size bytes at offset.
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_write;
    fop->userdata = userdata;
    if (handle == 0) {
        // The PSP build reports this with REAL_abortmessage first.
        fop->error = 6;
        iFILE_perror(fop);
    }
    fop->handle = (HANDLE_def*)handle;
    fop->priority = priority;
    fop->amount = size;
    fop->value = offset;
    fop->data = data;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);
#ifdef SKIP_ASM
// Finds an open file's size. Nothing is queued: the operation finishes at once with the length as its value.
int FILESYS_size(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_size;
    fop->userdata = userdata;
    fop->priority = priority;
    if (handle != 0) {
        fop->value = ((HANDLE_def*)handle)->length;
        fop->status = 1;
    } else {
        // The PSP build reports this with REAL_abortmessage first.
        fop->error = 6;
        iFILE_perror(fop);
    }
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_null);
#ifdef SKIP_ASM
// Queues an operation that does nothing (FOPTYPE_null); handle is not used.
int FILESYS_null(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->userdata = userdata;
    fop->priority = priority;
    fop->op.sep.type = FOPTYPE_null;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);
#ifdef SKIP_ASM
// The read of a big file's header finished. A header longer than what was read is read again in full; else the big
// file joins the list and the addbig operation runs.
void iFILE_addbigreadcallback(int op, int result, void* userdata)
{
    FILEOPERATION_def* fop = &gFileDevice.Unknown28[((OP_def*)&op)->sep.index];
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = fop->priority;
    int size;

    big->fop->handle = big->handle = fop->handle;
    FILESYS_completeop(op);
    if (!BIG_typeofheader(big->header)) {
        gFileSysOpts.free(big->header);
    }
    size = BIG_sizeofheader(big->header);
    if (size > big->headersize) {
        gFileSysOpts.free(big->header);
        big->headersize = size;
        big->header = gFileSysOpts.malloc(D_00495D68, size, big->memflags);
        op = FILESYS_read(reinterpret_cast<int>(big->handle), 0, big->header, size, priority, big);
        FILESYS_callbackop(op, iFILE_addbigreadcallback);
    } else {
        big->next = gFileDevice.Unknown34;
        gFileDevice.Unknown34 = big;
        iFILESYS_ExecCommand(big->fop);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);
#ifdef SKIP_ASM
// The open of a big file finished: reads its header, or fails the addbig operation with error 4.
void iFILE_addbigopencallback(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    int priority = gFileDevice.Unknown28[((OP_def*)&op)->sep.index].priority;
    int handle = FILESYS_completeop(op);

    if (result != 1) {
        big->fop->error = 4;
        iFILESYS_ExecCommand(big->fop);
    } else {
        op = FILESYS_read(handle, 0, big->header, 0x800, priority, big);
        FILESYS_callbackop(op, iFILE_addbigreadcallback);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);
#ifdef SKIP_ASM
// Queues adding a big file. A name already added reuses its handle. Returns the operation (for a name already
// added, retail returns the operation's address instead).
int FILESYS_addbig(const char* name, int memFlags, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.Unknown34;
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_addbig;
    fop->userdata = userdata;
    fop->priority = priority;
    while (big != 0) {
        if (strncmp(name, big->handle->name, 0x100) == 0) {
            fop->handle = big->handle;
            iFILESYS_ExecCommand(fop);
            return reinterpret_cast<int>(fop);
        }
        big = big->next;
    }
    big = reinterpret_cast<FILEBIG_def*>(gFileSysOpts.malloc(name, sizeof(FILEBIG_def), memFlags));
    big->fop = fop;
    big->headersize = 0x800;
    big->memflags = memFlags;
    big->header = gFileSysOpts.malloc(D_00495D68, 0x800, memFlags);
    FILESYS_callbackop(FILESYS_open(name, 1, priority, big), iFILE_addbigopencallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_delbigclosecallback);
#ifdef SKIP_ASM
void iFILE_delbigclosecallback(int op, int result, void* userdata)
{
    FILESYS_completeop(op);
    iFILESYS_ExecCommand((struct FILEOPERATION_def*)userdata);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);
#ifdef SKIP_ASM
// Removes an added big file: queues the close of its handle, and when the close finishes runs the delbig operation
// (iFILE_delbigclosecallback). Fails (status -2, error 8) while a file inside it is open; error 7 means handle is itself a member of a big
// file and error 5 that it is not an added big file. Returns the delbig
// operation.
int FILESYS_delbig(int handle, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.Unknown34;
    FILEBIG_def* prevBig = 0;
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = (HANDLE_def*)gFileDevice.Unknown2C;
    int i;
    fop->op.sep.type = FOPTYPE_delbig;
    fop->userdata = userdata;
    fop->priority = priority;
    if (((HANDLE_def*)handle)->bigoffset != 0) {
        fop->error = 7;
    }
    for (i = 0; i < gFileDevice.Unknown04; i++, file++) {
        if (file != 0 && file->bigoffset != 0 && file->info.pBig->handle == (HANDLE_def*)handle) {
            fop->status = -2;
            fop->error = 8;
            break;
        }
    }
    while (big != 0 && big->handle != (HANDLE_def*)handle) {
        prevBig = big;
        big = big->next;
    }
    if (big == 0) {
        fop->error = 5;
    }
    if (prevBig != 0) {
        prevBig->next = big->next;
    } else {
        gFileDevice.Unknown34 = gFileDevice.Unknown34->next;
    }
    gFileSysOpts.free(big->header);
    gFileSysOpts.free(big);
    FILESYS_callbackop(FILESYS_close(handle, priority, fop), iFILE_delbigclosecallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);
#ifdef SKIP_ASM
// Runs atom(priority, data) with the file system's priority limit (Unknown08) raised to priority, then restores
// the limit and starts any operation that can now run.
int FILESYS_atomic(FILESYS_ATOM atom, int flags, int priority, void* data)
{
    int oldLimit = gFileDevice.Unknown08;
    int result;
    gFileDevice.Unknown08 = priority;
    result = atom(priority, data);
    gFileDevice.Unknown08 = oldLimit;
    iFILESYS_ExecCommand(0);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);
#ifdef SKIP_ASM
// Sets the priority limit (Unknown08) and starts any operation that can now run.
void FILESYS_setminpriority(int priority)
{
    gFileDevice.Unknown08 = priority;
    iFILESYS_ExecCommand(0);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    int length = strlen(hostdevice);

    if (strncmp(path, hostroot[0], 3) == 0) {
        if ((availablefilesystems & 3) == 2) {
            return;
        }
        currentfilesystem = 1;
        path += 3;
    } else if (strncmp(path, hostdevice, length) == 0) {
        if (!(availablefilesystems & 2)) {
            return;
        }
        currentfilesystem = 2;
        path += length;
    }
    strcpy(currentdirectory, path);
    if (currentdirectory[0xFF] == 0) {
        int end = strlen(currentdirectory);
        if (end > 0 && currentdirectory[end - 1] != '/') {
            strcat(currentdirectory, D_00495D78);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);
#ifdef SKIP_ASM
// Copies the current directory (at most 0x100 characters).
void FILESYS_getcurrentpath(char* dest)
{
    strncpy(dest, currentdirectory, 0x100);
}
#endif

INCLUDE_RODATA("realcore/file/ps2/filesys", D_00495D68);

INCLUDE_RODATA("realcore/file/ps2/filesys", D_00495D78);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);
#ifdef SKIP_ASM
// Queues command (if not null) by priority, then, unless an operation is running or the system is paused (Unknown10),
// starts the first queued operation whose priority is within Unknown08. Opens and existence checks look the file
// up on the device and in the added big files as FILESYS_bypassqueuefileinfo does; reads and writes go to the
// device (a read of a big file's member reads the big file at its offset). Operations that finish here report
// through iFILESYS_CommandCompleteCallback.
void iFILESYS_ExecCommand(FILEOPERATION_def* command)
{
    FILEOPERATION_def* prev;
    MUTEX_lock(&gFileDevice.Unknown14);
    if (command != 0) {
        prev = 0;
        for (command->next = gFileDevice.Unknown30; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            gFileDevice.Unknown30 = command;
        }
        gFileDevice.Unknown0C++;
    }
    if (gFileDevice.Unknown24 != 0 || gFileDevice.Unknown10 != 0) {
        MUTEX_unlock(&gFileDevice.Unknown14);
        return;
    }
    command = gFileDevice.Unknown30;
    if (command != 0 && command->priority <= gFileDevice.Unknown08) {
        gFileDevice.Unknown30 = command->next;
        gFileDevice.Unknown0C--;
    } else {
        command = 0;
    }
    gFileDevice.Unknown24 = command;
    MUTEX_unlock(&gFileDevice.Unknown14);
    if (command == 0) {
        return;
    }
    if (command->cancelled) {
        iFILESYS_CommandCompleteCallback(0);
        return;
    }
    switch (command->op.sep.type) {
    case FOPTYPE_open:
    case FOPTYPE_exist: {
        char bigName[0x100];
        char memberName[0x100];
        int offset;
        int size;
        int found;
        int type;
        FILEBIG_def* big;
        memberName[0] = 0;
        if (strchr(command->handle->name, '|') != 0) {
            if (command->handle->name[0] == '|') {
                type = 2;
            } else {
                int length = strchr(command->handle->name, '|') - command->handle->name;
                type = 4;
                bigName[0] = 0;
                strncpy(bigName, command->handle->name, length);
                bigName[length] = 0;
            }
            strcpy(memberName, strchr(command->handle->name, '|') + 1);
        } else {
            type = 1;
            if (command->value & 1) {
                type |= 2;
                strcpy(memberName, command->handle->name);
            }
        }
        found = 0;
        if (type & 1) {
            if (FILEDEV_open(command->handle->name, command->value, &command->handle->info.fh) != 0) {
                found = 1;
                if ((int)command->op.sep.type == FOPTYPE_exist) {
                    FILEDEV_close(command->handle->info.fh);
                } else {
                    command->handle->length = FILEDEV_getsize(command->handle->info.fh);
                    command->handle->Unknown0C = FILEDEV_getstartsector(command->handle->info.fh);
                }
            }
        }
        if (!found && (type & 6)) {
            big = gFileDevice.Unknown34;
            while (big != 0 && !found) {
                if ((type & 4) && strcmp(big->handle->name, bigName) != 0) {
                    big = big->next;
                    continue;
                }
                if (BIG_locateentryz(big->header, memberName, 0, &offset, &size) != 0) {
                    found = 1;
                    command->handle->info.pBig = big;
                    command->handle->length = size;
                    command->handle->bigoffset = offset;
                }
                big = big->next;
            }
        }
        if ((int)command->op.sep.type == FOPTYPE_exist) {
            freehandle(command->handle);
            command->value = found;
        }
        iFILESYS_CommandCompleteCallback(found);
        break;
    }
    case FOPTYPE_close:
        command->error = 1;
        if (command->handle != 0) {
            if (command->handle->bigoffset == 0) {
                command->error = FILEDEV_close(command->handle->info.fh);
            } else {
                command->error = 0;
            }
            freehandle(command->handle);
            command->handle = 0;
        }
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    case FOPTYPE_read:
        if (command->amount > 0) {
            if (command->handle->bigoffset != 0) {
                FILEDEV_readreq(command->handle->info.pBig->handle->info.fh, command->data,
                              command->handle->bigoffset + command->value, command->amount);
            } else {
                FILEDEV_readreq(command->handle->info.fh, command->data, command->value, command->amount);
            }
        } else {
            iFILESYS_CommandCompleteCallback(1);
        }
        break;
    case FOPTYPE_write:
        FILEDEV_write(command->handle->info.fh, command->data, command->value, command->amount);
        break;
    case FOPTYPE_size:
        command->value = command->handle->length;
        iFILESYS_CommandCompleteCallback(1);
        break;
    case FOPTYPE_null:
    case FOPTYPE_addbig:
    case FOPTYPE_delbig:
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);
#ifdef SKIP_ASM
// Finishes the running operation: sets its status (1, -2 on failure, -1 if cancelled), calls its callback and,
// when no completion is still being handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    gFileDevice.Unknown10++;
    fop = gFileDevice.Unknown24;
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = -1;
        } else {
            fop->status = success ? 1 : -2;
        }
        gFileDevice.Unknown24 = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        gFileDevice.Unknown10--;
        if (gFileDevice.Unknown10 == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILE_printinfo__Fv);
#ifdef SKIP_ASM
void FILE_printinfo() {}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);
#ifdef SKIP_ASM
// The added big files (unnamed; 0x34 into the file system's state).
extern FILEBIG_def* D_00519AE4;

// Finds a file without queueing an operation and stores its size in info. The name is either a plain file, which
// is looked for on the device (when flags has bit 0) and then in the added big files, or "big|member" (or
// "|member" for any big file). Returns 1 if it was found.
int FILESYS_bypassqueuefileinfo(const char* fileName, int flags, tFileInfo* info)
{
    char bigName[0x100];
    char memberName[0x100];
    int fd;
    int offset;
    int size;
    int found = 0;
    int type;
    FILEBIG_def* big;
    info->Size = 0;
    memberName[0] = 0;
    if (strchr(fileName, '|') != 0) {
        if (fileName[0] == '|') {
            type = 2;
        } else {
            int length = strchr(fileName, '|') - fileName;
            type = 4;
            strncpy(bigName, fileName, length);
            bigName[length] = 0;
        }
        strcpy(memberName, strchr(fileName, '|') + 1);
    } else {
        type = 1;
        if (flags & 1) {
            type |= 2;
            strcpy(memberName, fileName);
        }
    }
    if (type & 1) {
        if (FILEDEV_open(fileName, flags, &fd) != 0) {
            found = 1;
            info->Size = FILEDEV_getsize(fd);
            FILEDEV_close(fd);
        }
    }
    if (found) {
        return found;
    }
    if (type & 6) {
        big = D_00519AE4;
        while (big != 0 && !found) {
            if ((type & 4) && strcmp(big->handle->name, bigName) != 0) {
                big = big->next;
                continue;
            }
            if (BIG_locateentryz(big->header, memberName, 0, &offset, &size) != 0) {
                found = 1;
                info->Size = size;
            }
            big = big->next;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_perror__FP17FILEOPERATION_def);
#ifdef SKIP_ASM
// Reports a failed operation; empty in retail.
void iFILE_perror(FILEOPERATION_def*)
{
}
#endif

// The next operation's use count, 1 to 0xFFFFF (the PSP build's static opcount in reserveop). An unknown-size
// array so this -G8 unit addresses it with lui/%lo, as the retail code does.

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop__Fv);
#ifdef SKIP_ASM
// Takes a free operation slot and gives it a new handle (PSP name and signature).
FILEOPERATION_def* reserveop()
{
    int i;

    MUTEX_lock(&gFileDevice.Unknown14);
    for (i = 0; i < gFileDevice.Unknown00; i++) {
        if ((FILEOPTYPE)gFileDevice.Unknown28[i].op.sep.type == FOPTYPE_unused) {
            gFileDevice.Unknown28[i].op.sep.type = FOPTYPE_used;
            gFileDevice.Unknown28[i].op.sep.index = i;
            gFileDevice.Unknown28[i].op.sep.count = D_00450C0C++;
            if (D_00450C0C > 0xFFFFF) {
                D_00450C0C = 1;
            }
            break;
        }
    }
    MUTEX_unlock(&gFileDevice.Unknown14);
    if (i == gFileDevice.Unknown00) {
        // The PSP build reports this with REAL_abortmessage first.
        for (;;) {
        }
    }
    return &gFileDevice.Unknown28[i];
}
#endif

// The file system's mutex (D_00519AC4), declared without a size so it is reached by its address, not $gp.
extern MUTEX D_00519AC4[];

INCLUDE_ASM("realcore/file/ps2/filesys", freeop__FP17FILEOPERATION_def);
#ifdef SKIP_ASM
// Clears the operation so it can be reserved again (reserveop).
void freeop(FILEOPERATION_def* op)
{
    MUTEX_lock(D_00519AC4);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    MUTEX_unlock(D_00519AC4);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle__Fv);
#ifdef SKIP_ASM
// Takes a free open-file slot (PSP name and signature).
HANDLE_def* reservehandle()
{
    int i;

    MUTEX_lock(&gFileDevice.Unknown14);
    for (i = 0; i < gFileDevice.Unknown04; i++) {
        if (((HANDLE_def*)gFileDevice.Unknown2C)[i].info.fh == 0) {
            ((HANDLE_def*)gFileDevice.Unknown2C)[i].info.fh = 1;
            break;
        }
    }
    MUTEX_unlock(&gFileDevice.Unknown14);
    if (i == gFileDevice.Unknown04) {
        // The PSP build reports this with REAL_abortmessage first.
        for (;;) {
        }
    }
    return &((HANDLE_def*)gFileDevice.Unknown2C)[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", freehandle__FP10HANDLE_def);
#ifdef SKIP_ASM
// Returns a handle to the pool by clearing it.
void freehandle(HANDLE_def* handle)
{
    MUTEX_lock(D_00519AC4);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    MUTEX_unlock(D_00519AC4);
}
#endif
