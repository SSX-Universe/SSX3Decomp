#include "common.h"
#include "object/spring.h"
#include "bx/replayframe.h"

INCLUDE_ASM("_Unknown/func_00353E80", __7cSpringP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads the saved state and then the nodes back from a replay frame.
cSpring::cSpring(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cSpringState*>(this)), sizeof(cSpringState));
    setupNodes();
    data->read(reinterpret_cast<char*>(Nodes), Width * sizeof(tSpringNode));
}
#endif
