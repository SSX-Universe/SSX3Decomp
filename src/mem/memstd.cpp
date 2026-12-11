#include "common.h"
#include "realmem.h"
#include "bx/memman.h"

INCLUDE_ASM("mem/memstd", MEM_blocksize__FPCv);
#ifdef SKIP_ASM
unsigned int MEM_blocksize(const void* ptr)
{
    return cMemMan::blockSize(ptr);
}
#endif

INCLUDE_ASM("mem/memstd", MEM_size);
#ifdef SKIP_ASM
// The size of an allocated block's data.
int MEM_size(void* ptr)
{
    return (static_cast<MEMBLOCK*>(ptr) - 1)->size;
}
#endif

INCLUDE_ASM("mem/memstd", func_00252650);
#ifdef SKIP_ASM
int func_00252650(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->type;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_name);
#ifdef SKIP_ASM
const char* MEM_name(void* data)
{
    return 0;
}
#endif

INCLUDE_ASM("mem/memstd", func_00252660);
#ifdef SKIP_ASM
// What follows the data of a block whose type has bit 0x800 (unaligned).
// The two functions below read the header's size as the word 0xC before the data (int index -3): going
// through the MEMBLOCK pointer makes GCC keep the header address in a register, which retail doesn't.
struct MEMINFO {
    int Unknown0;
    const char* Text;
} __attribute__((packed));

const char* func_00252660(void* data)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data);
    const char* text = 0;
    if (block[-1].type & 0x800) {
        text = reinterpret_cast<MEMINFO*>(reinterpret_cast<char*>(block) + reinterpret_cast<int*>(block)[-3])->Text;
    }
    return text;
}
#endif

INCLUDE_ASM("mem/memstd", func_00252688);
#ifdef SKIP_ASM
int func_00252688(void* data, const char* text)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data);
    int stored = 0;
    if (block[-1].type & 0x800) {
        stored = 1;
        reinterpret_cast<MEMINFO*>(reinterpret_cast<char*>(block) + reinterpret_cast<int*>(block)[-3])->Text = text;
    }
    return stored;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_resize__FPvUi);
#ifdef SKIP_ASM
void* MEM_resize(void* ptr, unsigned int size)
{
    MUTEX_lock(&cMemMan::m_mutex);
    void* result = resizeBlock(ptr, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return result;
}
#endif
