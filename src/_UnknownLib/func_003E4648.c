#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4648", func_003E4648);
#ifdef SKIP_ASM
// A file table entry; a name follows it, so the entries are longer than this.
typedef struct {
    char* name;
    unsigned int sector;
    int size;
} tUnknownCdEntry;

typedef struct {
    char* root;
    int nameLength;
} tUnknownCdOptions;

// The read in progress.
typedef struct {
    int chunk;                 // the bytes of this step
    int remaining;             // the bytes after it
    int head;                  // where the data starts in the sector
    int sector;
    int sectors;
    char* dest;
} tUnknownCdRead;

// The CD file system state.
typedef struct {
    int flags;                 // 0x00: 1: through the sector buffer; 2: reading; 8: wake the reader
    int Unknown04[2];
    int sema;                  // 0x0C
    int command;               // 0x10
    int buffered;              // 0x14: the sector in the buffer
    int Unknown18[2];
    tUnknownCdRead read;       // 0x20
    char* table;               // 0x38
    char* buffer;              // 0x3C
} tUnknownCdState;

extern tUnknownCdOptions D_00450C58 __attribute__((section(".data")));
extern tUnknownCdState D_00519C40;

void MEM_copy(void* dest, void* source, int count);
void SignalSema(int sema);
void iFILESYS_CommandCompleteCallback(int result);

// Plans the next step of a read: whole sectors straight to the destination when it is aligned for DMA, else one
// sector through the buffer.
static inline void NextStep(tUnknownCdRead* read, int count)
{
    if (count < 0x800) {
        read->sectors = 1;
        D_00519C40.flags |= 1;
        read->chunk = count;
    } else if ((int)read->dest & 0x3F) {
        read->sectors = 1;
        D_00519C40.flags |= 1;
        read->chunk = 0x800;
    } else {
        D_00519C40.flags &= ~1;
        read->chunk = count & ~0x7FF;
        read->sectors = read->chunk >> 11;
    }
}

// 88.80%: same behaviour, see docs/problematic_functions.md. EA realcore CD file code (C).
// Starts reading from a file (a table index from 1), taking what it can from the sector already in the buffer.
// Returns the number of bytes the read will give.
int func_003E4648(int file, char* dest, int offset, int size)
{
    tUnknownCdEntry* entry = (tUnknownCdEntry*)(D_00519C40.table + (file - 1) * (D_00450C58.nameLength + 0xC));
    int length = entry->size - offset;
    tUnknownCdRead* read = &D_00519C40.read;

    if (length >= size) {
        length = size;
    }
    read->head = offset % 0x800;
    read->dest = dest;
    if (read->head != 0) {
        read->sectors = 1;
        D_00519C40.flags |= 1;
        read->chunk = read->head + length > 0x800 ? 0x800 - read->head : length;
    } else {
        NextStep(read, length);
    }
    read->remaining = length - read->chunk;
    read->sector = entry->sector + offset / 0x800;
    if (read->sector == D_00519C40.buffered && read->chunk <= 0x800) {
        MEM_copy(read->dest, D_00519C40.buffer + read->head, read->chunk);
        if (read->remaining > 0) {
            read->head = 0;
            read->dest += read->chunk;
            read->sector++;
            NextStep(read, read->remaining);
            read->remaining -= read->chunk;
        } else {
            D_00519C40.flags &= ~2;
            iFILESYS_CommandCompleteCallback(1);
            return length;
        }
    }
    D_00519C40.flags |= 0xA;
    D_00519C40.command = 3;
    SignalSema(D_00519C40.sema);
    return length;
}
#endif
