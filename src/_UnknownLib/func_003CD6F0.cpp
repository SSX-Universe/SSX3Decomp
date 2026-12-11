#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CD6F0", initmut__Q23Snd10CMTBLKDecfPUcPQ23Snd15UTALKSTATE_CODAi);
#ifdef SKIP_ASM
// Starts the MicroTalk bit reader on new data with its first byte loaded. A whole init also reads the stream header
// (the reduced-bandwidth flag, the voicing threshold and the 64-entry fixed-gain table) and clears the reflection
// coefficients, filter history and adaptive codebook.
void Snd::CMTBLKDecf::initmut(unsigned char* data, UTALKSTATE_CODA* state, int doWholeInit)
{
    int n;
    float gainStep;
    int i;
    state->bitcount = 8;
    state->dataptr = data + 1;
    state->shiftreg = *data;
    if (doWholeInit != 0) {
        state->mode = getbits(state, 1);
        state->voicing_threshold = 0x20 - getbits(state, 4);
        n = getbits(state, 4);
        state->stepval[0] = (float)(unsigned)(n + 1) * 8.0f;
        i = getbits(state, 6);
        gainStep = (float)(unsigned)i * 0.001f + 1.04f;
        for (i = 1; i < 64; i++) {
            state->stepval[i] = state->stepval[i - 1] * gainStep;
        }
        for (i = 0; i < 12; i++) {
            state->coeff[i] = 0;
            state->output[i] = 0;
        }
        for (i = 323; i >= 0; i--) {
            state->history[i] = 0;
        }
    }
}
#endif
