#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035DA00", writeToReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::writeToReplayFrame(cBxReplayFrame* data)
{
    const cRigidBodyState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRigidBodyState));
}
#endif
