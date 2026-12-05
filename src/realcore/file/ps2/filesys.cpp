#include "common.h"
#include "filesys.h"
#include "mutex.h"
#include "realmem.h"

// The per-name size FILESYS_overhead adds 12 bytes to (unnamed global; 0x00450C5C).
extern int D_00450C5C;

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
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
};
extern tUnknown00519AB0 D_00519AB0;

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

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
// An open file (PSP name). On the PS2 only length (0x4) is known; the PSP build has a data pointer before it.
struct HANDLE_def {
    /* 0x000 */ int Unknown0;
    /* 0x004 */ int length;
    /* 0x008 */ char Unknown8[0x108];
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
