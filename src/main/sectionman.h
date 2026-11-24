#ifndef MAIN_SECTIONMAN_H
#define MAIN_SECTIONMAN_H

#include "common.h"

class cGame;

// A queued section (streaming area) event. Size 0x8 on PS2; the PSP build adds a bActive flag in front
// (size 0xC).
struct tSectionManEvent {
    /* 0x0 */ int SectionID;  // eBESectionID
    /* 0x4 */ tSectionManEvent* pNext;
};

// Streams world sections in and out. Only the members used by decompiled code are declared.
class cSectionMan {
public:
    cSectionMan(cGame* game);
    void init();
    tSectionManEvent* getNextActiveEvent(tSectionManEvent* event);
    bool isPreLoadModeDone();
    ~cSectionMan(); // Add destructor declaration

    // The event pool comes first, as in the PSP build: 51 events on PS2 (0x198 bytes), 61 on PSP.
    /* 0x000 */ tSectionManEvent m_EventPool[51];
    /* 0x198 */ tSectionManEvent* m_pFreeEventList;
    /* 0x19C */ tSectionManEvent* m_pActiveEventList;
    /* 0x1A0 */ char Unknown1A0[0x10];
    /* 0x1B0 */ cGame* mpGame; // PSP 0x2F0
};
#endif /* MAIN_SECTIONMAN_H */
