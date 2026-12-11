#include "common.h"

INCLUDE_ASM("snd/mix/sfir8", SNDI_fir8init);
#ifdef SKIP_ASM
typedef struct {
    char Pad00[0x4];
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    char Pad10[0x8];
    int Unknown18;
    int Unknown1C;
    char Pad20[0xC];
    int Unknown2C;
    char Pad30[0x60];
    int Unknown90;
    char Pad94[0xC];
    int UnknownA0;
    int UnknownA4;
    char PadA8[0x8];
    int UnknownB0;
    int UnknownB4;
    int UnknownB8;
    char PadBC[0x4];
    int UnknownC0;
    int UnknownC4;
    int UnknownC8;
    int UnknownCC;
    int UnknownD0;
    int UnknownD4;
    int UnknownD8;
    int UnknownDC;
} tUnknown003CEB90;

void SNDI_fir8init(tUnknown003CEB90* object)
{
    object->UnknownC0 = 0;
    object->UnknownC4 = 0;
    object->UnknownC8 = 0;
    object->UnknownCC = 0;
    object->UnknownD0 = 0;
    object->UnknownD4 = 0;
    object->UnknownD8 = 0;
    object->UnknownDC = 0;
    object->Unknown04 = 0;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown18 = 0;
    object->Unknown1C = 0;
    object->Unknown2C = 0;
    object->Unknown90 = 0;
    object->UnknownA0 = 0;
    object->UnknownA4 = 0;
    object->UnknownB0 = 0;
    object->UnknownB4 = 0;
    object->UnknownB8 = 0;
}
#endif

INCLUDE_ASM("snd/mix/sfir8", SNDI_fir8);
#ifdef SKIP_ASM
// The FIR filter state.
typedef struct {
    float Unknown00[48];    // the banded 12x4 coefficient matrix
    float Unknown_C0[8];    // the last 8 input samples
    float Unknown_E0[5];    // the coefficients
    float Unknown_F4;
    float Unknown_F8;
    signed char Unknown_FC; // set when the matrix must be rebuilt
} tFir;

// A symmetric 9-tap FIR filter over n float samples on VU0, 16 samples per pass (SNDI_fir8 in the DevvyDont decomp;
// name kept func_). n must be a positive multiple of 16.
void SNDI_fir8(tFir* filter, int n, float* src, float* dst)
{
    if (filter->Unknown_FC != 0) {
        float *matrix = filter->Unknown00;
        float coef0 = filter->Unknown_E0[0];
        float coef1 = filter->Unknown_E0[1];
        float coef2 = filter->Unknown_E0[2];
        float coef3 = filter->Unknown_E0[3];
        float coef4 = filter->Unknown_E0[4];
        matrix[0] = coef0;
        matrix[5] = coef0;
        matrix[10] = coef0;
        matrix[15] = coef0;
        matrix[4] = coef1;
        matrix[9] = coef1;
        matrix[14] = coef1;
        matrix[19] = coef1;
        matrix[8] = coef2;
        matrix[13] = coef2;
        matrix[18] = coef2;
        matrix[23] = coef2;
        matrix[12] = coef3;
        matrix[17] = coef3;
        matrix[22] = coef3;
        matrix[27] = coef3;
        matrix[16] = coef4;
        matrix[21] = coef4;
        matrix[26] = coef4;
        matrix[31] = coef4;
        matrix[20] = coef3;
        matrix[25] = coef3;
        matrix[30] = coef3;
        matrix[35] = coef3;
        matrix[24] = coef2;
        matrix[29] = coef2;
        matrix[34] = coef2;
        matrix[39] = coef2;
        matrix[28] = coef1;
        matrix[33] = coef1;
        matrix[38] = coef1;
        matrix[43] = coef1;
        matrix[32] = coef0;
        matrix[37] = coef0;
        matrix[42] = coef0;
        matrix[47] = coef0;
        filter->Unknown_FC = 0;
    }
    __asm__ volatile(
        ".set push\n"
        ".set noreorder\n"
        "move         $6, %1\n"
        "move         $4, %0\n"
        "move         $5, %2\n"
        "sll          $6, $6, 2\n"
        "move         $7, %3\n"
        "move         $8, %4\n"
        "add          $6, $6, $7\n"
        "lqc2         $vf1, 0x0($4)\n"
        "lqc2         $vf2, 0x10($4)\n"
        "lqc2         $vf3, 0x20($4)\n"
        "lqc2         $vf4, 0x30($4)\n"
        "lqc2         $vf5, 0x40($4)\n"
        "lqc2         $vf6, 0x50($4)\n"
        "lqc2         $vf7, 0x60($4)\n"
        "lqc2         $vf8, 0x70($4)\n"
        "lqc2         $vf9, 0x80($4)\n"
        "lqc2         $vf10, 0x90($4)\n"
        "lqc2         $vf11, 0xA0($4)\n"
        "lqc2         $vf12, 0xB0($4)\n"
        "lqc2         $vf20, 0x0($5)\n"
        "lqc2         $vf21, 0x10($5)\n"
        "1:\n"
        "lqc2         $vf22, 0x0($7)\n"
        "lqc2         $vf23, 0x10($7)\n"
        "lqc2         $vf24, 0x20($7)\n"
        "lqc2         $vf25, 0x30($7)\n"
        "vmulax.xyzw  ACC, $vf1, $vf20x\n"
        "vmadday.xyzw ACC, $vf2, $vf20y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf20z\n"
        "vmaddaw.xyzw ACC, $vf4, $vf20w\n"
        "vmaddax.xyzw ACC, $vf5, $vf21x\n"
        "vmadday.xyzw ACC, $vf6, $vf21y\n"
        "vmaddaz.xyzw ACC, $vf7, $vf21z\n"
        "vmaddaw.xyzw ACC, $vf8, $vf21w\n"
        "vmaddax.xyzw ACC, $vf9, $vf22x\n"
        "vmadday.xyzw ACC, $vf10, $vf22y\n"
        "vmaddaz.xyzw ACC, $vf11, $vf22z\n"
        "vmaddw.xyzw  $vf28, $vf12, $vf22w\n"
        "vmulax.xyzw  ACC, $vf1, $vf21x\n"
        "vmadday.xyzw ACC, $vf2, $vf21y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf21z\n"
        "vmaddaw.xyzw ACC, $vf4, $vf21w\n"
        "vmaddax.xyzw ACC, $vf5, $vf22x\n"
        "vmadday.xyzw ACC, $vf6, $vf22y\n"
        "vmaddaz.xyzw ACC, $vf7, $vf22z\n"
        "vmaddaw.xyzw ACC, $vf8, $vf22w\n"
        "vmaddax.xyzw ACC, $vf9, $vf23x\n"
        "vmadday.xyzw ACC, $vf10, $vf23y\n"
        "vmaddaz.xyzw ACC, $vf11, $vf23z\n"
        "vmaddw.xyzw  $vf29, $vf12, $vf23w\n"
        "vmulax.xyzw  ACC, $vf1, $vf22x\n"
        "vmadday.xyzw ACC, $vf2, $vf22y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf22z\n"
        "vmaddaw.xyzw ACC, $vf4, $vf22w\n"
        "vmaddax.xyzw ACC, $vf5, $vf23x\n"
        "vmadday.xyzw ACC, $vf6, $vf23y\n"
        "vmaddaz.xyzw ACC, $vf7, $vf23z\n"
        "vmaddaw.xyzw ACC, $vf8, $vf23w\n"
        "vmaddax.xyzw ACC, $vf9, $vf24x\n"
        "vmadday.xyzw ACC, $vf10, $vf24y\n"
        "vmaddaz.xyzw ACC, $vf11, $vf24z\n"
        "vmaddw.xyzw  $vf30, $vf12, $vf24w\n"
        "vmulax.xyzw  ACC, $vf1, $vf23x\n"
        "vmadday.xyzw ACC, $vf2, $vf23y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf23z\n"
        "vmaddaw.xyzw ACC, $vf4, $vf23w\n"
        "vmaddax.xyzw ACC, $vf5, $vf24x\n"
        "vmadday.xyzw ACC, $vf6, $vf24y\n"
        "vmaddaz.xyzw ACC, $vf7, $vf24z\n"
        "vmaddaw.xyzw ACC, $vf8, $vf24w\n"
        "vmaddax.xyzw ACC, $vf9, $vf25x\n"
        "vmadday.xyzw ACC, $vf10, $vf25y\n"
        "vmaddaz.xyzw ACC, $vf11, $vf25z\n"
        "vmaddw.xyzw  $vf31, $vf12, $vf25w\n"
        "addi         $7, $7, 0x40\n"
        "sqc2         $vf28, 0x0($8)\n"
        "sqc2         $vf29, 0x10($8)\n"
        "sqc2         $vf30, 0x20($8)\n"
        "sqc2         $vf31, 0x30($8)\n"
        "vmove.xyzw   $vf20, $vf24\n"
        "vmove.xyzw   $vf21, $vf25\n"
        "bne          $6, $7, 1b\n"
        "addi         $8, $8, 0x40\n"
        "sqc2         $vf20, 0x0($5)\n"
        "sqc2         $vf21, 0x10($5)\n"
        ".set pop\n"
        :
        : "r"(filter->Unknown00), "r"(n), "r"(filter->Unknown_C0), "r"(src), "r"(dst)
        : "$4", "$5", "$6", "$7", "$8", "memory");
}
#endif
