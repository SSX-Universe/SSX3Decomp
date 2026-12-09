#include "common.h"
#include "fe/ovstatehud.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", __20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
tUnknownHUDRiderPart::tUnknownHUDRiderPart()
{
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    func_0020EC18(screen, screen);
    D_004A276C++;
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", _$_20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
// The last instance to go clears the shared "loaded" flag.
tUnknownHUDRiderPart::~tUnknownHUDRiderPart()
{
    if (--D_004A276C == 0) {
        D_004A2768 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EB50__20tUnknownHUDRiderPartRC5tRectT1);

INCLUDE_ASM("_Unknown/tUnknownHUDRiderPart", func_0020EC18__20tUnknownHUDRiderPartRC5tRectT1);
