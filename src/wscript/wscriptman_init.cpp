#include "common.h"
INCLUDE_ASM("wscript/wscriptman_init", func_0030C898__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_0030C898(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("wscript/wscriptman_init", func_0030C8D8__Fii);
#ifdef SKIP_ASM
// The static initialiser of the unit around wscriptman (DevvyDont body): cfm_sav.h's colours, kAnimIDInvalid,
// worldpainterquery.h's statics and two colours of its own. Its symbol gets this name through
// config/static_inits.txt.
#include "confman/cfm_sav.h"
#include "animation/animsequencer.h"
static tAnimID kAnimIDInvalid(-1, -1);
#include "worldpainter/worldpainterquery.h"

// Two colours of the unit's own (unnamed).
tARGB kWScriptDebugColour0(1.0f, 0.2f, 0.2f, 0.7f);
tARGB kWScriptDebugColour1(0.5f, 0.9f, 0.9f, 0.9f);
#endif

INCLUDE_ASM("wscript/wscriptman_init", func_0030D238__FPiii);
#ifdef SKIP_ASM
// Stores its two arguments in the first two words of the object.
void func_0030D238(int* self, int a, int b)
{
    self[0] = a;
    self[1] = b;
}
#endif

INCLUDE_ASM("wscript/wscriptman_init", func_0030D248__Fi);
#ifdef SKIP_ASM
// Returns its argument.
int func_0030D248(int a)
{
    return a;
}
#endif

INCLUDE_ASM("wscript/wscriptman_init", func_0030D250__Fi);
#ifdef SKIP_ASM
// Returns its argument.
int func_0030D250(int a)
{
    return a;
}
#endif
