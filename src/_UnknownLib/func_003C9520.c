#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9520", SFILTER_unpackmtlf);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
} tUnknown003C9520;

typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003CE078;

int Decode__Q23Snd10CMTBLKDecfPPfi(int handle, int** output, int count);
void SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(int handle, tUnknown003CE078* request, int flags);
void Feed__Q23Snd10CMTBLKDecfPvii(int handle, int source, int size, int count);

int SFILTER_unpackmtlf(tUnknown003C9520* stream, int count, int unused, int* output)
{
    while (count > 0) {
        int read = Decode__Q23Snd10CMTBLKDecfPPfi(stream->Unknown1C, &output, count);
        output += read;
        stream->Unknown20 += read;
        count -= read;
        if (read < count) {
            tUnknown003CE078 request;
            int size;
            stream->Unknown20 = stream->Unknown24;
            request.Unknown04 = 0;
            request.Unknown00 = 0;
            request.Unknown08 = 1;
            SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(stream->Unknown1C, &request, 0);
            size = stream->Unknown28 - stream->Unknown24 + 1;
            Feed__Q23Snd10CMTBLKDecfPvii(stream->Unknown1C, stream->Unknown2C, size * 4, size);
        }
    }
    return 1;
}
#endif
