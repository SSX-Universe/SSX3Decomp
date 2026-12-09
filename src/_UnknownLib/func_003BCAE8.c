#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BCAE8", func_003BCAE8);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown0[6];
    unsigned short BitPosition; // the write position in bits
    unsigned char* Buffer;      // the output frame
} tUnknown0050AC68;

extern tUnknown0050AC68* D_0050AC68[];

// Appends the low n bits of a value, most significant first, to the encoder's output frame (DTSENC_writeBits in
// DevvyDont's decomp; name kept func_). Bytes are addressed with the index XOR 1 (the frame is stored as byte-swapped
// 16-bit words) and each one is cleared when first written.
void func_003BCAE8(int value, int n)
{
    unsigned int fieldBits = value << (0x20 - n);
    int byte;
    int room;
    int take;
    int rem;
    fieldBits = fieldBits >> (0x20 - n);
    while (n > 0) {
        byte = D_0050AC68[0]->BitPosition >> 3;
        if (byte & 1) {
            byte = byte - 1;
        } else {
            byte = byte + 1;
        }
        room = 8 - (D_0050AC68[0]->BitPosition & 7);
        if (room == 8) {
            D_0050AC68[0]->Buffer[byte] = 0;
        }
        take = (room >= n) ? n : room;
        rem = n - take;
        D_0050AC68[0]->Buffer[byte] |= (fieldBits >> rem) << (room - take);
        n = rem;
        D_0050AC68[0]->BitPosition += take;
    }
}
#endif
