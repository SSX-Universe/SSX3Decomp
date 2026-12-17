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
void cOcclusionMan::addVisCurtain(tVisCurtainRecord* pVisCurtain)
{
    pVisCurtain->m_pNext = m_pPlanes;
    pVisCurtain->m_pPrev = 0;
    if (m_pPlanes) {
        m_pPlanes->m_pPrev = pVisCurtain;
    }
    m_pPlanes = pVisCurtain;
    m_iNumPlanes++;
}
#endif

INCLUDE_ASM("main/occlude", removeVisCurtain__13cOcclusionManP17tVisCurtainRecord);
#ifdef SKIP_ASM
void cOcclusionMan::removeVisCurtain(tVisCurtainRecord* pVisCurtain)
{
    if (pVisCurtain->m_pPrev) {
        pVisCurtain->m_pPrev->m_pNext = pVisCurtain->m_pNext;
    }
    if (pVisCurtain->m_pNext) {
        pVisCurtain->m_pNext->m_pPrev = pVisCurtain->m_pPrev;
    }
    if (pVisCurtain == m_pPlanes) {
        m_pPlanes = pVisCurtain->m_pNext;
    }
    m_iNumPlanes--;
}
#endif

INCLUDE_ASM("main/occlude", updateView__13cOcclusionManRC9tBoundBox);
#ifdef SKIP_ASM
// The view matrix's translation row, by value.
static inline t4Vector viewPosition()
{
    return static_cast<const t4Vector&>(cGraphicsMan::TheGraphicsMan->GetView().Rows.Offset);
}

// The squared 3D distance between two points (VU0 inline asm, like the EA::Math helpers in include/vector.h).
static inline float distanceSquared(const t4Vector& a, const t4Vector& b)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
        "lqc2 $vf4, %3\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf7, $vf5, $vf5\n"
        "vadday.x ACC, $vf7, $vf7y\n"
        "vmaddz.x $vf7, $vf6, $vf7z\n"
        "qmfc2.ni %1, $vf7\n"
        "mtc1 %1, %0"
        : "=f"(result), "=&r"(bits)
        : "m"(a), "m"(b));
    return result;
}

// Sets up the (at most two) nearest vis curtains in view of the camera box: those whose bounds overlap the box and
// are not clipped by the net matrix, with the camera in front of the curtain's plane.
void cOcclusionMan::updateView(const tBoundBox& camerabox)
{
    m_iNumActive = 0;
    m_uiVisMask = 0;
    if (m_iNumPlanes == 0) {
        return;
    }
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
    t4Matrix net = graphics->GetNetMatrix();
    t4Vector eye = viewPosition() * -1.0f;
    const float* m = reinterpret_cast<const float*>(&cGraphicsMan::TheGraphicsMan->GetView());
    eye = t4Vector(eye.Vector.X * m[0] + eye.Vector.Y * m[1] + eye.Vector.Z * m[2] + eye.Vector.W * m[3],
                   eye.Vector.X * m[4] + eye.Vector.Y * m[5] + eye.Vector.Z * m[6] + eye.Vector.W * m[7],
                   eye.Vector.X * m[8] + eye.Vector.Y * m[9] + eye.Vector.Z * m[10] + eye.Vector.W * m[11],
                   eye.Vector.X * m[12] + eye.Vector.Y * m[13] + eye.Vector.Z * m[14] + eye.Vector.W * m[15]);
    m_iNumInView = 0;
    eye.Vector.W = 1.0f;
    tVisCurtainRecord* rec = m_pPlanes;
    while (rec != 0) {
        tVisCurtainRecord* pVis = rec;
        rec = rec->m_pNext;
        const float* bounds = reinterpret_cast<const float*>(&pVis->m_fvMin);
        tBoundBox bb;
        bb.MinPoint.Vector.X = bounds[0];
        bb.MinPoint.Vector.Y = bounds[1];
        bb.MinPoint.Vector.Z = bounds[2];
        bb.MinPoint.Vector.W = 1.0f;
        bb.MaxPoint.Vector.X = bounds[3];
        bb.MaxPoint.Vector.Y = bounds[4];
        bb.MaxPoint.Vector.Z = bounds[5];
        bb.MaxPoint.Vector.W = 1.0f;
        int overlap = camerabox.MinPoint.Vector.X <= bb.MaxPoint.Vector.X && bb.MinPoint.Vector.X <= camerabox.MaxPoint.Vector.X
                   && camerabox.MinPoint.Vector.Y <= bb.MaxPoint.Vector.Y && bb.MinPoint.Vector.Y <= camerabox.MaxPoint.Vector.Y
                   && camerabox.MinPoint.Vector.Z <= bb.MaxPoint.Vector.Z && bb.MinPoint.Vector.Z <= camerabox.MaxPoint.Vector.Z;
        if (overlap) {
            bool visible = cGraphicsMan::TheGraphicsMan->ClipBoundBox(bb.MinPoint, bb.MaxPoint, net) ^ 1;
            if (visible) {
                if (!(0.0f < eye * pVis->m_fvPlaneCoeffs)) {
                    float dist = distanceSquared(eye, *reinterpret_cast<const t4Vector*>(pVis));
                    m_InView[m_iNumInView].pVis = pVis;
                    m_InView[m_iNumInView].fDist = dist;
                    m_iNumInView++;
                }
            }
        }
    }
    if (m_iNumInView == 0) {
        return;
    }
    qsort(m_InView, m_iNumInView, 8, _VisSortFunc);
    int n = m_iNumInView;
    if (n > 2) {
        n = 2;
    }
    m_iNumActive = n;
    for (int i = 0; i < m_iNumActive; i++) {
        m_uiVisMask |= 1 << i;
        updateVisPlane(eye, m_InView[i].pVis);
        loadOcclusionSlot(i, m_InView[i].pVis->m_fvPlaneCoeffs,
                          *reinterpret_cast<const t4Matrix*>(m_InView[i].pVis->m_fvVisFrustum));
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
    normal.Vector.W = -(eye * normal);
    plane.Vector.X = normal.Vector.X;
    plane.Vector.Y = normal.Vector.Y;
    plane.Vector.Z = normal.Vector.Z;
    plane.Vector.W = normal.Vector.W;
}

// The four planes through the eye and the curtain's edges (m_fvVisFrustum).
void cOcclusionMan::updateVisPlane(const t4Vector& campos, tVisCurtainRecord* pVis)
{
    func_unknownEdgePlane(pVis->m_fvVisFrustum[0], campos, pVis->m_fvCorners[1], pVis->m_fvCorners[0]);
    func_unknownEdgePlane(pVis->m_fvVisFrustum[1], campos, pVis->m_fvCorners[2], pVis->m_fvCorners[1]);
    func_unknownEdgePlane(pVis->m_fvVisFrustum[2], campos, pVis->m_fvCorners[3], pVis->m_fvCorners[2]);
    func_unknownEdgePlane(pVis->m_fvVisFrustum[3], campos, pVis->m_fvCorners[0], pVis->m_fvCorners[3]);
}
#endif

