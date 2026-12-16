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
#include "vector.h"

// 19 four-key curves, (0, 0.004) to (120, 0.07), one per surface (util/surfprop.cpp points each surface record
// at one; no source names known). Four (x, y) t2Vector keys built by aggregate initialisation, the same form as
// cfm_sav_curves.h's curves in animation/cfmsavcurves: a struct with a constructor of eight float stores gives the
// same stores but other registers and scheduling (77.14%).
t2Vector D_004D5120[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5140[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5160[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5180[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D51A0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D51C0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D51E0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5200[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5220[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5240[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5260[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5280[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D52A0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D52C0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D52E0[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5300[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5320[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5340[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004D5360[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };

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
// The unit's static initialiser, which GCC builds from cfm_sav.h's colours, the curves and menu colours above
// and worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
