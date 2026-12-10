#include "common.h"
#include "cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// The unit's own file static (DevvyDont puts the unit in camera/trigger/cameratriggerfactory): a region type with
// every bit set (layer 0xFF, id 0xFFFFFF), like camera/trigger/triggeralgorithms's. No source name; a descriptive
// placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

INCLUDE_ASM("_Unknown/func_00179798", func_00179798);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours and the region type above. Its symbol gets
// this name through config/static_inits.txt (scripts/rename_static_init.py); its $I stub func_00179FA8 is another
// _Unknown file.
#endif

INCLUDE_ASM("_Unknown/func_00179798", func_00179FA8);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser above (named through config/static_inits.txt).
#endif
