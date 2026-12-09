#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CE078", func_003CE078);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknownDecodeState;

typedef struct {
    char Unknown000[4];
    int Unknown004;
    char Unknown008[0xD44 - 8];
    int UnknownD44;
    char UnknownD48[0xD5C - 0xD48];
    int UnknownD5C;
} tUnknownDecoder;

// Returns the decoder's current state.
tUnknownDecodeState func_003CE078(tUnknownDecoder* decoder)
{
    tUnknownDecodeState state;
    state.Unknown0 = decoder->Unknown004;
    state.Unknown8 = decoder->UnknownD5C;
    state.Unknown4 = decoder->UnknownD44;
    return state;
}
#endif
