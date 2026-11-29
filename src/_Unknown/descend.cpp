#include "common.h"
#include "intersect/nash.h"

// Only the call operator is declared; the class's members aren't known yet.
class OverlapInstancesCallback {
public:
    void operator()(const nash::Cell& cell) const;
};

INCLUDE_ASM("_Unknown/descend", descend__H1Z24OverlapInstancesCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
template void nash::Cell::descend(const OverlapInstancesCallback& callback) const;
#endif
