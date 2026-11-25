#ifndef OBJECT_INSTANCENODE_H
#define OBJECT_INSTANCENODE_H

#include "common.h"
#include "vector.h"
#include "wscript/wscriptman.h"

class cInstanceNode;

// A placed world instance. The PS2 record is laid out differently from the PSP one (m_pActiveNode is at
// 0x98 there). Only the members used by decompiled code are declared.
struct tInstanceRecord {
    /* 0x0 */ char Unknown0[0x8];
    /* 0x8 */ int m_iFlags;
    /* 0xC */ cInstanceNode* m_pActiveNode;
    /* 0x10 */ char Unknown10[0x68];
    /* 0x78 */ tResourceID m_RID;
    /* 0x7C */ char Unknown7C[0x24]; // size of the record is 0xA0
};

// One entry of the instance manager's array. Only the size is unknown.
struct tInstanceManRecord {
    char Unknown0[4];
};

// Owns the array of placed world instances. Size 0x10.
class cInstanceMan {
public:
    ~cInstanceMan();
    void copyInstance(tInstanceRecord* dst, tInstanceRecord* src);

    /* 0x0 */ unsigned int InstanceSectionId;
    /* 0x4 */ int NumInstances;
    /* 0x8 */ char* FreeInstances; // tInstanceList* in the PSP build
    /* 0xC */ tInstanceManRecord* Instances;
};

// Only the members used by decompiled code are declared.
class cInstanceNode {
public:
    void setActiveNode(tInstanceRecord* instance);
    void getBoundBoxInfo(tBoundBox& box, float& radius) const;

    /* 0x00 */ char Unknown00[0x1C];
};

#endif /* OBJECT_INSTANCENODE_H */
