#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395320", GetDTV__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::GetDTV() const
{
    return mDTV;
}
#endif
