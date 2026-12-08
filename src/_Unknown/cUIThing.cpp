#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uithing.h"
#endif
#include "ui/uithing.h"

// Out-of-line copies of the inlines in ui/uithing.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cUIThing", __8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", isPlayingAnimation__8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isPlayingAnimation()
{
    return mpAnim != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", func_003A4950);

INCLUDE_ASM("_Unknown/cUIThing", isHorizontal__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isHorizontal() const
{
    return !mAttr.mOrientation;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", func_003A4968);

INCLUDE_ASM("_Unknown/cUIThing", isActive__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isActive() const
{
    return mAttr.mActive;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", isCached__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", isEnabled__C8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isEnabled() const
{
    return mAttr.mEnabled;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", isFocused__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", isStatic__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", isVisible__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", isWrap__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", setActive__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setActive(bool active)
{
    mAttr.mActive = active != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setCached__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setCached(bool cached)
{
    mAttr.mCached = cached != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setEnabled__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setEnabled(bool enabled)
{
    mAttr.mEnabled = enabled != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setFocus__8cUIThingb);

INCLUDE_ASM("_Unknown/cUIThing", setStatic__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setStatic(bool isStatic)
{
    mAttr.mStatic = isStatic != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setVisible__8cUIThingb);
#ifdef SKIP_ASM
void cUIThing::setVisible(bool visible)
{
    mAttr.mVisible = visible != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setWrap__8cUIThingb);

INCLUDE_ASM("_Unknown/cUIThing", getMiscData__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", setMiscData__8cUIThingi);

INCLUDE_ASM("_Unknown/cUIThing", setOrientation__8cUIThingQ28cUIThing12tOrientation);

INCLUDE_ASM("_Unknown/cUIThing", setColour__8cUIThingRC5tARGB);
#ifdef SKIP_ASM
void cUIThing::setColour(const tARGB& colour)
{
    mColour = colour;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", func_003A4B20);

INCLUDE_ASM("_Unknown/cUIThing", getColour__8cUIThingR5tARGB);
#ifdef SKIP_ASM
void cUIThing::getColour(tARGB& colour)
{
    colour = mColour;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", func_003A4B50);

INCLUDE_ASM("_Unknown/cUIThing", func_003A4B58);

INCLUDE_ASM("_Unknown/cUIThing", getDrawLayer__C8cUIThing);
#ifdef SKIP_ASM
unsigned char cUIThing::getDrawLayer() const
{
    return mAttr.mLayer;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setDrawLayer__8cUIThingUc);

INCLUDE_ASM("_Unknown/cUIThing", setPivot__8cUIThingUc);

INCLUDE_ASM("_Unknown/cUIThing", getPivot__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", setHashName__8cUIThingUi);

INCLUDE_ASM("_Unknown/cUIThing", getHashName__C8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", onInput__8cUIThingPC8cUIInput);
#ifdef SKIP_ASM
bool cUIThing::onInput(const cUIInput* input)
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", updateLocale__8cUIThing);
#ifdef SKIP_ASM
void cUIThing::updateLocale() {}
#endif

INCLUDE_ASM("_Unknown/cUIThing", render2D__8cUIThingff);
#ifdef SKIP_ASM
void cUIThing::render2D(float, float) {}
#endif

INCLUDE_ASM("_Unknown/cUIThing", render3D__8cUIThingP16cUIRenderContext);
#ifdef SKIP_ASM
void cUIThing::render3D(cUIRenderContext *) {}
#endif

INCLUDE_ASM("_Unknown/cUIThing", func_003A4BF8);

INCLUDE_ASM("_Unknown/cUIThing", func_003A4C00);

INCLUDE_ASM("_Unknown/cUIThing", getPosition__C8cUIThingR8t3Vector);

INCLUDE_ASM("_Unknown/cUIThing", setPosition__8cUIThingRC8t3Vector);

INCLUDE_ASM("_Unknown/cUIThing", getScale__C8cUIThingR8t3Vector);

INCLUDE_ASM("_Unknown/cUIThing", setScale__8cUIThingRC8t3Vector);
#ifdef SKIP_ASM
void cUIThing::setScale(const t3Vector& scale)
{
    mScale = scale;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", getScreen__8cUIThing);

INCLUDE_ASM("_Unknown/cUIThing", getSize__8cUIThingR8t3Vector);
#ifdef SKIP_ASM
void cUIThing::getSize(t3Vector& size)
{
    size = mSize;
}
#endif

INCLUDE_ASM("_Unknown/cUIThing", setSize__8cUIThingRC8t3Vector);
#ifdef SKIP_ASM
void cUIThing::setSize(const t3Vector& size)
{
    mSize = size;
}
#endif
