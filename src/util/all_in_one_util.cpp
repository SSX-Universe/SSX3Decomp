// The util code's unity translation unit (PSP __sti__all_in_one_util_cpp): the PS2 built the util/*.cpp files as one
// unit, too. This file holds what GCC emits at the end of it after the files' own functions: the deferred helpers
// and template instantiations (the debug-print stub), and the unit's static initialiser (its symbol is named through
// config/static_inits.txt). The deferred inline copies follow in the inline/ units, then the initialiser's $I/$D
// stubs (util/all_in_one_util_stubs).
#include "common.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

INCLUDE_ASM("util/all_in_one_util", func_002D2948__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_002D2948(const char* format, ...)
{
    return format;
}
#endif

#ifdef SKIP_ASM
// Four points of a curve, (0, 0.004) to (120, 0.07) (no source name or header known; this unit builds 19 copies,
// D_004D5120 to D_004D5360, one every 0x20 bytes).
struct tCurve {
    tCurve()
    {
        Y0 = 0.004f;
        X0 = 0.0f;
        X1 = 40.0f;
        Y1 = 0.017f;
        X2 = 80.0f;
        Y2 = 0.04f;
        X3 = 120.0f;
        Y3 = 0.07f;
    }
    float X0;
    float Y0;
    float X1;
    float Y1;
    float X2;
    float Y2;
    float X3;
    float Y3;
};
tCurve D_004D5120;
tCurve D_004D5140;
tCurve D_004D5160;
tCurve D_004D5180;
tCurve D_004D51A0;
tCurve D_004D51C0;
tCurve D_004D51E0;
tCurve D_004D5200;
tCurve D_004D5220;
tCurve D_004D5240;
tCurve D_004D5260;
tCurve D_004D5280;
tCurve D_004D52A0;
tCurve D_004D52C0;
tCurve D_004D52E0;
tCurve D_004D5300;
tCurve D_004D5320;
tCurve D_004D5340;
tCurve D_004D5360;

// The menu colours (names from the symbol map; util/menu.cpp reads kGraphBackColor and kGraphLineColor).
tARGB kBoxSelectedColor(0.2f, 0.7f, 0.7f, 1.4f);
tARGB kBoxUnselectedColor(0.3f, 0.5f, 0.5f, 1.0f);
tRGB kTextSelectedColor(0.5f, 1.97f, 0.3f);
tRGB kTextUnselectedColor(1.2f, 1.2f, 0.6f);
tARGB kGraphBackColor(1.0f, 0.6f, 0.6f, 0.9f);
tARGB kGraphLineColor(1.0f, 0.0f, 0.0f, 0.0f);
tARGB kGraphCursorColor(1.0f, 0.9f, 0.9f, 0.4f);
#endif

#include "worldpainter/worldpainterquery.h"


INCLUDE_ASM("util/all_in_one_util", func_002D2988__Fii);
#ifdef SKIP_ASM
// 77.14%: the same stores; the scheduling and registers differ (see docs/problematic_functions.md).
// The unit's static initialiser, which GCC builds from cfm_sav.h's colours, the curves and menu colours above
// and worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
