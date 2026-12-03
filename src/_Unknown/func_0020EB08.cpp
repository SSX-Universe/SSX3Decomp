#include "common.h"
#include "fe/ovstatehud.h"

INCLUDE_ASM("_Unknown/func_0020EB08", _$_20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
// The last instance to go clears the shared "loaded" flag.
tUnknownHUDRiderPart::~tUnknownHUDRiderPart()
{
    if (--D_004A276C == 0) {
        D_004A2768 = 0;
    }
}
#endif
