#ifndef REALMEM_H
#define REALMEM_H

// Memory helpers from EA's RealCore library (C code, so unmangled names).
struct MEMCLASS;

// The header in front of every block a memory class hands out (PSP layout). Size 0x10.
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature; // 0x424D ("MB")
    /* 0x2 */ unsigned short type;
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};

// The C++ worker behind MEM_allocalign, which passes true for the last argument (meaning unknown).
void* MEM_allocaligna(const char* name, int size, int align, int offset, int flags, bool unknown);

extern "C" {
// Fills in a block header (PSP signature). The name and the fourth argument aren't used on the PS2.
// Returns the size plus the header's.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int unknown, int type, MEMBLOCK* prev,
                  MEMBLOCK* next);
// Creates a memory class (a heap) over a block of memory.
int MEMCLASS_create(int classID, const char* name, MEMCLASS* mem, int size, int minBlock, int alignment,
                    int headerSize, int arg8, int arg9, int lock);
// Creates the main "RAM" memory class over a block of memory.
int MEM_initadr(char* mem, int size);
void MEM_clear(void* dest, int count);
// The 16-bit CRC of size bytes, starting from crc.
int MEM_crc16(const void* data, int size, int crc);
void SORT_shell(int count, int* keys, int* order); // sorts order[] by keys[] (PSP BXSORT_shell)
// Allocates a named block of main memory.
void* MEM_alloc(const char* name, int size, int flags);
// Allocates a named block whose address plus offset is a multiple of align.
void* MEM_allocalign(const char* name, int size, int align, int offset, int flags);
int MEM_free(void* ptr);
void MEM_fill(void* dest, unsigned int val, int count);
void MEM_move(void* d, const void* s, int c);
void MEM_copy(void* dest, const void* source, int count);
// Prints a memory class's blocks, each line through print with the given line format.
void MEM_printclassf(MEMCLASS* mem, const char* format, void (*print)(const char* format, ...));
// MEM_printclassf with the default line format, printed through DEBUG_trace.
void MEM_printclass(MEMCLASS* mem);
// Allocates a block for an RPC buffer.
void* RpcAlloc(int size);
// The class MEM_print prints (0x004A2E78).
extern MEMCLASS* D_004A2E78;
void MEM_print(void);
}

// The common allocator behind MEM_alloc and MEM_allocalign (C++ linkage). MEM_alloc passes true
// as the last argument.
void* MEM_allocaligna(const char* name, int size, int align, int offset, int flags, bool unknownFlag);

#endif /* REALMEM_H */
