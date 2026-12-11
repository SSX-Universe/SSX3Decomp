#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC938", process_raw_block);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    float Unknown04;
    float Unknown08;
    unsigned char* Unknown0C;
    float* Unknown10;
} tUnknown003CC938;

// Reads a big-endian 16-bit sample.
static inline short func_003CC938_read(const unsigned char* data)
{
    short value;
    ((unsigned char*)&value)[0] = data[1];
    ((unsigned char*)&value)[1] = data[0];
    return value;
}

void process_raw_block(tUnknown003CC938* stream)
{
    unsigned int i;
    if (*stream->Unknown0C != 0xEE) {
        return;
    }
    stream->Unknown0C++;
    stream->Unknown04 = func_003CC938_read(stream->Unknown0C);
    stream->Unknown0C += 2;
    stream->Unknown08 = func_003CC938_read(stream->Unknown0C);
    stream->Unknown0C += 2;
    for (i = 0; i < 0x1C; i++) {
        *stream->Unknown10 = func_003CC938_read(stream->Unknown0C);
        stream->Unknown10++;
        stream->Unknown0C += 2;
    }
}
#endif
