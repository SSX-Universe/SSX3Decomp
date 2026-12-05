#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("_Unknown/func_0033DBE8", help__Q34nash5privyt11QueryHelper3Z15TerrainCallbackZ15TerrainCallbackZ25VerticalLineProximityTestRC15TerrainCallbackT1RC25VerticalLineProximityTestPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<TerrainCallback, TerrainCallback, VerticalLineProximityTest>;
#endif
