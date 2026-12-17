#ifndef MAIN_OCCLUDE_H
#define MAIN_OCCLUDE_H

#include "common.h"
#include "vu0micro.h"

// A vis curtain in the occlusion manager's list. The PSP record holds geometry in front of these.
struct tVisCurtainRecord {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ t4Vector Unknown10[4]; // the curtain's corners
    /* 0x50 */ t4Vector Unknown50[5]; // the planes the VU0 sphere test (micro subroutine 0x828) reads
    /* 0xA0 */ char UnknownA0[0x1C];
    /* 0xBC */ tVisCurtainRecord* m_pNext;
    /* 0xC0 */ tVisCurtainRecord* m_pPrev;
};

// A curtain in view and its distance (PSP name and layout). Size 0x8.
struct tVisInView {
    /* 0x0 */ tVisCurtainRecord* pVis;
    /* 0x4 */ float fDist;
};

// Occlusion by vis curtains. Only the members used by decompiled code are declared.
class cOcclusionMan {
public:
    cOcclusionMan();
    ~cOcclusionMan();

    void addVisCurtain(tVisCurtainRecord* pVisCurtain);
    void removeVisCurtain(tVisCurtainRecord* pVisCurtain);

    // PSP names; inline on the PS2.
    unsigned int getVisMask() { return m_uiVisMask; }
    void updateView(const tBoundBox& camerabox); // PSP name: sets up the curtains in view of the camera box
    static int _VisSortFunc(const void* a, const void* b); // PSP name: qsort order of m_InView, nearest first
    void updateVisPlane(const t4Vector& campos, tVisCurtainRecord* pVis); // PSP name: the planes from the eye
    // Whether the vis curtain hides the sphere (VU0 micro subroutine 0x828).
    bool isSphereOccluded(const t4Vector& sphere, tVisCurtainRecord* pVis)
    {
        return vu0Micro828(pVis->Unknown50, sphere) == 1;
    }
    // Whether any active curtain in visMask hides the sphere.
    bool isSphereOccluded(const t4Vector& sphere, unsigned int vismask)
    {
        for (int i = 0; i < m_iNumActive; i++) {
            if ((vismask & (1 << i)) && isSphereOccluded(sphere, m_InView[i].pVis)) {
                return true;
            }
        }
        return false;
    }

    /* 0x000 */ tVisCurtainRecord* m_pPlanes;
    /* 0x004 */ int m_iNumPlanes;
    /* 0x008 */ tVisInView m_InView[32];
    /* 0x108 */ int m_iNumInView;
    /* 0x10C */ int m_iNumActive;
    /* 0x110 */ unsigned int m_uiVisMask; // size 0x114 (cGame::load allocates it)
};

#endif /* MAIN_OCCLUDE_H */
