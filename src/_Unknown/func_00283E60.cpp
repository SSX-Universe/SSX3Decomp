#include "common.h"
#include "animation/animsequencer.h"

#ifdef SKIP_ASM
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units); its header isn't known,
// so this unit defines its copy itself, ahead of cfm_sav.h's colours as in retail.
static tAnimID kAnimIDInvalid(-1, -1);
#endif

#include "cfm_sav.h"
#include "worldpainter/worldpainterquery.h"
#include "scripter/ssxscriptengine.h"
#include "bx/hashname.h"

#ifdef SKIP_ASM
// PSP name; declared in scripter/ssxscriptengine.h.
const unsigned int kNoScriptHashID = GetHashValue32("NoScript");
#endif

INCLUDE_ASM("_Unknown/func_00283E60", func_00283E60);
#ifdef SKIP_ASM
// The static initialiser at the end of the scripter code (DevvyDont: __sti__all_in_one_scripter_cpp), which GCC
// builds from the statics above and the colours and world painter statics of the headers. Its symbol gets this
// name through config/static_inits.txt (scripts/rename_static_init.py); its stub func_00284B80 is another
// _Unknown file.
#endif
