#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD6F0", func_003CD6F0);
#ifdef SKIP_ASM
// The MicroTalk decoder's state; only what this function uses is declared.
typedef struct {
    const unsigned char* Unknown00; // the next byte
    unsigned int Unknown04;         // the bit buffer
    int Unknown08;                  // the number of bits in it
    int Unknown0C;                  // the reduced-bandwidth flag
    int Unknown10;                  // the voiced threshold
    float Unknown14[64];            // the fixed-gain table
    float Unknown114[12];           // the reflection coefficients
    float Unknown144[12];           // the filter history
    float Unknown174[324];          // the adaptive codebook
} tUnknownUtkState;

unsigned int func_003CD1F8(tUnknownUtkState* stream, int count); // reads count bits

// Starts a MicroTalk decoder on new data (CMTBLKDecf_initmut in DevvyDont's decomp; name kept func_): points the bit
// reader at the data with its first byte loaded. A whole init also reads the stream header (the reduced-bandwidth flag,
// the voiced threshold and the 64-entry fixed-gain table) and clears the reflection coefficients, filter history and
// adaptive codebook.
void func_003CD6F0(char* decoder, unsigned char* data, char* stateMem, int wholeInit)
{
    tUnknownUtkState* utkState = (tUnknownUtkState*)stateMem;
    int n;
    float gainStep;
    int i;

    utkState->Unknown08 = 8;
    utkState->Unknown00 = data + 1;
    utkState->Unknown04 = *data;
    if (wholeInit != 0) {
        utkState->Unknown0C = func_003CD1F8(utkState, 1);
        utkState->Unknown10 = 0x20 - func_003CD1F8(utkState, 4);
        n = func_003CD1F8(utkState, 4);
        utkState->Unknown14[0] = (float)(unsigned)(n + 1) * 8.0f;
        i = func_003CD1F8(utkState, 6);
        gainStep = (float)(unsigned)i * 0.001f + 1.04f;
        for (i = 1; i < 64; i++) {
            utkState->Unknown14[i] = utkState->Unknown14[i - 1] * gainStep;
        }
        for (i = 0; i < 12; i++) {
            utkState->Unknown114[i] = 0;
            utkState->Unknown144[i] = 0;
        }
        for (i = 323; i >= 0; i--) {
            utkState->Unknown174[i] = 0;
        }
    }
}
#endif
