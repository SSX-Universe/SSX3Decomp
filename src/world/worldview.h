#ifndef WORLD_WORLDVIEW_H
#define WORLD_WORLDVIEW_H

#include "common.h"

struct tStreamDataHeader {
    /* 0x0 */ char m_cCookie[4];
    /* 0x4 */ unsigned int m_uiCheckSum;
    /* 0x8 */ unsigned int m_uiNumSections;
};

enum eSectionState {
    kSectionState_Unloaded = 0,
};

// Size 0x8.
struct tSectionState {
    /* 0x0 */ eSectionState state;
    /* 0x4 */ float priority;
};

// Same layout as the PSP build so far. Only the members used by decompiled code are declared.
class cWorldView {
public:
    void purge();
    bool isSectionUnLoaded(unsigned int section);
    unsigned int getNumSections();

    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ tStreamDataHeader* mp_Hdr;
    /* 0x08 */ char Unknown08[0xC];
    /* 0x14 */ tSectionState mp_SectionState[64];
};

#endif /* WORLD_WORLDVIEW_H */
