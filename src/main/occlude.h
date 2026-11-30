#ifndef MAIN_OCCLUDE_H
#define MAIN_OCCLUDE_H

#include "common.h"

// A vis curtain in the occlusion manager's list. The PSP record holds geometry in front of these.
struct tVisCurtainRecord {
    /* 0x00 */ char Unknown00[0xBC];
    /* 0xBC */ tVisCurtainRecord* m_pNext;
    /* 0xC0 */ tVisCurtainRecord* m_pPrev;
};

// Occlusion by vis curtains. Only the members used by decompiled code are declared.
class cOcclusionMan {
public:
    cOcclusionMan();
    ~cOcclusionMan();

    void addVisCurtain(tVisCurtainRecord* pRecord);
    void removeVisCurtain(tVisCurtainRecord* pRecord);

    /* 0x000 */ tVisCurtainRecord* m_pPlanes;
    /* 0x004 */ int m_iNumPlanes;
    /* 0x008 */ char Unknown008[0x100]; // m_InView[32]
    /* 0x108 */ int m_iNumInView;
    /* 0x10C */ int m_iNumActive;
    /* 0x110 */ char Unknown110[0x4]; // size 0x114 (cGame::load allocates it)
};

#endif /* MAIN_OCCLUDE_H */
