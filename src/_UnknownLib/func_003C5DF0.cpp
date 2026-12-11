#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5DF0", IsInited__Q23Snd6System);
#ifdef SKIP_ASM
extern signed char D_0050AA5C[];

bool Snd::System::IsInited()
{
    return D_0050AA5C[0] == 1;
}
#endif
