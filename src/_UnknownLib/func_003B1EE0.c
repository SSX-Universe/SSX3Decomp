#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1EE0", sequence_scalable_extension);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x424];
    int scalableMode; // the extension's mode plus one
} tUnknownBitReader;

extern tUnknownBitReader* D_0050A088;
extern int layer_id; // the layer id
extern int lower_layer_prediction_horizontal_size; // the lower layer's horizontal size
extern int lower_layer_prediction_vertical_size; // the lower layer's vertical size
extern int horizontal_subsampling_factor_m; // the subsampling factors
extern int horizontal_subsampling_factor_n;
extern int vertical_subsampling_factor_m;
extern int vertical_subsampling_factor_n;
extern char D_004954F0[]; // "sequence_scalable_extension", the marker bit's label
extern char D_00495510[]; // the unsupported temporal scalability message
int Get_Bits(int bits); // reads that many bits from the bit reader
void marker_bit(char* label); // checks a marker bit
void Error__FPc(char* text); // Error(char*), C++: reports a fatal error

// Parses an MPEG-2 sequence scalable extension (sequence_scalable_extension in DevvyDont's decomp; name kept func_).
void sequence_scalable_extension(void)
{
    D_0050A088->scalableMode = Get_Bits(2) + 1;
    layer_id = Get_Bits(4);
    if (D_0050A088->scalableMode == 2) {
        lower_layer_prediction_horizontal_size = Get_Bits(0xE);
        marker_bit(D_004954F0);
        lower_layer_prediction_vertical_size = Get_Bits(0xE);
        horizontal_subsampling_factor_m = Get_Bits(5);
        horizontal_subsampling_factor_n = Get_Bits(5);
        vertical_subsampling_factor_m = Get_Bits(5);
        vertical_subsampling_factor_n = Get_Bits(5);
    }
    if (D_0050A088->scalableMode == 4) {
        Error__FPc(D_00495510);
    }
}
#endif
