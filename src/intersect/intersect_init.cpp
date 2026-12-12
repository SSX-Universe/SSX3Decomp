#include "common.h"
INCLUDE_ASM("intersect/intersect_init", func_003388E0__FPCce);
#ifdef SKIP_ASM
// A printf-style function compiled down to returning its format, like func_002FA600 (no callers; unnamed, see
// docs/unnamed_symbols.md).
const char* func_003388E0(const char* format, ...)
{
    return format;
}
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z24OverlapInstancesCallbackZ24OverlapInstancesCallbackZ9tBoundBoxRC24OverlapInstancesCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<OverlapInstancesCallback, OverlapInstancesCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z20OverlapTypedCallbackZ20OverlapTypedCallbackZ9tBoundBoxRC20OverlapTypedCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<OverlapTypedCallback, OverlapTypedCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z34OverlapPatchesAndInstancesCallbackZ34OverlapPatchesAndInstancesCallbackZ9tBoundBoxRC34OverlapPatchesAndInstancesCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<OverlapPatchesAndInstancesCallback, OverlapPatchesAndInstancesCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z25OverlapEverythingCallbackZ25OverlapEverythingCallbackZ9tBoundBoxRC25OverlapEverythingCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<OverlapEverythingCallback, OverlapEverythingCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z15TerrainCallbackZ15TerrainCallbackZ9tBoundBoxRC15TerrainCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<TerrainCallback, TerrainCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", help__Q34nash5privyt11QueryHelper3Z15TerrainCallbackZ15TerrainCallbackZ25VerticalLineProximityTestRC15TerrainCallbackT1RC25VerticalLineProximityTestPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<TerrainCallback, TerrainCallback, VerticalLineProximityTest>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z20StaticObjectCallbackZ20StaticObjectCallbackZ9tBoundBoxRC20StaticObjectCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<StaticObjectCallback, StaticObjectCallback, tBoundBox>;
#endif

#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copy of the nash box query template for the spline callback.

INCLUDE_ASM("intersect/intersect_init", helpX__Q34nash5privyt11QueryHelper3Z14SplineCallbackZ14SplineCallbackZ9tBoundBoxRC14SplineCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<SplineCallback, SplineCallback, tBoundBox>;
#endif

#include "confman/cfm_sav.h"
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

INCLUDE_ASM("intersect/intersect_init", func_003400D8__Fii);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the colours and the table above. Its symbol gets this name
// through config/static_inits.txt (scripts/rename_static_init.py); its stub func_00341368 is another _Unknown file.
#endif
