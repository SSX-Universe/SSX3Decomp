#ifndef OBJECT_CONVEYORNODE_H
#define OBJECT_CONVEYORNODE_H

#include "common.h"
#include "object/instancenode.h"

struct tMakeConveyorData;

// A conveyor belt instance (PSP name). Only the constructor decompiled code uses is declared.
class cConveyorNode : public cInstanceNode {
public:
    cConveyorNode(const int id, tInstanceRecord* instance, tMakeConveyorData* data);

    char Unknown1C[0x2C];
};

#endif /* OBJECT_CONVEYORNODE_H */
