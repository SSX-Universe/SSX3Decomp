#include "common.h"

INCLUDE_ASM("_Unknown/func_0030C8D8", func_0030C8D8__Fii);
#ifdef SKIP_ASM
// The static initialiser of the unit around wscriptman (DevvyDont body): cfm_sav.h's colours, kAnimIDInvalid,
// worldpainterquery.h's statics and two colours of its own. Its symbol gets this name through
// config/static_inits.txt.
#include "cfm_sav.h"
#include "animation/animsequencer.h"
static tAnimID kAnimIDInvalid(-1, -1);
#include "worldpainter/worldpainterquery.h"

// Two colours of the unit's own (unnamed).
tARGB kWScriptDebugColour0(1.0f, 0.2f, 0.2f, 0.7f);
tARGB kWScriptDebugColour1(0.5f, 0.9f, 0.9f, 0.9f);
#endif
