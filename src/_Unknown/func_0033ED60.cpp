#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copy of the nash box query template for the spline callback.

INCLUDE_ASM("_Unknown/func_0033ED60", helpX__Q34nash5privyt11QueryHelper3Z14SplineCallbackZ14SplineCallbackZ9tBoundBoxRC14SplineCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<SplineCallback, SplineCallback, tBoundBox>;
#endif
