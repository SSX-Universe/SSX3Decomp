#include "common.h"
#include "filesys.h"
#include "mutex.h"
#include "realmem.h"
#include "string.h"
#include "synctask.h"
#include "thread.h"

// The per-name size FILESYS_overhead adds 12 bytes to (unnamed global; 0x00450C5C).
extern int D_00450C5C;

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
struct HANDLE_def;

// A big file added with FILESYS_addbig (layout partly known).
struct tUnknownBigFile {
    /* 0x00 */ void* Unknown00; // the big file's header
    /* 0x04 */ char pad04[0x8];
    /* 0x0C */ HANDLE_def* Unknown0C; // the big file's own handle; its name is at 0x10
    /* 0x10 */ int Unknown10;
    /* 0x14 */ tUnknownBigFile* Unknown14; // the next big file
};

// The file system's state (unnamed static; 0x00519AB0). The PSP build keeps the same layout at 0x00257B48.
struct tUnknown00519AB0 {
    /* 0x00 */ int Unknown00;   // operation slots (FILESYS_initadr's ops)
    /* 0x04 */ int Unknown04;   // open-file slots (FILESYS_initadr's handles)
    /* 0x08 */ int Unknown08;   // set to 0xFF at init
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ MUTEX Unknown14; // the file system lock
    /* 0x24 */ FILEOPERATION_def* Unknown24; // the operation being run
    /* 0x28 */ FILEOPERATION_def* Unknown28; // Unknown00 operations, then Unknown04 handles
    /* 0x2C */ char* Unknown2C;  // Unknown04 0x110-byte HANDLE_defs
    /* 0x30 */ FILEOPERATION_def* Unknown30; // queued operations, by priority
    /* 0x34 */ tUnknownBigFile* Unknown34;  // the added big files (D_00519AE4)
};
extern tUnknown00519AB0 D_00519AB0;

// Whether op is a live operation's handle: its slot's handle has the same count and type (PSP name).
static inline int OPVALID(int op)
{
    int valid = 0;
    if (op != 0 && (op & 0xFFFFF) == (D_00519AB0.Unknown28[((OP_def*)&op)->sep.index].op.id & 0xFFFFF)) {
        valid = 1;
    }
    return valid;
}

// Nonzero when the file name table is used (unnamed global).
extern int D_00450C60;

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
    if (D_00519AB0.Unknown00 == 0) {
        D_00519AB0.Unknown00 = ops;
        D_00519AB0.Unknown08 = 0xFF;
        D_00519AB0.Unknown04 = handles;
        MUTEX_create(&D_00519AB0.Unknown14);
        D_00519AB0.Unknown28 = (FILEOPERATION_def*)buffer;
        MEM_fill(D_00519AB0.Unknown28, 0, FILESYS_overhead(handles, names, ops));
        D_00519AB0.Unknown2C = (char*)(D_00519AB0.Unknown28 + D_00519AB0.Unknown00);
        if (D_00450C60 != 0) {
            nameTable = func_003E4040(names, D_00519AB0.Unknown2C + D_00519AB0.Unknown04 * 0x110);
        } else {
            nameTable = 0;
        }
        func_003E3020(handles, nameTable);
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
    // 0x110 is the PS2 HANDLE_def's size; each name takes D_00450C5C + 12 bytes.
    return ops * sizeof(FILEOPERATION_def) + handles * 0x110 + names * (D_00450C5C + 12) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_restore);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DCF10);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DCF40);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);
#ifdef SKIP_ASM
// Changes an operation's priority. A queued operation that hasn't started is moved to its new place in the queue
// (kept in priority order, lowest value first).
void FILESYS_priorityop(int op, int priority)
{
    FILEOPERATION_def* fop = &D_00519AB0.Unknown28[((OP_def*)&op)->sep.index];
    FILEOPERATION_def* prev;
    int old;
    if (!OPVALID(op)) {
        return;
    }
    MUTEX_lock(&D_00519AB0.Unknown14);
    old = fop->priority;
    fop->priority = priority;
    if (D_00519AB0.Unknown0C >= 2 && fop != D_00519AB0.Unknown24 && fop->status == 0 && old != priority) {
        FILEOPERATION_def* cur = D_00519AB0.Unknown30;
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
            D_00519AB0.Unknown30 = fop->next;
        }
        prev = 0;
        for (fop->next = D_00519AB0.Unknown30; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            D_00519AB0.Unknown30 = fop;
        }
    }
    MUTEX_unlock(&D_00519AB0.Unknown14);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);
#ifdef SKIP_ASM
// Waits for an operation to finish, running the synchronous tasks on the main thread and yielding elsewhere.
// Returns its status, or -3 if op is not (or stops being) a live operation.
int FILESYS_waitop(int op)
{
    FILEOPERATION_def* fop = &D_00519AB0.Unknown28[((OP_def*)&op)->sep.index];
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

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
// An open file (PSP name). On the PS2 only length (0x4) is known; the PSP build has a data pointer before it.
struct HANDLE_def {
    /* 0x000 */ tUnknownBigFile* Unknown0; // the big file this file is in
    /* 0x004 */ int length;
    /* 0x008 */ int Unknown8; // nonzero while the handle is in use
    /* 0x00C */ char UnknownC[0x104];
};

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

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DD878);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);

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
FILEOPERATION_def* reserveop();

// Removes an added big file: queues the close of its handle, and when the close finishes runs the delbig operation
// (iFILE_delbigclosecallback). Fails (status -2, error 8) while a file inside it is open. Returns the delbig
// operation.
int FILESYS_delbig(int handle, int priority, void* userdata)
{
    tUnknownBigFile* big = D_00519AB0.Unknown34;
    tUnknownBigFile* prevBig = 0;
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = (HANDLE_def*)D_00519AB0.Unknown2C;
    int i;
    fop->op.sep.type = FOPTYPE_delbig;
    fop->userdata = userdata;
    fop->priority = priority;
    if (((HANDLE_def*)handle)->Unknown8 != 0) {
        fop->error = 7;
    }
    for (i = 0; i < D_00519AB0.Unknown04; i++, file++) {
        if (file != 0 && file->Unknown8 != 0 && file->Unknown0->Unknown0C == (HANDLE_def*)handle) {
            fop->status = -2;
            fop->error = 8;
            break;
        }
    }
    while (big != 0 && big->Unknown0C != (HANDLE_def*)handle) {
        prevBig = big;
        big = big->Unknown14;
    }
    if (big == 0) {
        fop->error = 5;
    }
    if (prevBig != 0) {
        prevBig->Unknown14 = big->Unknown14;
    } else {
        D_00519AB0.Unknown34 = D_00519AB0.Unknown34->Unknown14;
    }
    D_00450C10.free(big->Unknown00);
    D_00450C10.free(big);
    FILESYS_callbackop(FILESYS_close(handle, priority, fop), iFILE_delbigclosecallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDE50);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDE78);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDF80);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DE4C8__Fv);
#ifdef SKIP_ASM
void func_003DE4C8() {}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);
#ifdef SKIP_ASM
// The added big files (unnamed; 0x34 into the file system's state).
extern tUnknownBigFile* D_00519AE4;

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
    tUnknownBigFile* big;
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
        if (func_003E3208(fileName, flags, &fd) != 0) {
            found = 1;
            info->Size = func_003E34E8(fd);
            func_003E32F8(fd);
        }
    }
    if (found) {
        return found;
    }
    if (type & 6) {
        big = D_00519AE4;
        while (big != 0 && !found) {
            if ((type & 4) && strcmp((char*)big->Unknown0C + 0x10, bigName) != 0) {
                big = big->Unknown14;
                continue;
            }
            if (BIG_locateentryz(big->Unknown00, memberName, 0, &offset, &size) != 0) {
                found = 1;
                info->Size = size;
            }
            big = big->Unknown14;
        }
    }
    return found;
}
#endif
