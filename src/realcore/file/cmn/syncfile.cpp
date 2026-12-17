#include "common.h"
#include "filesys.h"

int syncblockio(int handle, int offset, void* data, int size, int priority,
                int (*op)(int, int, void*, int, int, void*));

// A transfer syncblockio runs in blocks; the completion callback updates it. Size 0x24. The int fields are
// volatile only as a matching device: the retail code reloads them and keeps their stores in order.
struct SYNC_TRANSFER_OP {
    /* 0x00 */ volatile int priority;
    /* 0x04 */ volatile int handle;
    /* 0x08 */ volatile int offset;    // where the next block goes
    /* 0x0C */ volatile int remaining; // bytes still to move; 0 ends the transfer
    /* 0x10 */ volatile int total;     // bytes moved so far
    /* 0x14 */ volatile int block;     // the size of the block in flight
    /* 0x18 */ char* data;
    /* 0x1C */ int (*func)(int handle, int offset, void* data, int size, int priority, void* userdata);
    /* 0x20 */ int op;        // the operation in flight, or 0
};

void synccallback(int ophandle, int opstatus, void* userdata);

INCLUDE_ASM("realcore/file/cmn/syncfile", synccallback__FiiPv);
#ifdef SKIP_ASM
// Called when one block of a syncblockio finishes: advances past the bytes moved and queues the next block of at
// most 0x8000 bytes, or ends the transfer (on a failure or a short block).
void synccallback(int ophandle, int opstatus, void* userdata)
{
    SYNC_TRANSFER_OP* desc = (SYNC_TRANSFER_OP*)userdata;
    int bytes = FILESYS_completeop(ophandle);
    desc->op = 0;
    if (opstatus == 1) {
        desc->offset += bytes;
        desc->data += bytes;
        desc->total += bytes;
        if (bytes < desc->block) {
            desc->remaining = 0;
        } else {
            desc->remaining -= bytes;
        }
        if (desc->remaining <= 0) {
            return;
        }
        if (desc->remaining > 0x8000) {
            desc->block = 0x8000;
        } else {
            desc->block = desc->remaining;
        }
        desc->op = desc->func(desc->handle, desc->offset, desc->data, desc->block, desc->priority, (void*)desc);
        if (desc->op != 0) {
            FILESYS_callbackop(desc->op, synccallback);
            return;
        }
    }
    desc->remaining = 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", syncblockio__FiiPviiPFiiPviiPv_i);
#ifdef SKIP_ASM
// Reads or writes size bytes with op in blocks of at most 0x8000 bytes and waits for the whole transfer.
// Returns the number of bytes moved.
int syncblockio(int handle, int offset, void* data, int size, int priority,
                int (*op)(int, int, void*, int, int, void*))
{
    SYNC_TRANSFER_OP io;
    int result;
    io.priority = priority;
    io.handle = handle;
    io.offset = offset;
    io.remaining = size;
    io.total = 0;
    io.block = size;
    io.data = (char*)data;
    io.func = op;
    if (io.block > 0x8000) {
        io.block = 0x8000;
    }
    result = op(handle, offset, io.data, io.block, priority, (void*)&io);
    io.op = result;
    if (result != 0) {
        FILESYS_callbackop(result, synccallback);
        do {
            FILESYS_waitop(io.op);
        } while (io.remaining != 0 || io.op != 0);
    }
    return io.total;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_opensync);
#ifdef SKIP_ASM
int FILESYS_opensync(const char* name, int mode, int priority, int* handle)
{
    int result = 0;
    int op = FILESYS_open(name, mode, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_readsync);
#ifdef SKIP_ASM
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority)
{
    return syncblockio(handle, offset, data, size, priority, FILESYS_read);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_writesync);
#ifdef SKIP_ASM
int FILESYS_writesync(int handle, int offset, const void* data, int size, int priority)
{
    return syncblockio(handle, offset, (void*)data, size, priority, FILESYS_write);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_closesync);
#ifdef SKIP_ASM
int FILESYS_closesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_close(handle, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op) != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_sizesync);
#ifdef SKIP_ASM
int FILESYS_sizesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_size(handle, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_addbigsync);
#ifdef SKIP_ASM
int FILESYS_addbigsync(const char* name, int arg1, int arg2, int* handle)
{
    int result = 0;
    int op = FILESYS_addbig(name, arg1, arg2, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_delbigsync);
#ifdef SKIP_ASM
int FILESYS_delbigsync(int handle, int arg)
{
    int result = 0;
    int op = FILESYS_delbig(handle, arg, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op) != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_existssync);
#ifdef SKIP_ASM
int FILESYS_existssync(const char* name, int arg)
{
    int result = 0;
    int op = FILESYS_exists(name, arg, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op) != 0;
    }
    return result;
}
#endif
