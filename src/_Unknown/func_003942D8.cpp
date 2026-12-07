#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_003942D8", ActiveDrawState__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
const sDrawState* cPS2GraphicsMan::ActiveDrawState() const
{
    return reinterpret_cast<const sDrawState*>(&UnknownE88[0x50]);
}
#endif
