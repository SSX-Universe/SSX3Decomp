#include "common.h"
#include "shape.h"
#include "realmem.h"
#include <stdio.h>

INCLUDE_ASM("shape/cmn/shpclone", SHAPE_clonesize);
#ifdef SKIP_ASM
// The size of a copy of a shape and its chain of attached blocks, laid out as SHAPE_cloneat lays them out: each
// block after the first starts on a 16-byte boundary (relative to the shape's own alignment), a palette block 16
// bytes past one.
int SHAPE_clonesize(const SHAPE* shape)
{
    int align = ((reinterpret_cast<int>(shape) + 0xF) & -16) - reinterpret_cast<int>(shape);
    int offset = 0;
    if (shape != 0) {
        int mask = -16;
        int clutAlign = align - 0x10;
        do {
            int size = SHAPE_size(shape);
            if (offset != 0) {
                if (SHAPE_isclut(*reinterpret_cast<const unsigned char*>(shape)) != 0) {
                    offset = ((offset - align + 0x1F) & mask) + clutAlign;
                } else {
                    offset = ((offset - align + 0xF) & mask) + align;
                }
            }
            int next = shape->Unknown00 >> 8;
            const SHAPE* nextShape = 0;
            if (next != 0) {
                nextShape = reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next);
            }
            shape = nextShape;
            offset += size;
        } while (shape != 0);
    }
    return offset;
}
#endif

INCLUDE_ASM("shape/cmn/shpclone", SHAPE_cloneat);
#ifdef SKIP_ASM
// Copies a shape and its chain of attached blocks to dest, realigning each block as SHAPE_clonesize does and
// relinking the chain (the next-block offset is in the upper 24 bits of each block's first word). A name block
// (type 0x69) of 0x15 bytes or more gets "EAGL<width>" written at +0x10.
void SHAPE_cloneat(void* dest, const SHAPE* shape)
{
    int align = ((reinterpret_cast<int>(shape) + 0xF) & -16) - reinterpret_cast<int>(shape);
    int offset = 0;
    SHAPE* block = 0;
    if (shape != 0) {
        int mask = -16;
        int clutAlign = align - 0x10;
        do {
            int size = SHAPE_size(shape);
            if (offset != 0) {
                if (SHAPE_isclut(*reinterpret_cast<const unsigned char*>(shape)) != 0) {
                    offset = ((offset - align + 0x1F) & mask) + clutAlign;
                } else {
                    offset = ((offset - align + 0xF) & mask) + align;
                }
            }
            SHAPE* prev = block;
            block = reinterpret_cast<SHAPE*>(static_cast<char*>(dest) + offset);
            if (prev != 0) {
                prev->Unknown00 = *reinterpret_cast<unsigned char*>(prev)
                    | ((reinterpret_cast<char*>(block) - reinterpret_cast<char*>(prev)) << 8);
            }
            block->Unknown00 = *reinterpret_cast<unsigned char*>(block);
            if (size != 0) {
                MEM_move(block, shape, size);
                if (*reinterpret_cast<unsigned char*>(block) == 0x69 && size >= 0x15) {
                    sprintf(reinterpret_cast<char*>(block) + 0x10, "EAGL%d", block->width);
                }
            }
            int next = shape->Unknown00 >> 8;
            const SHAPE* nextShape = 0;
            if (next != 0) {
                nextShape = reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next);
            }
            shape = nextShape;
            offset += size;
        } while (shape != 0);
    }
}
#endif

INCLUDE_ASM("shape/cmn/shpclone", SHAPE_clone);
#ifdef SKIP_ASM
// Points at MEM_allocalign (see shape/cmn/creates; an incomplete array keeps it out of the gp-relative small data
// like retail).
extern void* (*D_0044C454[])(const char* name, int size, int align, int offset, int flags);

// Allocates a copy of a shape and its attached blocks, named after the shape's long name.
SHAPE* SHAPE_clone(const SHAPE* shape)
{
    int size = SHAPE_clonesize(shape);
    SHAPE* clone = static_cast<SHAPE*>(D_0044C454[0](SHAPE_longname(shape), size, 0, 0x10, 0x400));
    SHAPE_cloneat(clone, shape);
    return clone;
}
#endif
