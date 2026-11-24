#ifndef MAIN_OCCLUDE_H
#define MAIN_OCCLUDE_H

#include "common.h"

struct tVisCurtainRecord;

// Occlusion by vis curtains. Only the members used by decompiled code are declared.
class cOcclusionMan {
public:
    cOcclusionMan();

    /* 0x000 */ tVisCurtainRecord* m_pPlanes;
    /* 0x004 */ int m_iNumPlanes;
    /* 0x008 */ char Unknown008[0x100]; // m_InView[32]
    /* 0x108 */ int m_iNumInView;
    /* 0x10C */ int m_iNumActive;
};

#endif /* MAIN_OCCLUDE_H */
