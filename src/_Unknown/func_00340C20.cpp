#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"

INCLUDE_ASM("_Unknown/func_00340C20", descend__H1Z34OverlapPatchesAndInstancesCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapPatchesAndInstancesCallback& callback) const;
#endif
