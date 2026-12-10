#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAC88", func_003CAC88);
#ifdef SKIP_ASM
// The time-stretch filter's state; only what this function uses is declared (see func_003CAFD0).
typedef struct {
    char Unknown00[0x2C];
    int Unknown2C;     // the window size, in frames
    int Unknown30;     // the frames of input left
    int Unknown34;     // the frames held in Unknown40
    int Unknown38;     // the output frames ready
    int Unknown3C;     // the output read index
    int Unknown40[0x1FE]; // the window kept for the next call
    int Unknown838[1]; // the output
} tUnknownStretchState;

void func_003C51E8(void* dest, void* source, int size);
void func_003CAA28(void* a, void* b, void* out, int size, int shift); // crossfade

// Applies the time-stretcher's action to the next window of input (applyaction in DevvyDont's decomp; name kept
// func_): with no shift the window is copied to the output buffer; a positive shift copies part of it and cross-fades
// the rest with the next window; a negative shift cross-fades and then copies the extra frames. Updates the input left,
// the output frames ready and the input cursor, and resets the pending-window count and the output read index.
void func_003CAC88(tUnknownStretchState* stretcher, char** cursor, int shift)
{
    char* prevBlock;
    char* nextBlock;
    if (stretcher->Unknown34 > 0) {
        prevBlock = (char*)&stretcher->Unknown40[0];
        nextBlock = *cursor;
    } else {
        prevBlock = *cursor;
        nextBlock = prevBlock + stretcher->Unknown2C * 4;
    }
    if (shift == 0) {
        func_003C51E8(&stretcher->Unknown838[0], prevBlock, stretcher->Unknown2C * 4);
        stretcher->Unknown30 = stretcher->Unknown30 - stretcher->Unknown2C;
        stretcher->Unknown38 = stretcher->Unknown2C;
        *cursor = nextBlock;
    } else {
        if (shift > 0) {
            int shiftBytes = shift * 4;
            func_003C51E8(&stretcher->Unknown838[0], prevBlock, shiftBytes);
            func_003CAA28(prevBlock, nextBlock, &stretcher->Unknown838[shift], stretcher->Unknown2C, shift);
            stretcher->Unknown30 = stretcher->Unknown30 - stretcher->Unknown2C;
            stretcher->Unknown38 = stretcher->Unknown2C + shift;
            *cursor = nextBlock;
        } else {
            int blockLen, consumed, n;
            func_003CAA28(prevBlock, nextBlock, &stretcher->Unknown838[0], stretcher->Unknown2C, shift);
            blockLen = stretcher->Unknown2C;
            func_003C51E8(&stretcher->Unknown838[blockLen], nextBlock - shift * 4, (blockLen + shift) * 4);
            n = stretcher->Unknown2C;
            consumed = n * 2;
            stretcher->Unknown30 = stretcher->Unknown30 - consumed;
            stretcher->Unknown38 = consumed + shift;
            *cursor = nextBlock + n * 4;
        }
    }
    stretcher->Unknown34 = 0;
    stretcher->Unknown3C = 0;
}
#endif
