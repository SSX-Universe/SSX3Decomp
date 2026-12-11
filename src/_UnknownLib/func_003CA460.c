#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA460", SFILTER_unpackxapf);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names); see SFILTER_unpackmtpf for the same kind of stream.
typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;         // the output sink
    short* Unknown20;      // the packet being decoded
    int Unknown24;         // its frames
    int Unknown28;         // frames used and not yet freed
    int Unknown2C;         // the format version
    int Unknown30;         // the packet player
    int Unknown34;         // frames written since the last packet
    unsigned char Unknown38; // the channel
} tUnknownStream;

void SNDPKTPLAYI_freeframes__Fiii(int player, int channel, int frames);
short* SNDPKTPLAYI_get__FiiPiT2(int player, int channel, int* frames, int* restart);
int Decode__Q23Snd12CEAXABLKDecfPPfi(int source, int** output, int count);
void Feed__Q23Snd12CEAXABLKDecfPvii(int sink, short* data, int size, int count);
void SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(int sink, const float* xy);
void* memset(void* dest, int value, int size);

// Writes up to `count` frames to the sink, fetching the next packet when the current one runs out, and returns how
// many were written.
int SFILTER_unpackxapf(tUnknownStream* stream, int count, int unused, int* output)
{
    int first = 0;
    int done = 0;
    int restart;
    float xy[2];
    if (stream->Unknown34) {
        SNDPKTPLAYI_freeframes__Fiii(stream->Unknown30, stream->Unknown38, stream->Unknown34);
        stream->Unknown34 = 0;
    }
    while (count > 0) {
        int written = Decode__Q23Snd12CEAXABLKDecfPPfi(stream->Unknown1C, &output, count);
        stream->Unknown28 += written;
        output += written;
        done += written;
        stream->Unknown34 += written;
        if (written < count) {
            count -= written;
            stream->Unknown20 = SNDPKTPLAYI_get__FiiPiT2(stream->Unknown30, stream->Unknown38, &stream->Unknown24,
                                                         &restart);
            if (stream->Unknown20) {
                if (stream->Unknown2C <= 2) {
                    first = 1;
                }
                if (first) {
                    xy[0] = stream->Unknown20[0];
                    xy[1] = stream->Unknown20[1];
                    SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(stream->Unknown1C, xy);
                    stream->Unknown20 += 2;
                }
                stream->Unknown28 = 0;
                Feed__Q23Snd12CEAXABLKDecfPvii(stream->Unknown1C, stream->Unknown20, stream->Unknown24 * 4, stream->Unknown24);
            } else {
                if (count > 0 && stream->Unknown34) {
                    memset(output, 0, count * 4);
                }
                count = 0;
            }
        } else {
            count -= written;
        }
    }
    return done;
}
#endif
