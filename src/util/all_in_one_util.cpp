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

// 19 four-key curves, (0, 0.004) to (120, 0.07): each surface's default slip friction curve (PSP names
// <surface>::cfm_def::<cfm name>_data; util/surfprop.cpp's <surface>::<name>Def points at it). Four (x, y) t2Vector keys built by aggregate initialisation, the same form as
// cfm_sav_curves.h's curves in animation/cfmsavcurves: a struct with a constructor of eight float stores gives the
// same stores but other registers and scheduling (77.14%).
namespace Snow_Packed { namespace cfm_def { t2Vector Surface_Physics_Packed_PackedSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Snow_Loose { namespace cfm_def { t2Vector Surface_Physics_Loose_LooseSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Snow_Powder { namespace cfm_def { t2Vector Surface_Physics_Powder_PowderSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Snow_DeepPowder { namespace cfm_def { t2Vector Surface_Physics_DeepPowder_DeepPowderSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Ice_Surface { namespace cfm_def { t2Vector Surface_Physics_Ice_IceSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Water_Surface { namespace cfm_def { t2Vector Surface_Physics_Water_WaterSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Slush_Surface { namespace cfm_def { t2Vector Surface_Physics_Slush_SlushSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Rock_Surface { namespace cfm_def { t2Vector Surface_Physics_RidableRock_RidableRockSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Rock_WipeOut { namespace cfm_def { t2Vector Surface_Physics_WipeoutRock_WipeoutRockSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Gravel_Surface { namespace cfm_def { t2Vector Surface_Physics_Gravel_GravelSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Wood_Surface { namespace cfm_def { t2Vector Surface_Physics_Wood_WoodSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Metal_Surface { namespace cfm_def { t2Vector Surface_Physics_Metal_MetalSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Glass_Surface { namespace cfm_def { t2Vector Surface_Physics_Ice_IceSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Sand_Surface { namespace cfm_def { t2Vector Surface_Physics_Sand_SandSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Impassable { namespace cfm_def { t2Vector Surface_Physics_Impassable_ImpassableSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace BlackIce { namespace cfm_def { t2Vector Surface_Physics_BlackIce_BlackIceSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Grass { namespace cfm_def { t2Vector Surface_Physics_Grass_GrassSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Pavement { namespace cfm_def { t2Vector Surface_Physics_Pavement_PavementSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }
namespace Concrete { namespace cfm_def { t2Vector Surface_Physics_Concrete_ConcreteSlipFriction_data[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) }; } }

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
