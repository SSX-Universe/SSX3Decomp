#include "common.h"
#include "ui/uimenu.h"

INCLUDE_ASM("ui/uigroup", setUIData__8cUIGroupP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIGroup::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
}
#endif

INCLUDE_ASM("ui/uigroup", setFocus__8cUIGroupb);
#ifdef SKIP_ASM
void cUIGroup::setFocus(bool focus)
{
    cListOpSetFocus op(focus);
    mList.traverseFlat(&op);
    mAttr.mFocused = focus != 0;
}
#endif

INCLUDE_ASM("ui/uigroup", getObjectByHashName__8cUIGroupUi);
#ifdef SKIP_ASM
// The group itself, or the first child (searched recursively) with that hash name.
cUIThing* cUIGroup::getObjectByHashName(unsigned int hashname)
{
    if (cUIThing::getObjectByHashName(hashname) != 0) {
        return this;
    }
    cUIThing* child = static_cast<cUIThing*>(mList.first());
    if (child != 0) {
        do {
            cUIThing* found = child->getObjectByHashName(hashname);
            if (found != 0) {
                return found;
            }
            child = static_cast<cUIThing*>(child->next());
        } while (!child->isSentinel());
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uigroup", updateLocale__8cUIGroup);
#ifdef SKIP_ASM
// Refreshes the localised text of every child.
void cUIGroup::updateLocale()
{
    cUIThing* child = static_cast<cUIThing*>(mList.first());
    if (child != 0) {
        do {
            child->updateLocale();
            child = static_cast<cUIThing*>(child->next());
        } while (!child->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uigroup", onInput__8cUIGroupPC8cUIInput);
#ifdef SKIP_ASM
bool cUIGroup::onInput(const cUIInput* pInput)
{
    if (isStatic()) {
        return false;
    }
    cListOpOnInput op(pInput);
    return mList.traverseFlat(&op) != 0;
}
#endif

INCLUDE_ASM("ui/uigroup", render3D__8cUIGroupP16cUIRenderContext);
#ifdef SKIP_ASM
void cUIGroup::render3D(cUIRenderContext* pRenCon)
{
    cUIThing* child = static_cast<cUIThing*>(mList.first());
    if (child != 0) {
        while (!child->isSentinel()) {
            child->render3D(pRenCon);
            child = static_cast<cUIThing*>(child->next());
        }
    }
}
#endif

INCLUDE_ASM("ui/uigroup", render2D__8cUIGroupff);
#ifdef SKIP_ASM
// Draws the visible children at the group's position.
void cUIGroup::render2D(float x, float y)
{
    cUIThing* child = static_cast<cUIThing*>(mList.first());
    if (child != 0) {
        do {
            if (child->isVisible()) {
                child->render2D(mPosition.Vector.X + x, mPosition.Vector.Y + y);
            }
            child = static_cast<cUIThing*>(child->next());
        } while (!child->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uigroup", update__8cUIGroupUs);
#ifdef SKIP_ASM
// Updates the children, then the group itself.
void cUIGroup::update(unsigned short FrameNum)
{
    cUIThing* child = static_cast<cUIThing*>(mList.first());
    if (child != 0) {
        while (!child->isSentinel()) {
            child->update(FrameNum);
            child = static_cast<cUIThing*>(child->next());
        }
    }
    cUIThing::update(FrameNum);
}
#endif

