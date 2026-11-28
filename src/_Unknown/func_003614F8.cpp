#include "common.h"
#include "object/debouncenode.h"

INCLUDE_ASM("_Unknown/func_003614F8", onCollide__13cDebounceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
// Empty on the PS2 (slot name from the PSP vtable).
void cDebounceNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
}
#endif
