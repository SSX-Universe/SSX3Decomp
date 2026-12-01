#include "common.h"
#include "fe/ovstatehud.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/t2Vector_ctor", __20tUnknownHUDRiderPart);
#ifdef SKIP_ASM
tUnknownHUDRiderPart::tUnknownHUDRiderPart()
{
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    func_0020EC18(screen, screen);
    D_004A276C++;
}
#endif
