#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1AB0", func_003B1AB0);
#ifdef SKIP_ASM
// The bit reader layer state, as far as the sequence extension touches it (see func_003B14F0).
struct tUnknownLayerData {
    /* 0x000 */ char Unknown000[0x420];
    /* 0x420 */ int Mpeg2Flag;
    /* 0x424 */ int ScalableMode;
};

extern struct tUnknownLayerData* D_0050A088;
extern int D_005095DC;
extern int D_00509520; // profile and level
extern int D_00509524; // progressive sequence
extern int D_00509528; // chroma format
extern int D_0050952C; // low delay
extern int D_00509530; // frame rate extension numerator
extern int D_00509534; // frame rate extension denominator
extern int D_00509510; // frame rate code
extern int D_00509514; // bit rate value
extern int D_00509518; // vbv buffer size
extern int D_005094EC; // profile
extern int D_005094F0; // level
extern int D_005094F4; // horizontal size
extern int D_005094F8; // vertical size
extern float D_00509504;  // bit rate in bits per second (value * 400)
extern float D_00509508;  // frame rate
extern float D_0044C388[]; // frame rate for each code
extern char D_004954B8[]; // "sequence_extension"

int func_003B1300(int bits);     // reads that many bits
void func_003B2360(char* where); // checks a marker bit

// Parses an MPEG-2 sequence extension (sequence_extension in the reference decoder): profile and level, chroma format,
// the size, bit rate and buffer extensions, and the frame rate as the code's rate scaled by (n + 1) / (d + 1).
void func_003B1AB0(void)
{
    int horizontalExtension;
    int verticalExtension;
    int bitRateExtension;
    int vbvExtension;
    struct tUnknownLayerData* layer = D_0050A088;
    layer->Mpeg2Flag = 1;
    layer->ScalableMode = 0;
    D_005095DC = 0;
    D_00509520 = func_003B1300(8);
    D_00509524 = func_003B1300(1);
    D_00509528 = func_003B1300(2);
    horizontalExtension = func_003B1300(2);
    verticalExtension = func_003B1300(2);
    bitRateExtension = func_003B1300(12);
    func_003B2360(D_004954B8);
    vbvExtension = func_003B1300(8);
    D_0050952C = func_003B1300(1);
    D_00509530 = func_003B1300(2);
    D_00509534 = func_003B1300(5);
    D_00509508 = D_0044C388[D_00509510] * ((float)(D_00509530 + 1) / (float)(D_00509534 + 1));
    if ((D_00509520 >> 7) & 1) {
        if ((D_00509520 & 0xF) == 5) {
            D_005094EC = 133;
            D_005094F0 = 8;
        }
    } else {
        D_005094EC = D_00509520 >> 4;
        D_005094F0 = D_00509520 & 0xF;
    }
    D_005094F4 = (horizontalExtension << 12) | (D_005094F4 & 0xFFF);
    D_005094F8 = (verticalExtension << 12) | (D_005094F8 & 0xFFF);
    D_00509514 = D_00509514 + (bitRateExtension << 18);
    D_00509504 = D_00509514 * 400.0f;
    D_00509518 = D_00509518 + (vbvExtension << 10);
}
#endif
