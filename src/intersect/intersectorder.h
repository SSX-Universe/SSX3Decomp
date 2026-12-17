#ifndef INTERSECT_INTERSECTORDER_H
#define INTERSECT_INTERSECTORDER_H

#include "common.h"
#include "intersect/intersectinfo.h"
#include "object/instancenode.h"
#include "world/worldcache.h"

// True when hit a should be preferred over hit b at an equal distance: instance hits beat patch hits, then the
// lower resource ID wins (PSP name; inlined on the PS2).
inline bool orderIntersectInfo(const tIntersectInfo& left, const tIntersectInfo& right)
{
    if (left.Inst != 0) {
        if (right.Inst == 0) {
            return true;
        }
        return left.Inst->m_RID.m_uiRID < right.Inst->m_RID.m_uiRID;
    }
    if (right.Inst != 0) {
        return false;
    }
    return left.Patch->m_RID.m_uiRID < right.Patch->m_RID.m_uiRID;
}

#endif /* INTERSECT_INTERSECTORDER_H */
