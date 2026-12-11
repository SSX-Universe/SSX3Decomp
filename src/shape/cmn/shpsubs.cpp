#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_pointer);
#ifdef SKIP_ASM
// Returns the shape (image) that directory entry index of a shape file points to (the file plus its offset), or 0
// when index is not below the entry count (an unsigned compare). Hand-written in the original: the bounds check is
// the assembler's bgeu macro (sltu into $at) with the work in the branch delay slots and a return on each path, so no
// C body can match (a function with an inline-asm body still gets GCC's own jr/nop, 8 bytes too many). It is
// defined here as top-level assembly; the C declaration is in shape.h.
__asm__(".text\n"
        ".align 3\n"
        ".globl SHAPE_pointer\n"
        ".ent SHAPE_pointer\n"
        "SHAPE_pointer:\n"
        ".set push\n"
        ".set noreorder\n"
        ".set noat\n"
        "lw $9, 0x8($4)\n"
        "sll $11, $5, 3\n"
        "sltu $1, $5, $9\n"
        "beqz $1, 1f\n"
        "addu $11, $4, $11\n"
        "lw $2, 0x14($11)\n"
        "jr $31\n"
        "addu $2, $4, $2\n"
        "1:\n"
        "jr $31\n"
        "addiu $2, $0, 0\n"
        ".set pop\n"
        ".end SHAPE_pointer\n");
#endif
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_name);
#ifdef SKIP_ASM
// Copies the 4-character name of image index into name (4 zero bytes when index is not below the entry count) and
// returns name. Hand-written like SHAPE_pointer: the bgeu macro, a nop after the load and the usw macro (swr before
// swl) for the unaligned store, which GCC orders the other way; top-level assembly, C declaration in shape.h.
__asm__(".text\n"
        ".align 3\n"
        ".globl SHAPE_name\n"
        ".ent SHAPE_name\n"
        "SHAPE_name:\n"
        ".set push\n"
        ".set noreorder\n"
        ".set noat\n"
        "lw $9, 0x8($4)\n"
        "sll $11, $5, 3\n"
        "sltu $1, $5, $9\n"
        "beqz $1, 1f\n"
        "addu $11, $4, $11\n"
        "lw $2, 0x10($11)\n"
        "nop\n"
        "swr $2, 0x0($6)\n"
        "swl $2, 0x3($6)\n"
        "jr $31\n"
        "daddu $2, $6, $0\n"
        "1:\n"
        "addiu $2, $0, 0\n"
        "swr $2, 0x0($6)\n"
        "swl $2, 0x3($6)\n"
        "jr $31\n"
        "daddu $2, $6, $0\n"
        ".set pop\n"
        ".end SHAPE_name\n");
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
