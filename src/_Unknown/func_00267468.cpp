#include "common.h"
#include "cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// online/lobbyman's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF). The PSP build
// has no lobbyman and no such static, so its name is a descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

#include "worldpainter/worldpainterquery.h"

INCLUDE_ASM("_Unknown/func_00267468", func_00267468);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours, the region type above and
// worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
