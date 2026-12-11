#include "common.h"
#include "cfm_def.h"
#include "cfm_sav.h"
#include "vector.h"
#include "argb.h"
#include "object/objnode.h"

#ifdef SKIP_ASM
// The object globals this initialiser sets up after cfm_sav.h colours (DevvyDont: the end of all_in_one_object).
// The Catmull-Rom spline basis (cFlexRailNode), stored a column at a time.
t4Matrix CatmullRom(-0.5f, 1.5f, -1.5f, 0.5f, 1.0f, -2.5f, 2.0f, -0.5f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
// Two colours nothing else in retail reads (no source names): one from an RGB with alpha 1, one a copy of this
// unit copy of the sky colour.
tARGB cfm_def::Render_Sky_kSkyColor = tARGB(tRGB(0.23f, 0.28f, 0.5f));
static tARGB kSkyColor = cfm_sav::Render_Sky_kSkyColor;
cBucketMan TheBucketMan;
#endif

INCLUDE_ASM("_Unknown/func_0035FE10", func_0035FE10__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours and the globals above. Its symbol gets this name
// through config/static_inits.txt (scripts/rename_static_init.py); its stub func_00361E10 is another _Unknown file.
#endif
