#ifndef REALMEM_H
#define REALMEM_H

// Memory helpers from EA's RealCore library (C code, so unmangled names).
struct MEMCLASS;
struct MEMBLOCK;

// A free block: a block header followed by the free list links (PSP layout). Size 0x18.
struct FREEBLOCK {
    /* 0x00 */ unsigned short signature; // 0x4246 ("FB")
    /* 0x02 */ unsigned short type;
    /* 0x04 */ int size;
    /* 0x08 */ MEMBLOCK* next;
    /* 0x0C */ MEMBLOCK* prev;
    /* 0x10 */ FREEBLOCK* nextfree;
    /* 0x14 */ FREEBLOCK* prevfree;
};

// The header in front of every block a memory class hands out (PSP layout). Size 0x10.
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature; // 0x424D ("MB")
    /* 0x2 */ unsigned short type;
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};

#include "mutex.h"

// A memory class (a heap), kept just after its low block header (PSP names). Size 0x50.
struct MEMCLASS {
    /* 0x00 */ char name[8];
    /* 0x08 */ MEMBLOCK* bottomblock;
    /* 0x0C */ MEMBLOCK* topblock;
    /* 0x10 */ FREEBLOCK freehead; // the free list's head, in address order
    /* 0x28 */ int defaultalign;
    /* 0x2C */ int align;
    /* 0x30 */ int infosize;
    /* 0x34 */ int flags;
    /* 0x38 */ int hasmutex; // a bool in the PSP build; the PS2 stores a word
    /* 0x3C */ MUTEX mutex;
    /* 0x4C */ void* freeadr;
};

// The memory classes by class ID (PSP name).
extern MEMCLASS* memclass[64];

// The C++ worker behind MEM_allocalign, which passes true for the last argument (meaning unknown).
void* MEM_allocaligna(const char* name, int size, int alignment, int hdrsize, int memtype, bool abortflag);

extern "C" {
// Unnamed small functions (docs/unnamed_symbols.md): clear the class table, two that return 0, and seven
// wrappers of MEM_allocaligna / _MEM_allocaligna with fixed arguments.
void func_002516F0(void);
int func_00251CF0(void);
int func_00251CF8(void);
void* _MEM_alloc(const char* name, int size, int flags); // PSP name (DWARF declaration)
void* MEM_allocz(const char* name, int size, int flags); // MoH/FIFA 2005 name (it follows MEM_alloc there too)
void* _MEM_allocz(const char* name, int size, int flags); // PSP name (DWARF declaration)
void* MEM_allocsize(int size); // PSP name
void* _MEM_allocsize(int size); // PSP name (DWARF declaration); the _MEM_ twin of MEM_allocsize
void* func_002530A0(int size);
void* func_002530D0(int size);
// Fills in a block header (PSP signature). The name and the fourth argument aren't used on the PS2.
// Returns the size plus the header's.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int unknown, int type, MEMBLOCK* prev,
                  MEMBLOCK* next);
// Creates a memory class (a heap) over a block of memory.
int MEMCLASS_create(int classID, const char* name, MEMCLASS* mem, int size, int minBlock, int alignment,
                    int headerSize, int arg8, int arg9, int lock);
// Adds size bytes of memory at mem to a memory class (a new low block links the old high end to it).
int MEMCLASS_link(int classID, char* mem, int size);
// Creates the main "RAM" memory class over a block of memory.
int MEM_initadr(char* mem, int size);
void MEM_clear(void* dest, int count);
// The 16-bit CRC of size bytes, starting from crc.
int MEM_crc16(const void* data, int size, int crc);
// Whether the address can be read; size and flags are ignored on PS2.
int MEMSYS_validaddress(const void* address, int size, int flags);
void SORT_shell(int count, int* keys, int* order); // sorts order[] by keys[] (PSP BXSORT_shell)
// Allocates a named block of main memory.
void* MEM_alloc(const char* name, int size, int flags);
// Allocates a named block whose address plus offset is a multiple of align.
void* MEM_allocalign(const char* name, int size, int align, int offset, int flags);
int MEM_free(void* ptr);
int _MEM_free(void* ptr); // PSP name (DWARF declaration); MEM_free here only calls operator delete[]; frees a block, merging it with free neighbours
void MEM_fill(void* dest, unsigned int val, int count);
void MEM_move(void* d, const void* s, int c);
// MEM_move with the source first (bcopy order).
void MEM_bcopy(const void* source, void* dest, int count);
void MEM_copy(void* dest, const void* source, int count);
// Prints the blocks of the memory class with this ID (masked to 0-63), each line through print with the given
// line format, then the total free memory.
void MEM_printclassf(int classID, const char* format, void (*print)(const char* format, ...));
// MEM_printclassf with the default line format, printed through DEBUG_trace.
void MEM_printclass(int classID);
// A block's name from the data after its header (always null on the PS2).
const char* MEM_name(void* data);
// A block's type word, from the header before its data.
int func_00252650(void* data);
// Stores the text of a block whose type has bit 0x800; returns whether it did.
int func_00252688(void* data, const char* text);
// The text a block's header carries when its type has bit 0x800, else null.
const char* func_00252660(void* data);
// Checks a block's header; returns the index of its status in MEM_printclassf's table ("BAD", "ok", ...).
int checksentinel(MEMBLOCK* block);
// Allocates a block for an RPC buffer.
void* RpcAlloc(int size);
// Frees a block from RpcAlloc (the PSP build calls MEM_free).
void NetFree(void* ptr);
// The memory flags (class ID) MEM_print prints and allocations use (0x004A2E78).
extern int mb_default;
// Called when an allocation finds no block; returning 1 retries it (0x004A2E7C).
extern int (*MEM_allocfailcallback)(const char* name, int size, int flags);
// Takes a block from the memory class in flags (0: mb_default) whose data plus offset is a multiple of align;
// null when there is none. The name and the last argument are unused on the PS2.
void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, bool unknown);
// _MEM_allocaligna with true for the last argument.
void* _MEM_allocalign(const char* name, int size, int align, int offset, int flags);
void MEM_print(void);
// Removes a memory class: destroys its mutex, clears it and frees its class ID. Returns 1, or 0 if there is none.
int MEMCLASS_remove(int classID);
// Frees every allocated block of a class, stopping if MEM_free fails; returns its last result (1 with none).
int MEMCLASS_purge(int classID);
// The first unused class ID from 2 up (64 when all are used).
int MEMCLASS_getfree(void);
// The largest free block of a class, and the class's total free memory (class 0 means the default class).
int MEM_largestunused(int classID);
int MEM_totalunused(int classID);
int MEM_validate(void);
// The size of an allocated block's data.
int MEM_size(void* ptr);
// The data of the first block, in any class, whose name matches (ignoring case); null when none does.
void* MEM_find(const char* name);
// Resizes an allocated block in place to size bytes (-1: as large as it can get) and returns its data.
void* _MEM_resize(void* data, int size);
// The info size of the class in the low bits of a block type (the first argument is unused).
int MEM_tailsize(const char* unknown, int type);
}

// The common allocator behind MEM_alloc and MEM_allocalign (C++ linkage). MEM_alloc passes true
// as the last argument.
void* MEM_allocaligna(const char* name, int size, int alignment, int hdrsize, int memtype, bool abortflag);

// The free list of a memory class (FIFA 2005's memlist.o names and signatures).
FREEBLOCK* FREE_find(MEMCLASS* mem, int size, int fromTop);
FREEBLOCK* FREE_findlargest(MEMCLASS* mem, int size, int fromTop);
int FREE_gettotalfree(MEMCLASS* mem, int fromTop);
void FREE_add(MEMCLASS* mc, MEMBLOCK* memblk);
void FREE_remove(MEMBLOCK* block);

#endif /* REALMEM_H */
