#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/bxnash.h"
#include "object/flexrailnode.h"
#include "object/railmodifier.h"
#include "object/spline3d.h"

INCLUDE_ASM("_Unknown/func_003411B8", descend__H1Z14SplineCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const SplineCallback& callback) const;
#endif
