#include "common.h"
#include "sndblkdecf.h"
#include "string.h"

// A code of the MicroTalk variable-length code table (the real name isn't known).
struct DECODETABLEENTRY { // descriptive name
    /* 0x0 */ int next;    // the table the next code is looked up in
    /* 0x4 */ int bits;    // the bits the code used
    /* 0x8 */ float value; // the sample it stands for
};

extern unsigned int sndbitmask[];        // bit masks by count
extern unsigned char sndvlctable[][256]; // the code for the next 8 bits, by table

namespace Snd {
extern DECODETABLEENTRY decode_table[]; // PSP name
extern float coeff_table[];             // PSP name: the reflection coefficient values
} // namespace Snd

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", __nw__Q23Snd10CMTBLKDecfUi);
#ifdef SKIP_ASM
void* Snd::CMTBLKDecf::operator new(unsigned int size)
{
    return codanewhook[0](size);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", __dl__Q23Snd10CMTBLKDecfPv);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::operator delete(void* p)
{
    codadeletehook[0](p);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", getbits__3SndPQ23Snd15UTALKSTATE_CODAi);
#ifdef SKIP_ASM
// Reads count bits.
unsigned int Snd::getbits(UTALKSTATE_CODA* state, int count)
{
    unsigned int result = state->shiftreg & sndbitmask[count];
    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", discardbits__3SndPQ23Snd15UTALKSTATE_CODAi);
#ifdef SKIP_ASM
// Drops count bits, refilling a byte when fewer than 8 are left.
void Snd::discardbits(UTALKSTATE_CODA* state, int count)
{
    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", readsamples__3SndPQ23Snd15UTALKSTATE_CODAiPfi);
#ifdef SKIP_ASM
// Decodes the excitation of one MicroTalk subframe, 108 samples. Voiced frames use the variable-length code: symbols 4
// and up are values, 2-3 a run of 7 to 70 zeros, 0-1 an escape (7 plus a unary count, then a sign bit). Unvoiced
// frames use 2-bit codes: -2, +2, or 0 in a single bit.
void Snd::readsamples(UTALKSTATE_CODA* state, int voiced, float* sample, int step)
{
    int decode_state, index, code, run, i;

    if (voiced != 0) {
        decode_state = 0;
        index = 0;
        do {
            code = sndvlctable[decode_state][state->shiftreg & 0xFF];
            decode_state = (decode_table + code)->next;
            discardbits(state, decode_table[code].bits);
            if (code >= 4) {
                sample[index] = decode_table[code].value;
                index += step;
            } else if (code >= 2) {
                run = getbits(state, 6) + 7;
                if (step * run + index > 108) {
                    run = (108 - index) / step;
                }
                for (i = 0; i < run; i++) {
                    sample[index] = 0.0f;
                    index += step;
                }
            } else {
                i = 7;
                while (getbits(state, 1) == 1) {
                    i++;
                }
                if (getbits(state, 1) == 1) {
                    sample[index] = (float)i;
                } else {
                    sample[index] = (float)-i;
                }
                index += step;
            }
        } while (index < 108);
    } else {
        for (i = 0; i < 108; i += step) {
            index = state->shiftreg & 3;
            if (index == 1) {
                sample[i] = -2.0f;
                discardbits(state, 2);
            } else if (index == 3) {
                sample[i] = 2.0f;
                discardbits(state, 2);
            } else {
                sample[i] = 0.0f;
                discardbits(state, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", interpolate__3SndPf);
#ifdef SKIP_ASM
// A symmetric six-tap smoothing filter run in place over every other float of a buffer (54 outputs).
void Snd::interpolate(float* sample)
{
    int i;
    for (i = 0x6A; i >= 0; i -= 2) {
        sample[0] = (sample[-1] + sample[1]) * 0.597385943f + (sample[-3] + sample[3]) * -0.114591561f +
                    (sample[-5] + sample[5]) * 0.0180326793f;
        sample += 2;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", reftolpc__3SndPfT1);
#ifdef SKIP_ASM
// Converts MicroTalk's 12 reflection coefficients into the 12 coefficients of the synthesis filter (lattice to direct
// form, done through the impulse response).
void Snd::reftolpc(float* ref, float* lpc)
{
    float u[12];
    float y[12];
    int i, j;
    float s;

    for (j = 10; j >= 0; j--) {
        u[j + 1] = ref[j];
    }
    u[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        s = -ref[11] * u[11];
        for (j = 10; j >= 0; j--) {
            s -= ref[j] * u[j];
            u[j + 1] = ref[j] * s + u[j];
        }
        u[0] = s;
        y[i] = s;
        {
            int k;
            for (k = 0; k < i; k++) {
                s -= lpc[k] * y[i - k - 1];
            }
        }
        lpc[i] = s;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", filter__3SndPQ23Snd15UTALKSTATE_CODAii);
#ifdef SKIP_ASM
// Runs the synthesis filter over count 12-sample blocks of the frame from index.
void Snd::filter(UTALKSTATE_CODA* state, int index, int count)
{
    float lpc[12];
    reftolpc(state->coeff, lpc);
    lpcsynthesis(count, lpc, state->output, &state->data[index]);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", initmut__Q23Snd10CMTBLKDecfPUcPQ23Snd15UTALKSTATE_CODAi);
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

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", decodemut__3SndPQ23Snd15UTALKSTATE_CODA);
#ifdef SKIP_ASM
// Decodes one MicroTalk frame (432 samples) in 4 subframes.
void Snd::decodemut(UTALKSTATE_CODA* state)
{
    float sample[118];
    float delta[12];
    int i;
    int j;
    int lar;
    int voiced;
    int offset;
    float hgain;
    float sgain;
    int imaging;
    int subwin;
    int base;

    lar = getbits(state, 6);
    voiced = lar < state->voicing_threshold;
    delta[0] = (coeff_table[lar] - state->coeff[0]) * 0.25f;
    for (j = 1; j < 4; j++)
        delta[j] = (coeff_table[getbits(state, 6)] - state->coeff[j]) * 0.25f;
    for (j = 4; j < 12; j++)
        delta[j] = (coeff_table[getbits(state, 5) + 16] - state->coeff[j]) * 0.25f;

    for (i = 0; i < 4; i++) {
        offset = (i + 2) * 108 - getbits(state, 8);
        hgain = (float)(unsigned int)getbits(state, 4) * 0.06666667014360428f;
        sgain = state->stepval[getbits(state, 6)];
        if (state->mode == 0) {
            readsamples(state, voiced, &sample[5], 1);
        } else {
            imaging = getbits(state, 1);
            subwin = getbits(state, 1);
            readsamples(state, voiced, &sample[5 + imaging], 2);
            if (subwin) {
                for (j = 0; j < 108; j += 2)
                    sample[j + 6 - imaging] = 0.0f;
            } else {
                for (j = 0; j < 5; j++)
                    sample[j] = 0.0f;
                for (j = 113; j < 118; j++)
                    sample[j] = 0.0f;
                interpolate(sample + 6 - imaging);
                sgain *= 0.5f;
            }
        }
        base = i * 108;
        for (j = 0; j < 108; j++)
            state->data[base + j] = hgain * state->history[offset + j] + sgain * sample[5 + j];
    }

    __builtin_memcpy(state->history, &state->data[108], sizeof(state->history));

    for (j = 0; j < 12; j++)
        state->coeff[j] += delta[j];
    filter(state, 0, 1);
    for (j = 0; j < 12; j++)
        state->coeff[j] += delta[j];
    filter(state, 12, 1);
    for (j = 0; j < 12; j++)
        state->coeff[j] += delta[j];
    filter(state, 24, 1);
    for (j = 0; j < 12; j++)
        state->coeff[j] += delta[j];
    filter(state, 36, 33);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", __Q23Snd10CMTBLKDecf);
#ifdef SKIP_ASM
Snd::CMTBLKDecf::CMTBLKDecf()
{
    mbufframes = 0;
    mCodecVersion = 1;
    mRemainingSamples = 0;
    mSampleDataSize = 0;
    mRawframes = 0;
    mOffset = 0;
    mdoWholeInit = 0;
    mHasPCMData = 0;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", Feed__Q23Snd10CMTBLKDecfPvii);
#ifdef SKIP_ASM
// Gives the decoder data to decode and starts the bit reader on it; -1 for no data or while it still has samples
// left. With codec version 1 a first byte of 0xEE marks raw PCM samples following the frame.
int Snd::CMTBLKDecf::Feed(void* pSampleData, int sampleDataSize, int numSamples)
{
    unsigned char* data = (unsigned char*)pSampleData;
    int version;
    if (data == 0) {
        return -1;
    }
    if (mRemainingSamples != 0) {
        return -1;
    }
    version = mCodecVersion;
    mRemainingSamples = numSamples;
    mSampleDataSize = sampleDataSize;
    mbufframes = 0;
    mpSrc = data;
    if (version == 1) {
        if (*data == 0xEE) {
            mHasPCMData = version;
        } else {
            mHasPCMData = 0;
        }
        initmut(data + 1, &mutstate, mdoWholeInit);
    } else {
        initmut(data, &mutstate, mdoWholeInit);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", Decode__Q23Snd10CMTBLKDecfPPfi);
#ifdef SKIP_ASM
// Decodes up to numSamples samples into *pDstBuf: copies out of the decoded frame and decodes the next one whenever
// it runs out. With codec version 1 each frame may be followed by a patch of raw big-endian 16-bit samples that
// overwrites it from an offset. Returns the samples written, 0 at the end of the fed data.
int Snd::CMTBLKDecf::Decode(float** pDstBuf, int numSamples)
{
    int chunk = mbufframes;
    int n, rem;
    if (mRemainingSamples == 0) {
        return 0;
    }
    n = mRemainingSamples;
    if (numSamples < n)
        n = numSamples;
    mpDst = *pDstBuf;
    rem = n;
    while (rem > 0) {
        int bytes;
        if (rem < chunk)
            chunk = rem;
        bytes = chunk * 4;
        rem -= chunk;
        memcpy(mpDst, (char*)((0x1B0 - mbufframes) * 4 + (int)this) + 0x684, bytes);
        mpDst = (float*)((char*)mpDst + bytes);
        mbufframes -= chunk;
        if (rem > 0) {
            decodemut(&mutstate);
            mbufframes = 432;
            chunk = 432;
            if (mCodecVersion == 1) {
                unsigned char* src = mutstate.dataptr;
                unsigned char* pcmSrc;
                pcmSrc = mpSrc = src - 1;
                if (mHasPCMData != 0) {
                    unsigned char* pi = (unsigned char*)&mOffset;
                    unsigned char* pn = (unsigned char*)&mRawframes;
                    float* pcmDst;
                    short j;
                    char swapped[2];
                    pi[0] = pcmSrc[1];
                    pi[1] = pcmSrc[0];
                    pn[0] = src[2];
                    pn[1] = src[1];
                    pcmSrc += 4;
                    mpSrc = mpSrc + mRawframes * 2 + 4;
                    pcmDst = &mutstate.data[mOffset];
                    mutstate.dataptr = mpSrc + 1;
                    for (j = 0; j < mRawframes; j++) {
                        swapped[0] = pcmSrc[1];
                        swapped[1] = pcmSrc[0];
                        pcmSrc += 2;
                        *pcmDst++ = (float)*(short*)swapped;
                    }
                    mHasPCMData = 0;
                }
                if (*mpSrc == 238)
                    mHasPCMData = 1;
                mutstate.bitcount = 8;
                mutstate.shiftreg = *mutstate.dataptr;
                mutstate.dataptr++;
            }
        }
    }
    mRemainingSamples -= n;
    return n;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", GetState__Q23Snd10CMTBLKDecf);
#ifdef SKIP_ASM
Snd::MTFSTATE Snd::CMTBLKDecf::GetState()
{
    MTFSTATE state;
    state.shiftreg = mutstate.shiftreg;
    state.doWholeInit = mdoWholeInit;
    state.bufframes = mbufframes;
    return state;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::SetState(MTFSTATE* pstate, int ignoresamples)
{
    mutstate.shiftreg = pstate->shiftreg;
    mdoWholeInit = pstate->doWholeInit;
    mbufframes = pstate->bufframes;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", SetCodecVersion__Q23Snd10CMTBLKDecfi);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::SetCodecVersion(int codecversion)
{
    mCodecVersion = codecversion;
}
#endif
