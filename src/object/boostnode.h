#ifndef OBJECT_BOOSTNODE_H
#define OBJECT_BOOSTNODE_H

#include "common.h"
#include "object/instancenode.h"

struct tMakeBoostData;

// A boost pad (PSP name). Only the constructor decompiled code uses is declared.
class cBoostNode : public cInstanceNode {
public:
    cBoostNode(const int id, const tObjNodeType type, tInstanceRecord* instance, tMakeBoostData* data);

    char Unknown1C[0x34];
};

#endif /* OBJECT_BOOSTNODE_H */
