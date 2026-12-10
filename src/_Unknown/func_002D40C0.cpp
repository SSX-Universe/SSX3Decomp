#include "common.h"
#include "cfm_sav.h"
#include "animation/animsequencer.h"

#ifdef SKIP_ASM
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units); its header isn't known,
// so this unit defines its copy itself, after cfm_sav.h's colours as in retail (as in _Unknown/func_00283E60).
static tAnimID kAnimIDInvalid(-1, -1);
#endif

INCLUDE_ASM("_Unknown/func_002D40C0", func_002D40C0__Fii);
#ifdef SKIP_ASM
// The unit's static initialiser (DevvyDont seg_1D3510), which GCC builds from cfm_sav.h's colours and the static
// above. Its symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py).
#endif
