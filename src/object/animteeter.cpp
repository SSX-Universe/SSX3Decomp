#include "common.h"
#include "object/animteeter.h"

INCLUDE_ASM("object/animteeter", _$_15cAnimTeeterNode);
#ifdef SKIP_ASM
cAnimTeeterNode::~cAnimTeeterNode()
{
}
#endif

INCLUDE_ASM("object/animteeter", getNodeState__15cAnimTeeterNode);
#ifdef SKIP_ASM
void* cAnimTeeterNode::getNodeState()
{
    return static_cast<cAnimTeeterNodeState*>(this);
}
#endif

INCLUDE_ASM("object/animteeter", getAnimDir__C15cAnimTeeterNode);
#ifdef SKIP_ASM
// Which way the animation is running: 1 or -1.
int cAnimTeeterNode::getAnimDir() const
{
    int dir = -1;
    if (AnimSpeed >= 0.0f) {
        dir = 1;
    }
    return dir;
}
#endif

