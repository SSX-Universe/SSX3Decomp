// Descriptive file name (marked). A camera translation unit with no functions of its own: the debug-print stub, a
// static initialiser for header statics and its $I stub, after camera/race/allspinchasealgo (camera files each have
// their own initialiser on the PS2). Neither the PSP nor July 17 names its file; probably a camera file whose code
// is compiled out in retail.
#include "common.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

INCLUDE_ASM("camera/camerastatics", func_00179758__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00179758(const char* format, ...)
{
    return format;
}
#endif

#ifdef SKIP_ASM
// The unit's own file static (DevvyDont puts the unit in camera/trigger/cameratriggerfactory): a region type with
// every bit set (layer 0xFF, id 0xFFFFFF), like camera/trigger/triggeralgorithms's. No source name; a descriptive
// placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

INCLUDE_ASM("camera/camerastatics", func_00179798);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours and the region type above. Its symbol gets
// this name through config/static_inits.txt (scripts/rename_static_init.py); its $I stub func_00179FA8 is another
// _Unknown file.
#endif

INCLUDE_ASM("camera/camerastatics", func_00179FA8);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser above (named through config/static_inits.txt).
#endif
