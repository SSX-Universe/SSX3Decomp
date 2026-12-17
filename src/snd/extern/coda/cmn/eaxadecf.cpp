#include "common.h"
#include "sndblkdecf.h"

namespace Snd {
// The decoder's filter coefficient pairs, indexed by each block's filter nibble: the first coefficients, then the
// second ones (PSP name; float[4][2] there).
float xafilterf[8] = {
    0.0f, 0.9375f, 1.796875f, 1.53125f, 0.0f, 0.0f, -0.8125f, -0.859375f,
};
} // namespace Snd

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", process_raw_block__3SndPQ23Snd10MXAPACKETF);
#ifdef SKIP_ASM
// Reads a big-endian 16-bit sample.
static inline short readSampleBE(const unsigned char* data) // descriptive name
{
    short value;
    ((unsigned char*)&value)[0] = data[1];
    ((unsigned char*)&value)[1] = data[0];
    return value;
}

// A block marked 0xEE holds raw samples: the two history samples, then 28 samples, all big-endian 16-bit.
void Snd::process_raw_block(MXAPACKETF* pxap)
{
    unsigned int i;
    if (*pxap->psrc != 0xEE) {
        return;
    }
    pxap->psrc++;
    pxap->sample1 = readSampleBE(pxap->psrc);
    pxap->psrc += 2;
    pxap->sample2 = readSampleBE(pxap->psrc);
    pxap->psrc += 2;
    for (i = 0; i < 0x1C; i++) {
        *pxap->pdst = readSampleBE(pxap->psrc);
        pxap->pdst++;
        pxap->psrc += 2;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", decodexac__3SndPQ23Snd10MXAPACKETF);
#ifdef SKIP_ASM
// Decodes queued 4-bit ADPCM blocks into floats. Each 15-byte block (a header byte with 0xEE
// marking one that first calls process_raw_block) gives 28 samples: each nibble shifted by the header's shift, plus the
// two previous outputs through the coefficient pair the header's filter picks. The state at count (samples left,
// the two previous outputs, the input and output pointers) is read at the start and written back. It is
// hand-written EE code in retail (addi/add/sub, madda.s chains, a jump back to the inner entry func_003CCA38), so
// the whole body is one inline asm block here; only the argument set-up and the return are the compiler's.
void Snd::decodexac(MXAPACKETF* xap)
{
    __asm__ volatile(".set push\n\t"
                     ".set noreorder\n\t"
                     ".set noat\n\t"
                     "move $4, %0\n\t"
                     "move $5, %1\n\t"
                     "addi $29, $29, -0x10\n\t"
                     "sw $31, 0x0($29)\n\t"
                     "lw $6, 0x0($4)\n\t"
                     "lwc1 $f10, 0x4($4)\n\t"
                     "lwc1 $f11, 0x8($4)\n\t"
                     "lw $7, 0xC($4)\n\t"
                     "lw $8, 0x10($4)\n\t"
                     "1:\n\t"
                     "blez $6, 3f\n\t"
                     "nop\n\t"
                     "lbu $9, 0x0($7)\n\t"
                     "addi $6, $6, -0x1C\n\t"
                     "addiu $13, $0, 0xEE\n\t"
                     "lbu $14, 0x0($7)\n\t"
                     "bne $13, $14, 2f\n\t"
                     "nop\n\t"
                     "addi $29, $29, -0x30\n\t"
                     "sw $4, 0x20($29)\n\t"
                     "sw $5, 0x1C($29)\n\t"
                     "sw $6, 0x18($29)\n\t"
                     "sw $7, 0x14($29)\n\t"
                     "sw $8, 0x10($29)\n\t"
                     "sw $9, 0xC($29)\n\t"
                     "sw $10, 0x8($29)\n\t"
                     "sw $11, 0x4($29)\n\t"
                     "sw $12, 0x0($29)\n\t"
                     "jal process_raw_block__3SndPQ23Snd10MXAPACKETF\n\t"
                     "nop\n\t"
                     "lw $12, 0x0($29)\n\t"
                     "lw $11, 0x4($29)\n\t"
                     "lw $10, 0x8($29)\n\t"
                     "lw $9, 0xC($29)\n\t"
                     "lw $8, 0x10($29)\n\t"
                     "lw $7, 0x14($29)\n\t"
                     "lw $6, 0x18($29)\n\t"
                     "lw $5, 0x1C($29)\n\t"
                     "lw $4, 0x20($29)\n\t"
                     "addi $29, $29, 0x30\n\t"
                     "lwc1 $f10, 0x4($4)\n\t"
                     "lwc1 $f11, 0x8($4)\n\t"
                     "lw $7, 0xC($4)\n\t"
                     "lw $8, 0x10($4)\n\t"
                     "j 1b\n\t"
                     "nop\n\t"
                     "2:\n\t"
                     "srl $10, $9, 4\n\t"
                     "andi $9, $9, 0xF\n\t"
                     "sll $10, $10, 2\n\t"
                     "add $10, $10, $5\n\t"
                     "lwc1 $f0, 0x0($10)\n\t"
                     "lwc1 $f1, 0x10($10)\n\t"
                     "addi $10, $0, 0xC\n\t"
                     "sub $10, $10, $9\n\t"
                     "addi $9, $9, 0x10\n\t"
                     "lb $11, 0x1($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "mtc1 $0, $f31\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x2($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x0($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x4($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x3($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x8($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0xC($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x4($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x10($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x14($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x5($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x18($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0x1C($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x6($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x20($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x24($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x7($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x28($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0x2C($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x8($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x30($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x34($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0x9($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x38($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0x3C($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0xA($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x40($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x44($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0xB($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x48($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0x4C($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0xC($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x50($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x54($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0xD($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x58($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f2\n\t"
                     "mtc1 $11, $f3\n\t"
                     "cvt.s.w $f2, $f2\n\t"
                     "cvt.s.w $f3, $f3\n\t"
                     "swc1 $f10, 0x5C($8)\n\t"
                     "adda.s $f2, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "lb $11, 0xE($7)\n\t"
                     "sra $12, $11, 4\n\t"
                     "sll $11, $11, 28\n\t"
                     "sllv $12, $12, $10\n\t"
                     "srav $11, $11, $9\n\t"
                     "swc1 $f11, 0x60($8)\n\t"
                     "adda.s $f3, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "mtc1 $12, $f4\n\t"
                     "mtc1 $11, $f5\n\t"
                     "cvt.s.w $f4, $f4\n\t"
                     "cvt.s.w $f5, $f5\n\t"
                     "swc1 $f10, 0x64($8)\n\t"
                     "adda.s $f4, $f31\n\t"
                     "madda.s $f10, $f0\n\t"
                     "madd.s $f11, $f11, $f1\n\t"
                     "swc1 $f11, 0x68($8)\n\t"
                     "adda.s $f5, $f31\n\t"
                     "madda.s $f11, $f0\n\t"
                     "madd.s $f10, $f10, $f1\n\t"
                     "swc1 $f10, 0x6C($8)\n\t"
                     "addi $7, $7, 0xF\n\t"
                     "addi $8, $8, 0x70\n\t"
                     "swc1 $f10, 0x4($4)\n\t"
                     "swc1 $f11, 0x8($4)\n\t"
                     "sw $7, 0xC($4)\n\t"
                     "sw $8, 0x10($4)\n\t"
                     "j 1b\n\t"
                     "nop\n\t"
                     "3:\n\t"
                     "sw $6, 0x0($4)\n\t"
                     "swc1 $f10, 0x4($4)\n\t"
                     "swc1 $f11, 0x8($4)\n\t"
                     "sw $7, 0xC($4)\n\t"
                     "sw $8, 0x10($4)\n\t"
                     "lq $31, 0x0($29)\n\t"
                     "addi $29, $29, 0x10\n\t"
                     ".set pop\n"
                     :
                     : "r"(xap), "r"(xafilterf)
                     : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14",
                       "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f10", "$f11", "memory");
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", __nw__Q23Snd12CEAXABLKDecfUi);
#ifdef SKIP_ASM
void* Snd::CEAXABLKDecf::operator new(unsigned int size)
{
    return CODANew[0](size);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", __dl__Q23Snd12CEAXABLKDecfPv);
#ifdef SKIP_ASM
void Snd::CEAXABLKDecf::operator delete(void* p)
{
    CODADelete[0](p);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", __Q23Snd12CEAXABLKDecf);
#ifdef SKIP_ASM
Snd::CEAXABLKDecf::CEAXABLKDecf()
{
    xav.sampledatasize = 0;
    xav.numsamples = 0;
    xav.residual = 0;
    xap.sample1 = 0;
    xap.sample2 = 0;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", Feed__Q23Snd12CEAXABLKDecfPvii);
#ifdef SKIP_ASM
// Gives the decoder data to decode; -1 for no data or while it still has samples left.
int Snd::CEAXABLKDecf::Feed(void* pSampleData, int sampleDataSize, int numSamples)
{
    if (pSampleData == 0) {
        return -1;
    }
    if (xav.numsamples != 0) {
        return -1;
    }
    xav.numsamples = numSamples;
    xav.sampledatasize = sampleDataSize;
    xap.psrc = (unsigned char*)pSampleData;
    return 0;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", Decode__Q23Snd12CEAXABLKDecfPPfi);
#ifdef SKIP_ASM
// Decodes up to numSamples samples into *pDstBuf: first hands out the samples left over from the last block, then
// decodes whole 28-sample blocks straight into the output and finally one more block into xablock, keeping its unused
// samples as the residual. Returns the samples decoded.
int Snd::CEAXABLKDecf::Decode(float** pDstBuf, int numSamples)
{
    int done = 0;
    int toRead;
    int k;
    int i;
    int rem;
    float* dst;

    xap.pdst = *pDstBuf;
    if (xav.numsamples == 0) {
        return 0;
    }
    toRead = xav.numsamples;
    if (numSamples < toRead) {
        toRead = numSamples;
    }
    if (xav.residual != 0) {
        if (toRead < xav.residual) {
            k = toRead;
        } else {
            k = xav.residual;
        }
        for (i = 0; i < k; i++) {
            *xap.pdst = *xav.presidue;
            xap.pdst++;
            xav.presidue++;
        }
        toRead -= k;
        xav.numsamples -= k;
        xav.residual -= k;
        done = k;
    }
    i = toRead / 28 * 28;
    rem = toRead - i;
    xap.numframes = i;
    if (i > 0) {
        done += i;
        decodexac(&xap);
        xav.numsamples -= i;
    }
    if (rem > 0) {
        dst = xap.pdst;
        xap.numframes = rem;
        xap.pdst = &xav.xablock[2];
        decodexac(&xap);
        xav.numsamples -= rem;
        xav.presidue = xap.pdst + xap.numframes;
        xav.residual = -xap.numframes;
        xap.pdst -= 28;
        for (i = 0; i < rem; i++) {
            dst[i] = xap.pdst[i];
        }
        done += rem;
    }
    if (xav.numsamples <= 0) {
        xav.residual = 0;
    }
    return done;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", GetState__Q23Snd12CEAXABLKDecf);
#ifdef SKIP_ASM
Snd::XAFSTATE Snd::CEAXABLKDecf::GetState()
{
    XAFSTATE state;
    state.sample1 = xap.sample1;
    state.sample2 = xap.sample2;
    return state;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/eaxadecf", SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE);
#ifdef SKIP_ASM
void Snd::CEAXABLKDecf::SetState(XAFSTATE* pxas)
{
    xap.sample1 = pxas->sample1;
    xap.sample2 = pxas->sample2;
}
#endif
