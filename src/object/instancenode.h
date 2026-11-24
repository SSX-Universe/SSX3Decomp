#ifndef OBJECT_INSTANCENODE_H
#define OBJECT_INSTANCENODE_H

#include "common.h"

class cInstanceNode;

// A placed world instance. The PS2 record is laid out differently from the PSP one (m_pActiveNode is at
// 0x98 there). Only the members used by decompiled code are declared.
struct tInstanceRecord {
    /* 0x0 */ char Unknown0[0xC];
    /* 0xC */ cInstanceNode* m_pActiveNode;
};

// Only the members used by decompiled code are declared.
class cInstanceNode {
public:
    void setActiveNode(tInstanceRecord* instance);
};

#endif /* OBJECT_INSTANCENODE_H */
