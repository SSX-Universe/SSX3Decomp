#include "common.h"
#include "cfm_sav.h"
#include "fe/ovstateeventresults.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
// This unit's own file static (as in online/lobbyman, after worldpainterquery.h's here): a region type with every
// bit set (layer 0xFF, id 0xFFFFFF), a descriptive placeholder name (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

#include "vector.h"
#include "argb.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("_Unknown/func_001DBC98", func_001DBC98);
#ifdef SKIP_ASM
// The static initialiser/destroyer of the front end's all-in-one unit (PSP: __sti__all_in_one_fe_cpp builds the
// same globals in the same order). GCC builds it from the definitions below; its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py). Names are the PSP ones where the PSP initialiser has
// the same object at the same place; D_ names are PS2-only or unplaced. The two sizes are copy-initialised (with
// direct initialisation GCC reuses kLens0Colour's zero for their z instead of storing zero).
t3Vector gSmallSize = t3Vector(100.0f, 128.0f, 0.0f);
t3Vector gBigSize = t3Vector(130.0f, 166.0f, 0.0f);
tARGB gStaticColour(0.5f, 0.0f, 0.0f, 0.0f);
tARGB gDisableColour(1.0f, 0.6f, 0.6f, 0.6f);
tARGB kInvalidColour(1.0f, 0.90196085f, 0.117647067f, 0.117647067f);
tARGB kOriginalColour(1.0f, 0.862745166f, 0.34117648f, 0.0f);
tARGB kColourEnabled(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kColourDisabled(1.0f, 0.8f, 0.2f, 0.2f);
tARGB kColourPurchased(1.0f, 0.0f, 1.0f, 0.0f);
tARGB kColourNonSelectable(1.0f, 0.0f, 0.0f, 0.0f);
tARGB kColourHilight(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kColourNormal(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kColourHeader(1.0f, 0.5f, 1.0f, 1.0f);
// The front end's flow state (PSP name; every cFEFlowState call uses this one).
cFEFlowState gFlowState;
// festatenet's flag gNetChallengePending (set by the net main menu, cleared by the challenge screens) and the word after
// it, zeroed by a constructor (unnamed; the PSP initialiser has no such pair).
struct tUnknownNetChallengeFlags {
    tUnknownNetChallengeFlags() : Unknown00(0), Unknown04(0) {}
    int Unknown00;
    int Unknown04;
};
tUnknownNetChallengeFlags gNetChallengePending;
tARGB kFEUnknownColour(1.0f, 0.0f, 0.1f, 0.9f);
tARGB gPopupWhite(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gPopupBlack(1.0f, 0.0f, 0.0f, 0.0f);
tARGB gPopupBlue(1.0f, 0.4f, 0.72f, 0.79f);
tARGB gtStaticColor(0.4f, 0.0f, 0.0f, 0.0f);
tARGB gtNotStatic(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gtEnabled(1.0f, 1.0f, 0.5f, 0.25f);
tARGB gtSelectedKey(1.0f, 0.0f, 0.0f, 0.0f);
tARGB gtNonSelectedKey(0.3f, 0.0f, 0.0f, 0.0f);
tARGB gSelectedColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gUnselectedColour(0.6f, 1.0f, 1.0f, 1.0f);
tARGB cOVState_HEAT_STANDINGS::sSelectedColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB gUnusedWhiteColour(1.0f, 1.0f, 1.0f, 1.0f);
#endif
