#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CDDE8", func_003CDDE8);
#ifdef SKIP_ASM
// A MicroTalk decoder (devvy: CMTBLKDecf); only the members this function sets are declared.
typedef struct {
    char Unknown000[0xD44];
    int UnknownD44; // rewound to 0
    unsigned char* UnknownD48; // the data
    char UnknownD4C[8];
    int UnknownD54; // frames left
    int UnknownD58; // size in bytes
    int UnknownD5C; // the whole-init flag
    int UnknownD60; // set when the first byte is the 0xEE marker
    int UnknownD64; // the codec version
} tUnknownMicroTalkDecoder;

void func_003CD6F0(void* decoder, unsigned char* data, void* decoder2, int wholeInit);

// Gives the decoder data to decode and starts it; -1 for no data or while it still has frames left.
int func_003CDDE8(tUnknownMicroTalkDecoder* decoder, unsigned char* data, int size, int frames)
{
    int version;
    if (data == 0) {
        return -1;
    }
    if (decoder->UnknownD54 != 0) {
        return -1;
    }
    version = decoder->UnknownD64;
    decoder->UnknownD54 = frames;
    decoder->UnknownD58 = size;
    decoder->UnknownD44 = 0;
    decoder->UnknownD48 = data;
    if (version == 1) {
        if (*data == 0xEE) {
            decoder->UnknownD60 = version;
        } else {
            decoder->UnknownD60 = 0;
        }
        func_003CD6F0(decoder, data + 1, decoder, decoder->UnknownD5C);
    } else {
        func_003CD6F0(decoder, data, decoder, decoder->UnknownD5C);
    }
    return 0;
}
#endif
