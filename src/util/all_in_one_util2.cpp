// A second util translation unit with no functions of its own: the debug-print stub, a static initialiser for
// header statics, and its $I stub, right before visualfx/angerfx. No PSP __sti__ or July 17 name exists for it, so
// the name is descriptive (marked; all_in_one_util2): probably a util file whose code is compiled out in retail.
#include "common.h"
#include "confman/cfm_sav.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("util/all_in_one_util2", func_002D4080__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_002D4080(const char* format, ...)
{
    return format;
}
#endif

#ifdef SKIP_ASM
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units); its header isn't known,
// so this unit defines its copy itself, after cfm_sav.h's colours as in retail (as in scripter/all_in_one_scripter).
static tAnimID kAnimIDInvalid(-1, -1);
#endif

INCLUDE_ASM("util/all_in_one_util2", func_002D40C0__Fii);
#ifdef SKIP_ASM
// The unit's static initialiser (DevvyDont seg_1D3510), which GCC builds from cfm_sav.h's colours and the static
// above. Its symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py).
#endif

// The $I stub of func_002D40C0's unit: it runs the construction half of that unit's static initialiser.
// Unnamed (src/util/all_in_one_util2): the unit's initialiser; the second argument is compared with 0xFFFF.
void func_002D40C0(int unknown1, int unknown2);

INCLUDE_ASM("util/all_in_one_util2", func_002D48D0__Fv);
#ifdef SKIP_ASM
void func_002D48D0()
{
    func_002D40C0(1, 0xFFFF);
}
#endif
