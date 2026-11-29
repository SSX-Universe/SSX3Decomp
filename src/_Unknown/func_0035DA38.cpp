#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035DA38", readFromReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::readFromReplayFrame(cBxReplayFrame* data)
{
    cRigidBodyState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cRigidBodyState));
}
#endif
