#ifndef OBJECT_FLEXRAILNODE_H
#define OBJECT_FLEXRAILNODE_H

#include "common.h"
#include "object/instancenode.h"

// A bendable rail. Only what decompiled code uses is declared; updateNodes and updateMats are its own
// first two virtuals (vtable 0x0048FD90, slots 47 and 48).
class cFlexRailNode : public cInstanceNode {
public:
    cFlexRailNode(const int id, cBxReplayFrame* data);
    virtual ~cFlexRailNode();
    virtual void update();
    virtual void updateNodes();
    virtual void updateMats();
    void updateSpaceHash();
};

#endif /* OBJECT_FLEXRAILNODE_H */
