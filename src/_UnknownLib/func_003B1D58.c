#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1D58", func_003B1D58);
#ifdef SKIP_ASM
// The MPEG-2 decoder's layer state (only the quantiser matrices and their load flags are named).
typedef struct {
    char Unknown000[0x10];
    int intraQuantizerMatrix[64];
    int nonIntraQuantizerMatrix[64];
    int chromaIntraQuantizerMatrix[64];
    int chromaNonIntraQuantizerMatrix[64];
    int loadIntraQuantizerMatrix;
    int loadNonIntraQuantizerMatrix;
    int loadChromaIntraQuantizerMatrix;
    int loadChromaNonIntraQuantizerMatrix;
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;
extern unsigned char D_0044C218[]; // the zigzag scan order
int func_003B1300(int bits);       // reads that many bits from the bit reader

// Parses an MPEG-2 quant matrix extension (quant_matrix_extension in DevvyDont's decomp; name kept func_): for each of
// the four load flags that is set it reads 64 8-bit values in zigzag order; a luma matrix also replaces its chroma
// matrix.
void func_003B1D58(void)
{
    tUnknownBitReader** reader = &D_0050A088;
    {
        unsigned int loadFlag = func_003B1300(1);
        (*reader)->loadIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = func_003B1300(8);
                int k = D_0044C218[i];
                tUnknownBitReader* layer = D_0050A088;
                layer->intraQuantizerMatrix[k] = value;
                layer->chromaIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = func_003B1300(1);
        D_0050A088->loadNonIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = func_003B1300(8);
                int k = D_0044C218[i];
                tUnknownBitReader* layer = D_0050A088;
                layer->nonIntraQuantizerMatrix[k] = value;
                layer->chromaNonIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = func_003B1300(1);
        D_0050A088->loadChromaIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = func_003B1300(8);
                int k = D_0044C218[i];
                tUnknownBitReader* layer = D_0050A088;
                layer->chromaIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = func_003B1300(1);
        D_0050A088->loadChromaNonIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = func_003B1300(8);
                int k = D_0044C218[i];
                tUnknownBitReader* layer = D_0050A088;
                layer->chromaNonIntraQuantizerMatrix[k] = value;
            }
        }
    }
}
#endif
