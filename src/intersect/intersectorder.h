#ifndef INTERSECT_INTERSECTORDER_H
#define INTERSECT_INTERSECTORDER_H

#include "common.h"
#include "intersect/intersectinfo.h"
#include "object/instancenode.h"
#include "world/worldcache.h"

// True when hit a should be preferred over hit b at an equal distance: instance hits beat patch hits, then the
// lower resource ID wins (PSP name; inlined on the PS2).
inline bool orderIntersectInfo(const tIntersectInfo& a, const tIntersectInfo& b)
{
    if (a.Inst != 0) {
        if (b.Inst == 0) {
            return true;
        }
        return a.Inst->m_RID.m_uiRID < b.Inst->m_RID.m_uiRID;
    }
    if (b.Inst != 0) {
        return false;
    }
    return a.Patch->m_RID.m_uiRID < b.Patch->m_RID.m_uiRID;
}

#endif /* INTERSECT_INTERSECTORDER_H */
