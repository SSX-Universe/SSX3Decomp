#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C96F0", SFILTER_unpackmtpf);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x1C];
    char* Unknown1C;       // the packet being decoded
    int Unknown20;         // its frames
    int Unknown24;         // the packet player
    int Unknown28;         // frames used and not yet freed
    unsigned short Unknown2C;
    char Unknown2E[2];
    int Unknown30;         // the format version
    void* Unknown34;       // the decoder
    unsigned char Unknown38; // the channel
} tUnknownStream;

typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknownDecodeState;

void SNDPKTPLAYI_freeframes__Fiii(int player, int channel, int frames);
char* SNDPKTPLAYI_get__FiiPiT2(int player, int channel, int* frames, int* restart);
int Decode__Q23Snd10CMTBLKDecfPPfi(void* decoder, int** output, int frames);
// GetState__Q23Snd10CMTBLKDecf returns the struct by value; written with the hidden pointer so that the copy into state stays.
void GetState__Q23Snd10CMTBLKDecf(tUnknownDecodeState* defaults, void* decoder);
void SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(void* decoder, tUnknownDecodeState* state, int channel);
void SetCodecVersion__Q23Snd10CMTBLKDecfi(void* decoder, int mode);
void Feed__Q23Snd10CMTBLKDecfPvii(void* decoder, char* data, int bytes, int frames);
void* memset(void* dest, int value, int size);

// Decodes up to `frames` frames into output, fetching the next packet when the current one runs out, and
// returns how many were decoded.
int SFILTER_unpackmtpf(tUnknownStream* stream, int frames, int unused, int* output)
{
    int done = 0;
    tUnknownDecodeState state;
    tUnknownDecodeState defaults;
    int restart;

    if (stream->Unknown28) {
        SNDPKTPLAYI_freeframes__Fiii(stream->Unknown24, stream->Unknown38, stream->Unknown28);
        stream->Unknown28 = 0;
    }
    while (frames > 0) {
        int count = Decode__Q23Snd10CMTBLKDecfPPfi(stream->Unknown34, &output, frames);
        stream->Unknown2C += count;
        output += count;
        done += count;
        stream->Unknown28 += count;
        if (count < frames) {
            frames -= count;
            stream->Unknown1C = SNDPKTPLAYI_get__FiiPiT2(stream->Unknown24, stream->Unknown38, &stream->Unknown20,
                                                         &restart);
            if (stream->Unknown1C) {
                stream->Unknown2C = 0;
                if (stream->Unknown30 < 3) {
                    if (restart == 0) {
                        GetState__Q23Snd10CMTBLKDecf(&defaults, stream->Unknown34);
                        state = defaults;
                        state.Unknown8 = 1;
                        SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(stream->Unknown34, &state, 0);
                    } else {
                        GetState__Q23Snd10CMTBLKDecf(&defaults, stream->Unknown34);
                        state = defaults;
                        state.Unknown8 = 0;
                        SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(stream->Unknown34, &state, 0);
                    }
                    SetCodecVersion__Q23Snd10CMTBLKDecfi(stream->Unknown34, 0);
                } else {
                    if (restart == 0) {
                        GetState__Q23Snd10CMTBLKDecf(&defaults, stream->Unknown34);
                        state = defaults;
                        state.Unknown4 = 0;
                        state.Unknown8 = 1;
                    } else {
                        GetState__Q23Snd10CMTBLKDecf(&defaults, stream->Unknown34);
                        state = defaults;
                        state.Unknown8 = 0;
                    }
                    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(stream->Unknown34, &state, 0);
                    SetCodecVersion__Q23Snd10CMTBLKDecfi(stream->Unknown34, 1);
                }
                Feed__Q23Snd10CMTBLKDecfPvii(stream->Unknown34, stream->Unknown1C + 1, stream->Unknown20 << 2, stream->Unknown20);
            } else {
                if (frames > 0 && stream->Unknown28) {
                    memset(output, 0, frames * 4);
                }
                stream->Unknown20 = 0;
                frames = 0;
            }
        } else {
            frames -= count;
        }
    }
    return done;
}
#endif
