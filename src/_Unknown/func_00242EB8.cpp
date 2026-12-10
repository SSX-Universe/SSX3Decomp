#include "common.h"
#include "cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// This unit's own file static (as in online/lobbyman and animation/gameanimmap): a region type with every bit
// set (layer 0xFF, id 0xFFFFFF), a descriptive placeholder name (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

#include "worldpainter/worldpainterquery.h"
#include "main/ssxapp.h"
#include "bx/bxutil.h"

INCLUDE_ASM("_Unknown/func_00242EB8", func_00242EB8);
#ifdef SKIP_ASM
// The static initialiser/destroyer of the unit that defines the application object and the game-mode random
// number generator (PSP: __sti__all_in_one_main_cpp builds both, as ssxApp and GMrandom). GCC builds it from
// cfm_sav.h's colours, the region type above, worldpainterquery.h's statics and the two objects below; its
// symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py).
cSSXApp ssxApp;
cRandom GMrandom;
#endif
