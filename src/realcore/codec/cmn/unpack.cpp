#include "common.h"
#include "refpack.h"

INCLUDE_ASM("realcore/codec/cmn/unpack", unpackz);

INCLUDE_ASM("realcore/codec/cmn/unpack", unpack);
#ifdef SKIP_ASM
int unpack(const void* src, void* dst)
{
    return unpackz(src, dst);
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", unpacksizez);
