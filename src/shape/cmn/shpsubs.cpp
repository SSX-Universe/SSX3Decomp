#include "common.h"
#include "shape.h"

// A 4-character image name stored at any alignment (retail copies it with swl/swr).
struct tShapeName {
    int Value;
} __attribute__((packed));

INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_pointer);
#ifdef SKIP_ASM
// 80.00%: the whole body is inline assembly, so GCC still adds its own return after it (8 extra bytes);
// see docs/problematic_functions.md.
// Returns the shape (image) that directory entry index of a shape file points to (the file plus its offset), or 0
// when index is not below the entry count (an unsigned compare). Hand-written in the original: the bounds check uses
// $9/$11/$1 and the work sits in the branch delay slots, so the body is inline assembly.
void* SHAPE_pointer(void* file, unsigned int index)
{
    __asm__ volatile(".set push
"
                     ".set noreorder
"
                     ".set noat
"
                     "lw $9, 0x8($4)
"
                     "sll $11, $5, 3
"
                     "sltu $1, $5, $9
"
                     "beqz $1, 1f
"
                     "addu $11, $4, $11
"
                     "lw $2, 0x14($11)
"
                     "jr $31
"
                     "addu $2, $4, $2
"
                     "1:
"
                     "jr $31
"
                     "addiu $2, $0, 0
"
                     ".set pop
"
                     :
                     :
                     : "$1", "$2", "$9", "$11", "memory");
    return 0;
}
#endif
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_name);
#ifdef SKIP_ASM
char* SHAPE_name(const void* file, int index, char* name)
{
    const tShapeFile* shapeFile = static_cast<const tShapeFile*>(file);
    int word = 0;
    if (static_cast<unsigned int>(index) < static_cast<unsigned int>(shapeFile->ImageCount)) {
        word = *reinterpret_cast<const int*>(shapeFile->ShapeImages[index].Shortname);
    }
    reinterpret_cast<tShapeName*>(name)->Value = word;
    return name;
}
#endif
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_findblock69);
#ifdef SKIP_ASM
// Finds the 0x69 block of the shape and returns its data (after the 16-byte header) when the 0x10 flag in its halfword
// at +6 is set, else 0 (unnamed). Walks the chain by the block offsets in the top 24 bits of each first word. The
// goto form is the one that matches.
void* SHAPE_findblock69(const SHAPE* shape)
{
    int* temp_4;
    int* var_5;
    int temp_2;
    int var_2;
    unsigned short var_2_2;
    void* var_6;

    var_5 = (int*)shape;
    var_6 = 0;
    if (var_5 != 0) {
        if (*(unsigned char*)var_5 == 0x69) {
            var_6 = (char*)var_5 + 0x10;
            var_2_2 = *(unsigned short*)((char*)var_5 + 6);
            goto block_10;
        } else {
        loop_5:
            var_2 = *var_5;
            temp_2 = var_2 >> 8;
            temp_4 = (temp_2 != 0) ? (int*)((char*)var_5 + temp_2) : 0;
            var_5 = temp_4;
            if (temp_4 != 0) {
                if (*(unsigned char*)temp_4 != 0x69) {
                    goto loop_5;
                }
                var_2_2 = *(unsigned short*)((char*)temp_4 + 6);
                var_6 = (char*)temp_4 + 0x10;
            block_10:
                if (!(var_2_2 & 0x10)) {
                    var_6 = 0;
                }
            }
        }
    }
    return var_6;
}
#endif
