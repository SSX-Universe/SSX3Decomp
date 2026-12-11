#include "common.h"
#include "mpeg2dec.h"

INCLUDE_ASM("_UnknownLib/func_003B1D58", quant_matrix_extension);
#ifdef SKIP_ASM
extern layer_data* ld;
extern unsigned char scan[]; // the zigzag scan order
int Get_Bits(int bits);       // reads that many bits from the bit reader

// Parses an MPEG-2 quant matrix extension (quant_matrix_extension in DevvyDont's decomp; name kept func_): for each of
// the four load flags that is set it reads 64 8-bit values in zigzag order; a luma matrix also replaces its chroma
// matrix.
void quant_matrix_extension(void)
{
    layer_data** reader = &ld;
    {
        unsigned int loadFlag = Get_Bits(1);
        (*reader)->load_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                layer_data* layer = ld;
                layer->intra_quantizer_matrix[k] = value;
                layer->chroma_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_non_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                layer_data* layer = ld;
                layer->non_intra_quantizer_matrix[k] = value;
                layer->chroma_non_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_chroma_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                layer_data* layer = ld;
                layer->chroma_intra_quantizer_matrix[k] = value;
            }
        }
    }
    {
        unsigned int loadFlag = Get_Bits(1);
        ld->load_chroma_non_intra_quantizer_matrix = loadFlag;
        if (loadFlag != 0) {
            int i;
            for (i = 0; i < 64; i++) {
                unsigned int value = Get_Bits(8);
                int k = scan[i];
                layer_data* layer = ld;
                layer->chroma_non_intra_quantizer_matrix[k] = value;
            }
        }
    }
}
#endif
