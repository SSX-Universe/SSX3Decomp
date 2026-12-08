// Out-of-line copies of the inlines in instancenode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cInstanceNode.
#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("inline/instancenode_360A28", _$_9cDeadNode);
#ifdef SKIP_ASM
cDeadNode::~cDeadNode()
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", expire__9cDeadNodeb);
#ifdef SKIP_ASM
void cDeadNode::expire(const bool runScript) {}
#endif

INCLUDE_ASM("inline/instancenode_360A28", loseFocus__9cDeadNode);
#ifdef SKIP_ASM
void cDeadNode::loseFocus() {}
#endif

INCLUDE_ASM("inline/instancenode_360A28", signal__9cDeadNodeif);
#ifdef SKIP_ASM
void cDeadNode::signal(int signal, float value) {}
#endif

INCLUDE_ASM("inline/instancenode_360A28", signal__13cDeadFadeNodeif);
#ifdef SKIP_ASM
void cDeadFadeNode::signal(int signal, float value)
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", _$_9cHideNode);
#ifdef SKIP_ASM
cHideNode::~cHideNode()
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", expire__9cHideNodeb);
#ifdef SKIP_ASM
void cHideNode::expire(const bool runScript)
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", loseFocus__9cHideNode);
#ifdef SKIP_ASM
void cHideNode::loseFocus()
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", signal__9cHideNodeif);
#ifdef SKIP_ASM
void cHideNode::signal(int signal, float value)
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", onCollide__9cHideNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
void cHideNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", _$_12cRestoreNode);
#ifdef SKIP_ASM
cRestoreNode::~cRestoreNode()
{
}
#endif

INCLUDE_ASM("inline/instancenode_360A28", expire__12cRestoreNodeb);
#ifdef SKIP_ASM
void cRestoreNode::expire(const bool runScript) {}
#endif

INCLUDE_ASM("inline/instancenode_360A28", signal__12cRestoreNodeif);
#ifdef SKIP_ASM
void cRestoreNode::signal(int signal, float value) {}
#endif
