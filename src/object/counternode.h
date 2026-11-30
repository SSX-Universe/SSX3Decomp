#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"
#include "object/instancenode.h"

struct tMakeCounterData;

// An instance that counts its collisions (PSP name). Only the constructor decompiled code uses is declared.
class cCounterNode : public cInstanceNode {
public:
    cCounterNode(const int id, tInstanceRecord* instance, tMakeCounterData* data);

    char Unknown1C[0x8];
};

#endif /* OBJECT_COUNTERNODE_H */
