#include "common.h"
#include "cfm_sav.h"
#include "vector.h"

#ifdef SKIP_ASM
// The eight corners of the unit cube, x-major (PSP name), the default sphere tree axes (intersect/tree). Defined
// after cfm_sav.h colours, as in retail (DevvyDont: intersect/worldsphtree).
extern const t4Vector gSphTreeAlignAxis[8];
const t4Vector gSphTreeAlignAxis[8] = {
    t4Vector(-1.0f, -1.0f, -1.0f, 0.0f), t4Vector(-1.0f, -1.0f, 1.0f, 0.0f), t4Vector(-1.0f, 1.0f, -1.0f, 0.0f),
    t4Vector(-1.0f, 1.0f, 1.0f, 0.0f),   t4Vector(1.0f, -1.0f, -1.0f, 0.0f), t4Vector(1.0f, -1.0f, 1.0f, 0.0f),
    t4Vector(1.0f, 1.0f, -1.0f, 0.0f),   t4Vector(1.0f, 1.0f, 1.0f, 0.0f),
};
#endif

INCLUDE_ASM("_Unknown/func_003400D8", func_003400D8__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours and the table above. Its symbol gets this name
// through config/static_inits.txt (scripts/rename_static_init.py); its stub func_00341368 is another _Unknown file.
#endif
