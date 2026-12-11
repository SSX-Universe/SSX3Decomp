#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1AB0", sequence_extension);
#ifdef SKIP_ASM
// The bit reader layer state, as far as the sequence extension touches it (see sequence_header).
struct tUnknownLayerData {
    /* 0x000 */ char Unknown000[0x420];
    /* 0x420 */ int Mpeg2Flag;
    /* 0x424 */ int ScalableMode;
};

extern struct tUnknownLayerData* D_0050A088;
extern int layer_id;
extern int profile_and_level_indication; // profile and level
extern int progressive_sequence; // progressive sequence
extern int chroma_format; // chroma format
extern int low_delay; // low delay
extern int frame_rate_extension_n; // frame rate extension numerator
extern int frame_rate_extension_d; // frame rate extension denominator
extern int frame_rate_code; // frame rate code
extern int bit_rate_value; // bit rate value
extern int vbv_buffer_size; // vbv buffer size
extern int D_005094EC; // profile
extern int D_005094F0; // level
extern int horizontal_size; // horizontal size
extern int vertical_size; // vertical size
extern float bit_rate;  // bit rate in bits per second (value * 400)
extern float frame_rate;  // frame rate
extern float frame_rate_Table[]; // frame rate for each code
extern char D_004954B8[]; // "sequence_extension"

int Get_Bits(int bits);     // reads that many bits
void marker_bit(char* where); // checks a marker bit

// Parses an MPEG-2 sequence extension (sequence_extension in the reference decoder): profile and level, chroma format,
// the size, bit rate and buffer extensions, and the frame rate as the code's rate scaled by (n + 1) / (d + 1).
void sequence_extension(void)
{
    int horizontalExtension;
    int verticalExtension;
    int bitRateExtension;
    int vbvExtension;
    struct tUnknownLayerData* layer = D_0050A088;
    layer->Mpeg2Flag = 1;
    layer->ScalableMode = 0;
    layer_id = 0;
    profile_and_level_indication = Get_Bits(8);
    progressive_sequence = Get_Bits(1);
    chroma_format = Get_Bits(2);
    horizontalExtension = Get_Bits(2);
    verticalExtension = Get_Bits(2);
    bitRateExtension = Get_Bits(12);
    marker_bit(D_004954B8);
    vbvExtension = Get_Bits(8);
    low_delay = Get_Bits(1);
    frame_rate_extension_n = Get_Bits(2);
    frame_rate_extension_d = Get_Bits(5);
    frame_rate = frame_rate_Table[frame_rate_code] * ((float)(frame_rate_extension_n + 1) / (float)(frame_rate_extension_d + 1));
    if ((profile_and_level_indication >> 7) & 1) {
        if ((profile_and_level_indication & 0xF) == 5) {
            D_005094EC = 133;
            D_005094F0 = 8;
        }
    } else {
        D_005094EC = profile_and_level_indication >> 4;
        D_005094F0 = profile_and_level_indication & 0xF;
    }
    horizontal_size = (horizontalExtension << 12) | (horizontal_size & 0xFFF);
    vertical_size = (verticalExtension << 12) | (vertical_size & 0xFFF);
    bit_rate_value = bit_rate_value + (bitRateExtension << 18);
    bit_rate = bit_rate_value * 400.0f;
    vbv_buffer_size = vbv_buffer_size + (vbvExtension << 10);
}
#endif
