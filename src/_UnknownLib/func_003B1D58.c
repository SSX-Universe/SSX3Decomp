#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1D58", quant_matrix_extension);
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

extern tUnknownBitReader* ld;
extern unsigned char scan[]; // the zigzag scan order
int Get_Bits(int bits);       // reads that many bits from the bit reader

// Parses an MPEG-2 quant matrix extension (quant_matrix_extension in DevvyDont's decomp; name kept func_): for each of
// the four load flags that is set it reads 64 8-bit values in zigzag order; a luma matrix also replaces its chroma
// matrix.
void quant_matrix_extension(void)
{
    tUnknownBitReader** reader = &ld;
    {
        unsigned int loadFlag = Get_Bits(1);
        (*reader)->loadIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                tUnknownBitReader* layer = ld;
                layer->intraQuantizerMatrix[k] = value;
                layer->chromaIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->loadNonIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                tUnknownBitReader* layer = ld;
                layer->nonIntraQuantizerMatrix[k] = value;
                layer->chromaNonIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->loadChromaIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                tUnknownBitReader* layer = ld;
                layer->chromaIntraQuantizerMatrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->loadChromaNonIntraQuantizerMatrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                tUnknownBitReader* layer = ld;
                layer->chromaNonIntraQuantizerMatrix[k] = value;
            }
        }
    }
}
#endif
