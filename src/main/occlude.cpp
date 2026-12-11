#include "common.h"
#include "main/occlude.h"
#include "render/graphicsman.h"

extern "C" void qsort(void* base, unsigned int count, unsigned int size, int (*cmp)(const void*, const void*));
void loadOcclusionSlot(int index, const t4Vector& plane, const t4Matrix& matrix);

INCLUDE_ASM("main/occlude", __13cOcclusionMan);
#ifdef SKIP_ASM
cOcclusionMan::cOcclusionMan()
{
    m_iNumPlanes = 0;
    m_iNumInView = 0;
    m_iNumActive = 0;
    m_pPlanes = 0;
}
#endif

INCLUDE_ASM("main/occlude", _$_13cOcclusionMan);
#ifdef SKIP_ASM
cOcclusionMan::~cOcclusionMan()
{
}
#endif

INCLUDE_ASM("main/occlude", addVisCurtain__13cOcclusionManP17tVisCurtainRecord);
#ifdef SKIP_ASM
void cOcclusionMan::addVisCurtain(tVisCurtainRecord* pRecord)
{
    pRecord->m_pNext = m_pPlanes;
    pRecord->m_pPrev = 0;
    if (m_pPlanes) {
        m_pPlanes->m_pPrev = pRecord;
    }
    m_pPlanes = pRecord;
    m_iNumPlanes++;
}
#endif

INCLUDE_ASM("main/occlude", removeVisCurtain__13cOcclusionManP17tVisCurtainRecord);
#ifdef SKIP_ASM
void cOcclusionMan::removeVisCurtain(tVisCurtainRecord* pRecord)
{
    if (pRecord->m_pPrev) {
        pRecord->m_pPrev->m_pNext = pRecord->m_pNext;
    }
    if (pRecord->m_pNext) {
        pRecord->m_pNext->m_pPrev = pRecord->m_pPrev;
    }
    if (pRecord == m_pPlanes) {
        m_pPlanes = pRecord->m_pNext;
    }
    m_iNumPlanes--;
}
#endif

INCLUDE_ASM("main/occlude", updateView__13cOcclusionManRC9tBoundBox);
#ifdef SKIP_ASM
// Sets up the (at most two) nearest vis curtains in view of the camera box: those whose bounds overlap the box and
// are not clipped by the net matrix, with the camera in front of the curtain's plane.
void cOcclusionMan::updateView(const tBoundBox& box)
{
    m_iNumActive = 0;
    m_uiVisMask = 0;
    if (m_iNumPlanes) {
        t4Matrix net = cGraphicsMan::TheGraphicsMan->GetNetMatrix();
        t4Vector eye = *reinterpret_cast<const t4Vector*>(&cGraphicsMan::TheGraphicsMan->GetView().Unknown00[3][0]) * -1.0f;
        const float* m = reinterpret_cast<const float*>(&cGraphicsMan::TheGraphicsMan->GetView());
        {
        t4Vector tmp;
        tmp.x = eye.x * m[0] + eye.y * m[1] + eye.z * m[2] + eye.w * m[3];
        tmp.y = eye.x * m[4] + eye.y * m[5] + eye.z * m[6] + eye.w * m[7];
        tmp.z = eye.x * m[8] + eye.y * m[9] + eye.z * m[10] + eye.w * m[11];
        tmp.w = eye.x * m[12] + eye.y * m[13] + eye.z * m[14] + eye.w * m[15];
            eye = tmp;
        }
        m_iNumInView = 0;
        tVisCurtainRecord* rec = m_pPlanes;
        eye.w = 1.0f;
        while (rec) {
            tVisCurtainRecord* pVis = rec;
            const float* bounds = reinterpret_cast<const float*>(reinterpret_cast<const char*>(pVis) + 0xA0);
            t4Vector lo(bounds[0], bounds[1], bounds[2], 1.0f);
            t4Vector hi(bounds[3], bounds[4], bounds[5], 1.0f);
            rec = rec->m_pNext;
            bool hit = box.MinPoint.x <= hi.x && lo.x <= box.MaxPoint.x && box.MinPoint.y <= hi.y
                && lo.y <= box.MaxPoint.y && box.MinPoint.z <= hi.z && lo.z <= box.MaxPoint.z;
            if (hit && cGraphicsMan::TheGraphicsMan->ClipBoundBox(lo, hi, net) ^ 1) {
                if (!(0.0f < eye * pVis->Unknown50[0])) {
                    t4Vector delta = eye - *reinterpret_cast<const t4Vector*>(pVis);
                    float dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                    m_InView[m_iNumInView].pVis = pVis;
                    m_InView[m_iNumInView].fDist = dist;
                    m_iNumInView++;
                }
            }
        }
        if (m_iNumInView) {
            qsort(m_InView, m_iNumInView, 8, _VisSortFunc);
            m_iNumActive = m_iNumInView < 3 ? m_iNumInView : 2;
            for (int i = 0; i < m_iNumActive; i++) {
                m_uiVisMask |= 1 << i;
                updateVisPlane(eye, m_InView[i].pVis);
                loadOcclusionSlot(i, m_InView[i].pVis->Unknown50[0],
                              *reinterpret_cast<const t4Matrix*>(&m_InView[i].pVis->Unknown50[1]));
            }
        }
    }
}
#endif

INCLUDE_ASM("main/occlude", _VisSortFunc__13cOcclusionManPCvT1);
#ifdef SKIP_ASM
int cOcclusionMan::_VisSortFunc(const void* a, const void* b)
{
    const tVisInView* inViewA = static_cast<const tVisInView*>(a);
    const tVisInView* inViewB = static_cast<const tVisInView*>(b);
    if (inViewA->fDist < inViewB->fDist) {
        return -1;
    }
    if (inViewB->fDist < inViewA->fDist) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/occlude", updateVisPlane__13cOcclusionManRC8t4VectorP17tVisCurtainRecord);
#ifdef SKIP_ASM
// The plane through the eye and one edge of a curtain: its unit normal, and in w its offset.
static inline void func_unknownEdgePlane(t4Vector& plane, const t4Vector& eye, const t4Vector& from,
                                         const t4Vector& to)
{
    t4Vector a;
    t4Vector b;
    t4Vector normal;
    a = from - eye;
    b = to - eye;
    normal = !(a % b);
    normal.w = -(eye * normal);
    plane.x = normal.x;
    plane.y = normal.y;
    plane.z = normal.z;
    plane.w = normal.w;
}

// The four planes through the eye and the curtain's edges (Unknown50[1] to [4]).
void cOcclusionMan::updateVisPlane(const t4Vector& eye, tVisCurtainRecord* pVis)
{
    func_unknownEdgePlane(pVis->Unknown50[1], eye, pVis->Unknown10[1], pVis->Unknown10[0]);
    func_unknownEdgePlane(pVis->Unknown50[2], eye, pVis->Unknown10[2], pVis->Unknown10[1]);
    func_unknownEdgePlane(pVis->Unknown50[3], eye, pVis->Unknown10[3], pVis->Unknown10[2]);
    func_unknownEdgePlane(pVis->Unknown50[4], eye, pVis->Unknown10[0], pVis->Unknown10[3]);
}
#endif

