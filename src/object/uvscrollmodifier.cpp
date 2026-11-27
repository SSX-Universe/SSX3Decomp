#include "common.h"
#include "object/modifierblock.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierRC16tAddUVScrollData);

INCLUDE_ASM("object/uvscrollmodifier", __17cUVScrollModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// The whole object is saved in the replay.
cUVScrollModifier::cUVScrollModifier(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(*this));
}
#endif

INCLUDE_ASM("object/uvscrollmodifier", update__17cUVScrollModifier);

INCLUDE_ASM("object/uvscrollmodifier", signal__17cUVScrollModifierif);

