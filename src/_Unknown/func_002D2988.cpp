#include "common.h"
#include "cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// Four points of a curve, (0, 0.004) to (120, 0.07) (no source name or header known; this unit builds 20 copies,
// D_004D5120 to D_004D5360, one every 0x20 bytes).
struct tUnknownCurve {
    tUnknownCurve()
    {
        X0 = 0.0f;
        Y0 = 0.004f;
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
tUnknownCurve D_004D5120;
tUnknownCurve D_004D5140;
tUnknownCurve D_004D5160;
tUnknownCurve D_004D5180;
tUnknownCurve D_004D51A0;
tUnknownCurve D_004D51C0;
tUnknownCurve D_004D51E0;
tUnknownCurve D_004D5200;
tUnknownCurve D_004D5220;
tUnknownCurve D_004D5240;
tUnknownCurve D_004D5260;
tUnknownCurve D_004D5280;
tUnknownCurve D_004D52A0;
tUnknownCurve D_004D52C0;
tUnknownCurve D_004D52E0;
tUnknownCurve D_004D5300;
tUnknownCurve D_004D5320;
tUnknownCurve D_004D5340;
tUnknownCurve D_004D5360;
tUnknownCurve D_004D5380;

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

INCLUDE_ASM("_Unknown/func_002D2988", func_002D2988__Fii);
#ifdef SKIP_ASM
// 68.00%: rough; ours makes 8 more float stores than retail (about two colour objects too many) and the
// scheduling differs (see docs/problematic_functions.md).
// The unit's static initialiser, which GCC builds from cfm_sav.h's colours, the curves and menu colours above
// and worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
