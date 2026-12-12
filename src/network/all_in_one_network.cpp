// The network code's unity translation unit (PSP __sti__all_in_one_network_cpp, ssxd_dvd.map): this file holds its
// static initialiser, which GCC emits after the files' own functions (its symbol is named through
// config/static_inits.txt). The deferred inline copies follow in the inline/ units from 0x267D88, then the
// initialiser's $I stub (network/all_in_one_network_stubs).
#include "common.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// online/lobbyman's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF). The PSP build
// has no lobbyman and no such static, so its name is a descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

#include "worldpainter/worldpainterquery.h"

INCLUDE_ASM("network/all_in_one_network", func_00267468);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours, the region type above and
// worldpainterquery.h's statics. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
