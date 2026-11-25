#include "object/rollermodifier.h"

INCLUDE_ASM("object/rollermodifier", _$_15cRollerModifier);
#ifdef SKIP_ASM
cRollerModifier::~cRollerModifier()
{
}
#endif

INCLUDE_ASM("object/rollermodifier", shouldRebound__15cRollerModifier);
#ifdef SKIP_ASM
bool cRollerModifier::shouldRebound()
{
    return false;
}
#endif

INCLUDE_ASM("object/rollermodifier", isComplete__15cRollerModifier);
#ifdef SKIP_ASM
bool cRollerModifier::isComplete()
{
    return Life >= 17.0f;
}
#endif

INCLUDE_ASM("object/rollermodifier", collide__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cRollerModifier::collide(const tCollideInfo* info, const tIntersectInfo* intersect)
{
    Life = 0.0f;
    Collision(info, intersect);
}
#endif

INCLUDE_ASM("object/rollermodifier", runCollide__15cRollerModifieri);
#ifdef SKIP_ASM
bool cRollerModifier::runCollide(int)
{
    return false;
}
#endif

INCLUDE_ASM("object/rollermodifier", setBoundBox__15cRollerModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cRollerModifier::setBoundBox(const tBoundBox& box)
{
    boundbox = box;
}
#endif

INCLUDE_ASM("object/rollermodifier", getBoundBox__C15cRollerModifier);
#ifdef SKIP_ASM
const tBoundBox* cRollerModifier::getBoundBox() const
{
    return &boundbox;
}
#endif

INCLUDE_ASM("object/rollermodifier", getRadius__C15cRollerModifier);
#ifdef SKIP_ASM
float cRollerModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("object/rollermodifier", setRadius__15cRollerModifierf);
#ifdef SKIP_ASM
void cRollerModifier::setRadius(float radius)
{
    Radius = radius;
}
#endif

INCLUDE_ASM("object/rollermodifier", getRootTransform__15cRollerModifier);
#ifdef SKIP_ASM
const t4Matrix* cRollerModifier::getRootTransform()
{
    return &Transform;
}
#endif

INCLUDE_ASM("object/rollermodifier", getRootTransform__15cRollerModifierP15tInstanceRecord);
#ifdef SKIP_ASM
const t4Matrix* cRollerModifier::getRootTransform(tInstanceRecord*)
{
    return &Transform;
}
#endif

INCLUDE_ASM("object/rollermodifier", getTransformType__C15cRollerModifier);
#ifdef SKIP_ASM
int cRollerModifier::getTransformType() const
{
    return 5;
}
#endif

