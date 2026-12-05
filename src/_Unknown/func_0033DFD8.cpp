#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"

// The out-of-line copies of the nash query templates for the world's callbacks.

INCLUDE_ASM("_Unknown/func_0033DFD8", helpX__Q34nash5privyt11QueryHelper3Z20StaticObjectCallbackZ20StaticObjectCallbackZ9tBoundBoxRC20StaticObjectCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
template class nash::privy::QueryHelper<StaticObjectCallback, StaticObjectCallback, tBoundBox>;
#endif
