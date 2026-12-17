#include "common.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "eamath.h"
#include "argb.h"
#include "render/font.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3998[] = "%.4f";
char D_004A39A0[] = "%.3f";
char D_004A39A8[] = "%.2f";
char D_004A39B0[] = "%.1f";
char D_004A39B8[] = "%.0f";
char D_004A39C0[] = "%.3g";
char D_004A39C8[] = "%3.2f";
char D_004A39D0[] = "_";
char D_004A39D8[] = "X";
char D_004A39E0[] = "Y";
char D_004A39E8[] = "Z";
char D_004A39F0[] = ",";
char D_004A39F8[] = "buffer";
#endif

INCLUDE_ASM("util/menu", __9cMenuItemi);
#ifdef SKIP_ASM
cMenuItem::cMenuItem(int id)
{
    Flags = 1;
    ID = id;
    Arg = 0;
}
#endif

INCLUDE_ASM("util/menu", _$_9cMenuItem);
#ifdef SKIP_ASM
cMenuItem::~cMenuItem()
{
}
#endif

INCLUDE_ASM("util/menu", input__9cMenuItem);
#ifdef SKIP_ASM
tMIR cMenuItem::input()
{
    switch (getKey())
    {
    case kMenuKeyBack:
        return MIR_PopMenu;
    case kMenuKeyCancel:
        return MIR_ExitMenu;
    case kMenuKeyUp:
        return MIR_PrevItem;
    case kMenuKeyDown:
        return MIR_NextItem;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::canHaveFocus()
{
    return isActive() && !isLocked();
}
#endif

INCLUDE_ASM("util/menu", gainFocus__9cMenuItem12tMIGainFocus);
#ifdef SKIP_ASM
void cMenuItem::gainFocus(tMIGainFocus whence)
{
}
#endif

INCLUDE_ASM("util/menu", loseFocus__9cMenuItem);
#ifdef SKIP_ASM
void cMenuItem::loseFocus()
{
}
#endif

INCLUDE_ASM("util/menu", isActive__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isActive()
{
    return Flags & 1;
}
#endif

INCLUDE_ASM("util/menu", activate__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::activate(int active)
{
    if (active)
    {
        Flags |= 1;
    }
    else
    {
        Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("util/menu", isLocked__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isLocked()
{
    return Flags & 0x8;
}
#endif

INCLUDE_ASM("util/menu", lock__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::lock(int locked)
{
    if (locked)
    {
        Flags |= 0x8;
    }
    else
    {
        Flags &= ~0x8;
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__9cMenuItem);
#ifdef SKIP_ASM
tMenuKeys cMenuItem::getKey()
{
    return Menu->getMenuSys()->getKey();
}
#endif

INCLUDE_ASM("util/menu", getLeft__9cMenuItem);
#ifdef SKIP_ASM
float cMenuItem::getLeft()
{
    return Menu->getMenuSys()->getLeft();
}
#endif

INCLUDE_ASM("util/menu", getRight__9cMenuItem);
#ifdef SKIP_ASM
float cMenuItem::getRight()
{
    return Menu->getMenuSys()->getRight();
}
#endif

INCLUDE_ASM("util/menu", getUp__9cMenuItem);
#ifdef SKIP_ASM
float cMenuItem::getUp()
{
    return Menu->getMenuSys()->getUp();
}
#endif

INCLUDE_ASM("util/menu", getDown__9cMenuItem);
#ifdef SKIP_ASM
float cMenuItem::getDown()
{
    return Menu->getMenuSys()->getDown();
}
#endif

INCLUDE_ASM("util/menu", getLeftShift__9cMenuItem);
#ifdef SKIP_ASM
bool cMenuItem::getLeftShift()
{
    return Menu->getMenuSys()->getLeftShift();
}
#endif

INCLUDE_ASM("util/menu", getRightShift__9cMenuItem);
#ifdef SKIP_ASM
bool cMenuItem::getRightShift()
{
    return Menu->getMenuSys()->getRightShift();
}
#endif

INCLUDE_ASM("util/menu", textPreRender__9cMenuItemPCcN21);
#ifdef SKIP_ASM
// The text's width in the menu font, or 0 without text (retail builds the result in a temporary).
static inline float textWidthOrZero(cMenuItem* item, const char* text)
{
    float width;
    if (text) {
        width = item->getMenu().getMenuSys()->getFont()->textExtent(text, 0, false);
    } else {
        width = 0.0f;
    }
    return width;
}

// Measures a row of up to three texts (left, centred, right) in the menu font and returns its rect at (0, 0),
// padded and at least 100 wide.
tRect cMenuItem::textPreRender(const char* left, const char* center, const char* right)
{
    tRect rect;
    t2Vector scale;
    float zero = 0.0f;
    rect.Y = zero;
    rect.X = zero;
    cFont* font = Menu->getMenuSys()->getFont();
    float height = font->getMaxCharHeight();
    float sx = font->Scale.Vector.X / font->BaseScale.Vector.X;
    float sy = font->Scale.Vector.Y / font->BaseScale.Vector.Y;
    scale.Vector.X = sx;
    scale.Vector.Y = sy;
    rect.H = height * sy;
    if (left && center && right) {
        rect.W = Menu->getMenuSys()->getFont()->textExtent(center, 0, false) +
                 (Menu->getMenuSys()->getFont()->textExtent(left, 0, false) >
                          Menu->getMenuSys()->getFont()->textExtent(right, 0, false)
                      ? Menu->getMenuSys()->getFont()->textExtent(left, 0, false)
                      : Menu->getMenuSys()->getFont()->textExtent(right, 0, false)) * 2.0f +
                 32.0f;
    } else {
        float width = textWidthOrZero(this, left);
        if (center) {
            width += Menu->getMenuSys()->getFont()->textExtent(center, 0, false);
        }
        if (right) {
            width += Menu->getMenuSys()->getFont()->textExtent(right, 0, false);
        }
        rect.W = width;
        if ((left && (center || right)) || (center && right)) {
            rect.W += 16.0f;
        }
    }
    rect.H += 12.0f;
    rect.W = (rect.W >? 100.0f) + 32.0f; // g++ min/max operator; fMin/fMax doesn't match here
    return rect;
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemRC5tRectPCcN22RC5tARGBT5);
#ifdef SKIP_ASM
// Draws the item box, then the caption on the left, the value in the middle and the widest text on the right.
void cMenuItem::textRender(const tRect& rect, const char* left, const char* center, const char* right,
                           const tARGB& boxClr, const tARGB& textClr)
{
    Menu->drawBox(rect, boxClr);
    Menu->getMenuSys()->getFont()->Color = textClr;
    Menu->getMenuSys()->getFont()->setShadowOffset(t2Vector(2.0f, 2.0f));
    if (left != 0) {
        Menu->getMenuSys()->getFont()->text(rect.X + 16.0f, rect.Y + 6.0f - 1.0f, left);
    }
    if (center != 0) {
        float width = Menu->getMenuSys()->getFont()->textExtent(center, 0, false);
        Menu->getMenuSys()->getFont()->text(rect.X + (rect.W - width) * 0.5f, rect.Y + 6.0f - 1.0f, center);
    }
    if (right != 0) {
        float width = Menu->getMenuSys()->getFont()->textExtent(right, 0, false);
        Menu->getMenuSys()->getFont()->text(rect.X + (rect.W - width) - 16.0f, rect.Y + 6.0f - 1.0f, right);
    }
    Menu->getMenuSys()->getFont()->clearShadowOffset();
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemRC5tRectPCcN22);
#ifdef SKIP_ASM
// The text colours of a focused and an unfocused item (unnamed; see docs/unnamed_symbols.md).
extern const tARGB kBoxSelectedColor;
extern const tARGB kBoxUnselectedColor;
extern const tRGB kTextSelectedColor;
extern const tRGB kTextUnselectedColor;

void cMenuItem::textRender(const tRect& rect, const char* left, const char* center, const char* right)
{
    bool focused = this == Menu->getFocusItem();
    textRender(rect, left, center, right, focused ? kBoxSelectedColor : kBoxUnselectedColor,
               focused ? kTextSelectedColor : kTextUnselectedColor);
}
#endif

INCLUDE_ASM("util/menu", __5cMenu);
#ifdef SKIP_ASM
cMenu::cMenu()
{
    NumItems = 0;
    FocusItem = 0;
    TopItem = 0;
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", _$_5cMenu);
#ifdef SKIP_ASM
cMenu::~cMenu()
{
}
#endif

INCLUDE_ASM("util/menu", checkFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::checkFocus()
{
    if (!Items[FocusItem]->canHaveFocus())
    {
        nextFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", nextFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::nextFocus()
{
    int old = FocusItem;
    do
    {
        FocusItem = (FocusItem + 1) % NumItems;
        if (FocusItem == old)
        {
            return;
        }
    } while (!Items[FocusItem]->canHaveFocus());
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromAbove);
}
#endif

INCLUDE_ASM("util/menu", prevFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::prevFocus()
{
    int old = FocusItem;
    do
    {
        FocusItem = (FocusItem + NumItems - 1) % NumItems;
        if (FocusItem == old)
        {
            return;
        }
    } while (!Items[FocusItem]->canHaveFocus());
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromBelow);
}
#endif

INCLUDE_ASM("util/menu", input__5cMenu);
#ifdef SKIP_ASM
tMIR cMenu::input()
{
    checkFocus();
    tMIR result = Items[FocusItem]->input();
    switch (result)
    {
    case MIR_NextItem:
        nextFocus();
        return MIR_Null;
    case MIR_PrevItem:
        prevFocus();
        return MIR_Null;
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", onCommand__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cMenu::onCommand(cMenuItem* item, int arg)
{
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", onChange__5cMenuP9cMenuItem);
#ifdef SKIP_ASM
void cMenu::onChange(cMenuItem* item)
{
}
#endif

INCLUDE_ASM("util/menu", render__5cMenu);
#ifdef SKIP_ASM
// Draws the items centred on the screen. A list that doesn't fit scrolls so that the focused item stays
// visible, with an arrow at each end that has more items.
void cMenu::render()
{
    tRect area;
    tRect rects[70];
    area.X = area.Y = area.W = area.H = 0.0f;
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->isActive()) {
            rects[i] = Items[i]->preRender();
            area.H += rects[i].H;
            if (area.W < rects[i].W) {
                area.W = rects[i].W;
            }
        } else {
            rects[i].W = rects[i].H = 0.0f;
        }
    }

    area.X = (MenuSys->getDisplayWidth() - area.W) * 0.5f;
    // The offset plus the display height is the whole screen, as the PSP build writes it.
    if (area.H > MenuSys->getMenuYOffset() + MenuSys->getDisplayHeight() - 53.0f * 2.0f) {
        if (FocusItem < TopItem) {
            TopItem = FocusItem;
        }
        float visible = 0.0f;
        for (int i = TopItem; i <= FocusItem; i++) {
            visible += rects[i].H;
        }
        while (TopItem < FocusItem && visible > MenuSys->getDisplayHeight() - 106.0f) {
            visible -= rects[TopItem].H;
            TopItem++;
        }
        area.Y = 53.0f;
    } else {
        TopItem = 0;
        area.Y = (MenuSys->getDisplayHeight() - area.H) * 0.5f;
    }

    preRender();
    int item;
    for (item = TopItem; item < NumItems; item++) {
        if (Items[item]->isActive()) {
            if (item != FocusItem && area.Y + rects[item].H > MenuSys->getDisplayHeight() - 53.0f) {
                break;
            }
            rects[item].X = area.X;
            rects[item].Y = MenuSys->getMenuYOffset() + area.Y;
            rects[item].W = area.W;
            area.Y += rects[item].H;
            Items[item]->render(rects[item]);
        }
    }

    if (TopItem != 0) {
        renderUpArrow(
            tRect((MenuSys->getDisplayWidth() - 22.0f) * 0.5f, MenuSys->getMenuYOffset() + 32.0f, 22.0f, 15.0f));
    }
    if (item != NumItems) {
        renderDownArrow(tRect((MenuSys->getDisplayWidth() - 22.0f) * 0.5f,
                              MenuSys->getMenuYOffset() + MenuSys->getDisplayHeight() - 15.0f - 32.0f, 22.0f, 15.0f));
    }
    postRender();
}
#endif

INCLUDE_ASM("util/menu", preRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::preRender()
{
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(0x11); // GM_DRAWLAYER_OVERLAY2 in the PSP's enum
    cGraphicsMan::TheGraphicsMan->SetPixelTest(2, 3, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5); // GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
}
#endif

INCLUDE_ASM("util/menu", postRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::postRender()
{
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("util/menu", drawRect__FP9tBxVertexRC5tRectT1);
#ifdef SKIP_ASM
void drawRect(tBxVertex* v, const tRect& rect, const tRect& uv)
{
    v[0].p = t4Vector(rect.X, rect.Y, 0.0f, 1.0f);
    v[0].u = uv.X;
    v[0].v = uv.Y;
    v[1].p = t4Vector(rect.X + rect.W, rect.Y, 0.0f, 1.0f);
    v[1].u = uv.X + uv.W;
    v[1].v = uv.Y;
    v[2].p = t4Vector(rect.X, rect.Y + rect.H, 0.0f, 1.0f);
    v[2].u = uv.X;
    v[2].v = uv.Y + uv.H;
    v[3].p = t4Vector(rect.X + rect.W, rect.Y + rect.H, 0.0f, 1.0f);
    v[3].u = uv.X + uv.W;
    v[3].v = uv.Y + uv.H;
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, v, 0);
}
#endif

INCLUDE_ASM("util/menu", drawBox__5cMenuRC5tRectRC5tARGB);
#ifdef SKIP_ASM
// Draws the box as nine textured quads: four 5-pixel corners, four edges and the middle. It draws two layers
// below the current one.
void cMenu::drawBox(const tRect& rect, const tARGB& color)
{
    tBxVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].a = static_cast<int>(color.A * 128.0f);
        vertices[i].r = static_cast<int>(color.R * 128.0f);
        vertices[i].g = static_cast<int>(color.G * 128.0f);
        vertices[i].b = static_cast<int>(color.B * 128.0f);
        vertices[i].one = 1.0f;
    }

    int layer = cGraphicsMan::TheGraphicsMan->CurrentDrawState()->getDrawLayer();
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((layer - 2) >? 0);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
    cGraphicsMan::TheGraphicsMan->SetTexture(MenuSys->getBoxTexture(), 0);

    float left = rect.X + 5.0f;
    float top = rect.Y + 5.0f;
    float width = rect.W - 10.0f;
    float height = rect.H - 10.0f;
    float right = rect.X + rect.W - 5.0f;
    float bottom = rect.Y + rect.H - 5.0f;

    tRect pos;
    tRect uv;
    pos.set(rect.X, rect.Y, 5.0f, 5.0f);
    uv.set(0.0f, 0.0f, 0.25f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(right, rect.Y, 5.0f, 5.0f);
    uv.set(0.75f, 0.0f, 0.25f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(right, bottom, 5.0f, 5.0f);
    uv.set(0.75f, 0.75f, 0.25f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(rect.X, bottom, 5.0f, 5.0f);
    uv.set(0.0f, 0.75f, 0.25f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(left, rect.Y, width, 5.0f);
    uv.set(0.25f, 0.0f, 0.5f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(left, bottom, width, 5.0f);
    uv.set(0.25f, 0.75f, 0.5f, 0.25f);
    drawRect(vertices, pos, uv);
    pos.set(rect.X, top, 5.0f, height);
    uv.set(0.0f, 0.25f, 0.25f, 0.5f);
    drawRect(vertices, pos, uv);
    pos.set(right, top, 5.0f, height);
    uv.set(0.75f, 0.25f, 0.25f, 0.5f);
    drawRect(vertices, pos, uv);
    pos.set(left, top, width, height);
    uv.set(0.25f, 0.25f, 0.5f, 0.5f);
    drawRect(vertices, pos, uv);

    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer >? 0);
}
#endif

INCLUDE_ASM("util/menu", drawBox__5cMenuRC5tRectb);
#ifdef SKIP_ASM
// Box colours for the focused and the other menus; the real names aren't known.
extern const tARGB kBoxSelectedColor;
extern const tARGB kBoxUnselectedColor;

void cMenu::drawBox(const tRect& rect, bool isSelected)
{
    drawBox(rect, isSelected ? kBoxSelectedColor : kBoxUnselectedColor);
}
#endif

INCLUDE_ASM("util/menu", renderUpArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
// The box colours (see docs/unnamed_symbols.md).
extern const tARGB kBoxSelectedColor;
extern const tRGB kTextSelectedColor;

void cMenu::renderUpArrow(const tRect& rect)
{
    drawBox(rect, kBoxSelectedColor);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(1);

    tBxVertex vertices[6];
    for (int i = 0; i < 6; i++) {
        vertices[i].a = 128;
        vertices[i].r = static_cast<int>(kTextSelectedColor.R * 128.0f);
        vertices[i].g = static_cast<int>(kTextSelectedColor.G * 128.0f);
        vertices[i].b = static_cast<int>(kTextSelectedColor.B * 128.0f);
        vertices[i].u = 0.0f;
        vertices[i].v = 0.0f;
        vertices[i].one = 1.0f;
    }

    vertices[0].p = t4Vector(rect.X + 6.0f, rect.Y + rect.H - 4.0f, 0.0f, 1.0f);
    vertices[1].p = t4Vector(rect.X + 6.0f, rect.Y + rect.H - 4.0f - 3.0f, 0.0f, 1.0f);
    vertices[2].p = t4Vector(rect.X + rect.W * 0.5f, rect.Y + 3.0f + 3.0f, 0.0f, 1.0f);
    vertices[3].p = t4Vector(rect.X + rect.W * 0.5f, rect.Y + 3.0f, 0.0f, 1.0f);
    vertices[4].p = t4Vector(rect.X + rect.W - 6.0f, rect.Y + rect.H - 4.0f, 0.0f, 1.0f);
    vertices[5].p = t4Vector(rect.X + rect.W - 6.0f, rect.Y + rect.H - 4.0f - 3.0f, 0.0f, 1.0f);

    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(6, vertices, 0);
}
#endif

INCLUDE_ASM("util/menu", renderDownArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
void cMenu::renderDownArrow(const tRect& rect)
{
    drawBox(rect, kBoxSelectedColor);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(1);

    tBxVertex vertices[6];
    for (int i = 0; i < 6; i++) {
        vertices[i].a = 128;
        vertices[i].r = static_cast<int>(kTextSelectedColor.R * 128.0f);
        vertices[i].g = static_cast<int>(kTextSelectedColor.G * 128.0f);
        vertices[i].b = static_cast<int>(kTextSelectedColor.B * 128.0f);
        vertices[i].u = 0.0f;
        vertices[i].v = 0.0f;
        vertices[i].one = 1.0f;
    }

    vertices[0].p = t4Vector(rect.X + 6.0f, rect.Y + 3.0f, 0.0f, 1.0f);
    vertices[1].p = t4Vector(rect.X + 6.0f, rect.Y + 3.0f + 3.0f, 0.0f, 1.0f);
    vertices[2].p = t4Vector(rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f - 3.0f, 0.0f, 1.0f);
    vertices[3].p = t4Vector(rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f, 0.0f, 1.0f);
    vertices[4].p = t4Vector(rect.X + rect.W - 6.0f, rect.Y + 3.0f, 0.0f, 1.0f);
    vertices[5].p = t4Vector(rect.X + rect.W - 6.0f, rect.Y + 3.0f + 3.0f, 0.0f, 1.0f);

    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(6, vertices, 0);
}
#endif

INCLUDE_ASM("util/menu", addItem__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
void cMenu::addItem(cMenuItem* p, int pos)
{
    p->Menu = this;
    if (pos < 0)
    {
        pos = NumItems;
    }
    for (int i = NumItems; i > pos; i--)
    {
        Items[i] = Items[i - 1];
    }
    Items[pos] = p;
    if (MenuSys && FocusItem >= pos && NumItems)
    {
        FocusItem++;
    }
    NumItems++;
}
#endif

INCLUDE_ASM("util/menu", remItem__5cMenui);
#ifdef SKIP_ASM
void cMenu::remItem(int index)
{
    for (int i = index; i < NumItems - 1; i++) {
        Items[i] = Items[i + 1];
    }
    NumItems--;

    // Keep the focus on the same item, and inside the list.
    if (index < FocusItem) {
        FocusItem--;
    }
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }
    if (index == FocusItem) {
        checkFocus();
    }
    if (FocusItem < 0) {
        FocusItem = 0;
    }
}
#endif

INCLUDE_ASM("util/menu", remAllItems__5cMenu);
#ifdef SKIP_ASM
void cMenu::remAllItems()
{
    FocusItem = 0;
    NumItems = 0;
}
#endif

INCLUDE_ASM("util/menu", sortItems__5cMenuPFP9cMenuItemP9cMenuItem_i);
#ifdef SKIP_ASM
void cMenu::sortItems(int (*compare)(cMenuItem*, cMenuItem*))
{
    gpMenuSortCompare = compare;
    qsort(Items, NumItems, sizeof(cMenuItem*), compareItems);
    gpMenuSortCompare = 0;
    checkFocus();
}
#endif

INCLUDE_ASM("util/menu", setFocus__5cMenui);
#ifdef SKIP_ASM
void cMenu::setFocus(int item)
{
    if (item < 0)
    {
        item += NumItems;
    }
    if (item != FocusItem)
    {
        Items[FocusItem]->loseFocus();
        FocusItem = item;
        Items[item]->gainFocus(MIGF_FromOutside);
        checkFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", getFocus__5cMenu);
#ifdef SKIP_ASM
int cMenu::getFocus()
{
    checkFocus();
    return FocusItem;
}
#endif

INCLUDE_ASM("util/menu", getFocusItem__5cMenu);
#ifdef SKIP_ASM
cMenuItem* cMenu::getFocusItem()
{
    return Items[getFocus()];
}
#endif

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* parent)
{
    MenuSys = parent;

    // Items may have been removed since this menu was last open.
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }

    Items[FocusItem]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif

INCLUDE_ASM("util/menu", onLoseFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::onLoseFocus()
{
    Items[FocusItem]->loseFocus();
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", __8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::cMenuSys()
{
    MenuDepth = 0;
    init();
}
#endif

INCLUDE_ASM("util/menu", _$_8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::~cMenuSys()
{
}
#endif

INCLUDE_ASM("util/menu", init__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::init()
{
    Key = kMenuKeyNull;
    setFont(0);
    Active = 0;
    MenuDepth = 0;
    MenuYOffset = 0;
    VKey = -1;
    AsciiKey = -1;
}
#endif

INCLUDE_ASM("util/menu", isActive__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::isActive()
{
    return MenuDepth != 0 && Active != 0;
}
#endif

INCLUDE_ASM("util/menu", activate__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::activate(int active)
{
    Active = active;
}
#endif

#ifdef SKIP_ASM
// Inline in the PSP build: there is a pad with buttons to read.
// The USB keyboard's object and reader (online/usbkeyboard, not decompiled).
extern void* gpUsbKeyboard;
bool readKey(void* keyboard, int port, int* vkey, int* asciiKey);
#endif

INCLUDE_ASM("util/menu", input__8cMenuSys);
#ifdef SKIP_ASM
// Reads the pad's menu key, or failing that a keyboard key (Windows virtual-key codes), and lets the top
// menu act on it.
void cMenuSys::input()
{
    if (MenuDepth == 0 || !Input->isActive()) {
        return;
    }
    int key = static_cast<int>(Input->getValue(kIS_MenuKey));
    Key = static_cast<tMenuKeys>(key);
    int* vkey = &VKey;
    int* asciiKey = &AsciiKey;
    *vkey = -1;
    *asciiKey = -1;
    if (key == -1) {
        if (gpUsbKeyboard && readKey(gpUsbKeyboard, 0, vkey, asciiKey)) {
            if (AsciiKey < 0x20) {
                AsciiKey = -1;
            }
            switch (VKey) {
            case 38: // up
                Key = kMenuKeyUp;
                break;
            case 40: // down
                Key = kMenuKeyDown;
                break;
            case 37: // left
                Key = kMenuKeyLeft;
                break;
            case 39: // right
                Key = kMenuKeyRight;
                break;
            case 45: // insert
                Key = kMenuKeyOpt1;
                break;
            case 46: // delete
                Key = kMenuKeyOpt2;
                break;
            case 13: // return
                Key = kMenuKeySelect;
                break;
            case 27: // escape
                Key = kMenuKeyCancel;
                break;
            }
        }
    }
    switch (MenuStack[MenuDepth - 1]->input()) {
    case MIR_PopMenu:
        popMenu();
        break;
    case MIR_ExitMenu:
        while (MenuDepth != 0) {
            popMenu();
        }
        break;
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__8cMenuSys);
#ifdef SKIP_ASM
tMenuKeys cMenuSys::getKey()
{
    return Key;
}
#endif

INCLUDE_ASM("util/menu", getVKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getVKey()
{
    return VKey;
}
#endif

INCLUDE_ASM("util/menu", getAsciiKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getAsciiKey()
{
    return AsciiKey;
}
#endif

INCLUDE_ASM("util/menu", getLeft__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getLeft()
{
    return Input->getValue(kIS_MenuLeft);
}
#endif

INCLUDE_ASM("util/menu", getRight__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getRight()
{
    return Input->getValue(kIS_MenuRight);
}
#endif

INCLUDE_ASM("util/menu", getUp__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getUp()
{
    return Input->getValue(kIS_MenuUp);
}
#endif

INCLUDE_ASM("util/menu", getDown__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getDown()
{
    return Input->getValue(kIS_MenuDown);
}
#endif

INCLUDE_ASM("util/menu", getLeftShift__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::getLeftShift()
{
    return Input->getValue(kIS_MenuLeftShift) != 0.0f;
}
#endif

INCLUDE_ASM("util/menu", getRightShift__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::getRightShift()
{
    return Input->getValue(kIS_MenuRightShift) != 0.0f;
}
#endif

INCLUDE_ASM("util/menu", render__8cMenuSys);
#ifdef SKIP_ASM
// Draws the menu on top of the stack, at 85% of the font's size.
void cMenuSys::render()
{
    Font->setScale(t2Vector(0.85f, 0.85f));
    MenuStack[MenuDepth - 1]->render();
}
#endif

INCLUDE_ASM("util/menu", pushMenu__8cMenuSysP5cMenu);
#ifdef SKIP_ASM
// Opens a menu on top of the stack and gives it the focus.
void cMenuSys::pushMenu(cMenu* menu)
{
    if (MenuDepth) {
        MenuStack[MenuDepth - 1]->onLoseFocus();
    }

    MenuStack[MenuDepth++] = menu;
    MenuStack[MenuDepth - 1]->onGainFocus(this);
    activate(1);
}
#endif

INCLUDE_ASM("util/menu", popMenu__8cMenuSys);
#ifdef SKIP_ASM
// Closes the top menu. Closing the last one deactivates the menu system.
void cMenuSys::popMenu()
{
    MenuDepth--;
    MenuStack[MenuDepth]->onLoseFocus();

    if (MenuDepth) {
        MenuStack[MenuDepth - 1]->onGainFocus(this);
    }
    if (!MenuDepth) {
        activate(0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cBoolMenuItemiPbPCcN23);
#ifdef SKIP_ASM
cBoolMenuItem::cBoolMenuItem(int id, bool* flag, const char* cap, const char* on, const char* off)
    : cMenuItem(id)
{
    Caption = cap;
    OnText = on;
    OffText = off;
    Flag = flag;
}
#endif

INCLUDE_ASM("util/menu", input__13cBoolMenuItem);
#ifdef SKIP_ASM
// Left/right (when there are on/off texts) or select toggles the flag.
tMIR cBoolMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if ((OnText && OffText && (getKey() == kMenuKeyLeft || getKey() == kMenuKeyRight)) ||
        getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cBoolMenuItem);
#ifdef SKIP_ASM
// With on/off texts the item is as wide as the wider of the two; otherwise it's just the caption.
tRect cBoolMenuItem::preRender()
{
    if (OnText && OffText) {
        tRect on;
        tRect off;
        on = textPreRender(Caption, 0, OnText);
        off = textPreRender(Caption, 0, OffText);
        return on.W > off.W ? on : off;
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cBoolMenuItemRC5tRect);
#ifdef SKIP_ASM
void cBoolMenuItem::render(const tRect& rect)
{
    if (OnText && OffText) {
        textRender(rect, Caption, 0, *Flag ? OnText : OffText);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItem);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemi);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemiPiPCciPC11tCFMEnumTag);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id, int* value, const char* caption, int numTags, const tCFMEnumTag* tags)
    : cMenuItem(id)
{
    Caption = caption;
    Enum = value;
    NumTags = numTags;
    Tags = tags;
}
#endif

INCLUDE_ASM("util/menu", setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag);
#ifdef SKIP_ASM
// Uses a tag list that ends with a null Text, counting the entries.
void cEnumMenuItem::setEnumTagsNullTerm(const tCFMEnumTag* tags)
{
    Tags = tags;
    NumTags = 0;
    while (tags[NumTags].Text) {
        NumTags++;
    }
}
#endif

INCLUDE_ASM("util/menu", input__13cEnumMenuItem);
#ifdef SKIP_ASM
// Select runs the menu command; left/up and right/down cycle through the tags. A value that is not in the list
// jumps to the first or last tag.
tMIR cEnumMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if (getKey() == kMenuKeySelect) {
        ret = Menu->onCommand(this, 0);
    } else {
        int i = 0;
        while (true) {
            if (i == NumTags) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[0].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[NumTags - 1].Value;
                    Menu->onChange(this);
                }
                break;
            } else if (*Enum == Tags[i].Value) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[(i + NumTags - 1) % NumTags].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[(i + 1) % NumTags].Value;
                    Menu->onChange(this);
                }
                break;
            }
            i++;
        }
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cEnumMenuItem);
#ifdef SKIP_ASM
// As wide as the widest tag text (or the invalid-value text).
tRect cEnumMenuItem::preRender()
{
    tRect widest;
    widest = textPreRender(Caption, 0, "-- Invalid --");

    for (int i = 0; i < NumTags; i++) {
        tRect rect = textPreRender(Caption, 0, Tags[i].Text);
        if (rect.W > widest.W) {
            widest = rect;
        }
    }
    return widest;
}
#endif

INCLUDE_ASM("util/menu", render__13cEnumMenuItemRC5tRect);
#ifdef SKIP_ASM
// Shows the caption and the text of the tag matching the current value.
void cEnumMenuItem::render(const tRect& rect)
{
    int i = 0;
    for (;;) {
        if (i == NumTags) {
            textRender(rect, Caption, 0, "-- Invalid --");
            break;
        }
        if (*Enum == Tags[i].Value) {
            textRender(rect, Caption, 0, Tags[i].Text);
            return;
        }
        i++;
    }
}
#endif

INCLUDE_ASM("util/menu", __12cSubMenuItemP5cMenuPCc);
#ifdef SKIP_ASM
cSubMenuItem::cSubMenuItem(cMenu* sub, const char* caption) : cMenuItem(-1)
{
    Caption = caption;
    Sub = sub;
}
#endif

INCLUDE_ASM("util/menu", input__12cSubMenuItem);
#ifdef SKIP_ASM
tMIR cSubMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (!isLocked() && result == MIR_Null && getKey() == kMenuKeySelect) {
        getMenu().getMenuSys()->pushMenu(Sub);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cSubMenuItem);
#ifdef SKIP_ASM
tRect cSubMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cSubMenuItemRC5tRect);
#ifdef SKIP_ASM
void cSubMenuItem::render(const tRect& rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __12cPopMenuItemPCc);
#ifdef SKIP_ASM
cPopMenuItem::cPopMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", input__12cPopMenuItem);
#ifdef SKIP_ASM
tMIR cPopMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        getMenu().getMenuSys()->popMenu();
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cPopMenuItem);
#ifdef SKIP_ASM
tRect cPopMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cPopMenuItemRC5tRect);
#ifdef SKIP_ASM
void cPopMenuItem::render(const tRect& rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItem);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Arg = 0;
    Data = 0;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemi);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Arg = 0;
    Data = 0;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemiPCci);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id, const char* cap, int arg) : cMenuItem(id)
{
    Caption = cap;
    Arg = arg;
    Data = 0;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", init__16cCommandMenuItemPCci);
#ifdef SKIP_ASM
void cCommandMenuItem::init(const char* caption, int arg)
{
    Caption = caption;
    Arg = arg;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", input__16cCommandMenuItem);
#ifdef SKIP_ASM
tMIR cCommandMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        ret = getMenu().onCommand(this, Arg);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__16cCommandMenuItem);
#ifdef SKIP_ASM
tRect cCommandMenuItem::preRender()
{
    if (State) {
        return textPreRender(Caption, 0, State);
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__16cCommandMenuItemRC5tRect);
#ifdef SKIP_ASM
void cCommandMenuItem::render(const tRect& rect)
{
    if (State) {
        textRender(rect, Caption, 0, State);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __17cCallbackMenuItem);
#ifdef SKIP_ASM
cCallbackMenuItem::cCallbackMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Callback = 0;
}
#endif

INCLUDE_ASM("util/menu", __17cCallbackMenuItemiPCcPFv_v);
#ifdef SKIP_ASM
cCallbackMenuItem::cCallbackMenuItem(int id, const char* caption, void (*callback)()) : cMenuItem(id)
{
    Caption = caption;
    Callback = callback;
}
#endif

INCLUDE_ASM("util/menu", init__17cCallbackMenuItemPCcPFv_v);
#ifdef SKIP_ASM
void cCallbackMenuItem::init(const char* caption, void (*callback)())
{
    Caption = caption;
    Callback = callback;
}
#endif

INCLUDE_ASM("util/menu", input__17cCallbackMenuItem);
#ifdef SKIP_ASM
tMIR cCallbackMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (!isLocked() && result == MIR_Null && getKey() == kMenuKeySelect) {
        Callback();
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__17cCallbackMenuItem);
#ifdef SKIP_ASM
tRect cCallbackMenuItem::preRender()
{
    return textPreRender(Caption, 0, "[Callback on Select]");
}
#endif

INCLUDE_ASM("util/menu", render__17cCallbackMenuItemRC5tRect);
#ifdef SKIP_ASM
void cCallbackMenuItem::render(const tRect& rect)
{
    textRender(rect, Caption, 0, "[Callback on Select]");
}
#endif

INCLUDE_ASM("util/menu", __13cNullMenuItemPCc);
#ifdef SKIP_ASM
cNullMenuItem::cNullMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__13cNullMenuItem);
#ifdef SKIP_ASM
int cNullMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cNullMenuItem);
#ifdef SKIP_ASM
tRect cNullMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cNullMenuItemRC5tRect);
#ifdef SKIP_ASM
void cNullMenuItem::render(const tRect& rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __14cSpaceMenuItemi);
#ifdef SKIP_ASM
cSpaceMenuItem::cSpaceMenuItem(int space) : cMenuItem(-1)
{
    Space = space;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__14cSpaceMenuItem);
#ifdef SKIP_ASM
int cSpaceMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cSpaceMenuItem);
#ifdef SKIP_ASM
tRect cSpaceMenuItem::preRender()
{
    tRect t;
    t.X = t.Y = t.W = 0.0f;
    t.H = Space;
    return t;
}
#endif

INCLUDE_ASM("util/menu", render__14cSpaceMenuItemRC5tRect);
#ifdef SKIP_ASM
void cSpaceMenuItem::render(const tRect& rect)
{
}
#endif

INCLUDE_ASM("util/menu", __13cCharMenuItem);
#ifdef SKIP_ASM
cCharMenuItem::cCharMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __13cCharMenuItemi);
#ifdef SKIP_ASM
cCharMenuItem::cCharMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __13cCharMenuItemiPcccPCc);
#ifdef SKIP_ASM
cCharMenuItem::cCharMenuItem(int id, char* value, char min, char max, const char* caption) : cMenuItem(id)
{
    Caption = caption;
    Value = value;
    Min = min;
    Max = max;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", setMinMax__13cCharMenuItemii);
#ifdef SKIP_ASM
// Changes the range and clamps the current value into it.
void cCharMenuItem::setMinMax(int min, int max)
{
    Min = min;
    Max = max;

    if (Value) {
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", zeroValue__13cCharMenuItem);
#ifdef SKIP_ASM
// Resets to 0, or to Min when 0 is out of range.
void cCharMenuItem::zeroValue()
{
    if (Min <= 0) {
        *Value = 0;
    } else {
        *Value = Min;
    }
}
#endif

INCLUDE_ASM("util/menu", input__13cCharMenuItem);
#ifdef SKIP_ASM
// Left/right on the stick changes the value; holding it accelerates, and the shoulder buttons slow it
// down (both: /50, left: /20, right: /5). The fractional part is kept between frames in Fraction.
tMIR cCharMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float stick = getRight() - getLeft();
    int dir = (stick <= -0.1f || stick >= 0.1f) ? (stick < 0.0f ? -1 : 1) : 0;

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
        Fraction = dir;
    }

    if (dir != 0) {
        // The PSP build divides by the frame rate here; on PS2 it's the constant 60, which folds to 288.
        float delta = stick * 0.1f;
        delta *= AccelCount * AccelCount / 288;

        float divisor = 1.0f;
        if (getLeftShift() && getRightShift()) {
            divisor = 50.0f;
        } else if (getLeftShift()) {
            divisor = 20.0f;
        } else if (getRightShift()) {
            divisor = 5.0f;
        }
        delta /= divisor;
        Fraction += delta;

        int value = (int)EA::Math::fFloor(*Value + Fraction);
        if (value < Min) {
            value = Min;
        }
        if (value > Max) {
            value = Max;
        }
        Fraction += *Value - value;
        *Value = value;
        getMenu().onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cCharMenuItem);
#ifdef SKIP_ASM
tRect cCharMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-99999999");
}
#endif

INCLUDE_ASM("util/menu", render__13cCharMenuItemRC5tRect);
#ifdef SKIP_ASM
void cCharMenuItem::render(const tRect& rect)
{
    char text[100];

    sprintf(text, "%d", *Value);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItem);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemi);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemiPiiiPCc);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id, int* value, int mini, int maxi, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = mini;
    Max = maxi;
    AccelDir = 0;
    AccelCount = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", setMinMax__12cIntMenuItemii);
#ifdef SKIP_ASM
// Changes the range and clamps the current value into it.
void cIntMenuItem::setMinMax(int min, int max)
{
    Min = min;
    Max = max;

    if (Value) {
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", zeroValue__12cIntMenuItem);
#ifdef SKIP_ASM
// Resets to 0, or to Min when 0 is out of range.
void cIntMenuItem::zeroValue()
{
    if (Min <= 0) {
        *Value = 0;
    } else {
        *Value = Min;
    }
}
#endif

INCLUDE_ASM("util/menu", input__12cIntMenuItem);
#ifdef SKIP_ASM
// Left/right on the stick changes the value; holding it accelerates, and the shoulder buttons slow it
// down (both: /50, left: /20, right: /5). The fractional part is kept between frames in Fraction.
tMIR cIntMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float stick = getRight() - getLeft();
    int dir = (stick <= -0.1f || stick >= 0.1f) ? (stick < 0.0f ? -1 : 1) : 0;

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
        Fraction = dir;
    }

    if (dir != 0) {
        // The PSP build divides by the frame rate here; on PS2 it's the constant 60, which folds to 288.
        float delta = stick * 0.1f;
        delta *= AccelCount * AccelCount / 288;

        float divisor = 1.0f;
        if (getLeftShift() && getRightShift()) {
            divisor = 50.0f;
        } else if (getLeftShift()) {
            divisor = 20.0f;
        } else if (getRightShift()) {
            divisor = 5.0f;
        }
        delta /= divisor;
        Fraction += delta;

        int value = (int)EA::Math::fFloor(*Value + Fraction);
        if (value < Min) {
            value = Min;
        }
        if (value > Max) {
            value = Max;
        }
        Fraction += *Value - value;
        *Value = value;
        getMenu().onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cIntMenuItem);
#ifdef SKIP_ASM
tRect cIntMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-99999999");
}
#endif

INCLUDE_ASM("util/menu", render__12cIntMenuItemRC5tRect);
#ifdef SKIP_ASM
void cIntMenuItem::render(const tRect& rect)
{
    char text[100];

    sprintf(text, "%d", *Value);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cFloatMenuItem);
#ifdef SKIP_ASM
cFloatMenuItem::cFloatMenuItem() : cMenuItem(-1)
{
    ValueScale = 1.0f;
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    ValueOffset = 0;
}
#endif

INCLUDE_ASM("util/menu", __14cFloatMenuItemiPfffPCc);
#ifdef SKIP_ASM
cFloatMenuItem::cFloatMenuItem(int id, float* value, float minf, float maxf, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = minf;
    Max = maxf;
    ValueScale = 1.0f;
    AccelDir = 0;
    AccelCount = 0;
    ValueOffset = 0;
}
#endif

INCLUDE_ASM("util/menu", input__14cFloatMenuItem);
#ifdef SKIP_ASM
// Like cIntMenuItem::input, but the step is a fraction of the Min..Max range and the edit happens on the
// displayed value (Value * ValueScale + ValueOffset).
tMIR cFloatMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float stick = getRight() - getLeft();
    int dir = (stick <= -0.1f || stick >= 0.1f) ? (stick < 0.0f ? -1 : 1) : 0;

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
    }

    if (dir != 0) {
        float divisor = 1.0f;
        if (getLeftShift() && getRightShift()) {
            divisor = 50.0f;
        } else if (getLeftShift()) {
            divisor = 20.0f;
        } else if (getRightShift()) {
            divisor = 5.0f;
        }

        // The PSP build divides by the frame rate twice here (/ fps * 50 / fps / 200); at 60 fps that's this.
        float accel = AccelCount * AccelCount * 50.0f / divisor * (50.0f / (60.0f * 60.0f * 200.0f)) >? 1.0f;
        float step = 0.00005f;
        step *= accel;
        step /= divisor;

        float value = ValueScale * *Value + ValueOffset;
        value += stick * step * (Max - Min);
        if (value < Min) {
            value = Min;
        }
        if (value > Max) {
            value = Max;
        }
        *Value = (value - ValueOffset) / ValueScale;
        getMenu().onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", zeroValue__14cFloatMenuItem);
#ifdef SKIP_ASM
void cFloatMenuItem::zeroValue()
{
    if (Min <= 0.0f) {
        *Value = 0.0f;
    } else {
        *Value = Min;
    }
}
#endif

INCLUDE_ASM("util/menu", preRender__14cFloatMenuItem);
#ifdef SKIP_ASM
tRect cFloatMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_ASM("util/menu", prettyFloat__Ff);
#ifdef SKIP_ASM
// Formats value with fewer decimals the more digits it has before the point.
cBXString prettyFloat(float value)
{
    int log10 = (int)EA::Math::fFloor(EA::Math::fLog(value) / EA::Math::fLog(10.0f) + 4.3431621e-5f);
    const char* fmt;

    if (log10 < 0) {
        fmt = "%.4f";
    } else if (log10 <= 0) {
        fmt = "%.3f";
    } else if (log10 < 2) {
        fmt = "%.2f";
    } else if (log10 < 3) {
        fmt = "%.1f";
    } else if (log10 < 7) {
        fmt = "%.0f";
    } else {
        fmt = "%.3g";
    }

    cBXString ret;
    ret.printf(fmt, value);
    return ret;
}
#endif

INCLUDE_ASM("util/menu", render__14cFloatMenuItemRC5tRect);
#ifdef SKIP_ASM
void cFloatMenuItem::render(const tRect& rect)
{
    cBXString text = prettyFloat(*Value * ValueScale + ValueOffset);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cAngleMenuItemiPfffPCc);
#ifdef SKIP_ASM
cAngleMenuItem::cAngleMenuItem(int id, float* value, float min, float max, const char* caption) : cMenuItem(id)
{
    Caption = caption;
    Value = value;
    Min = min;
    Max = max;
    AccelDir = 0;
    AccelCount = 0;
}
#endif

INCLUDE_ASM("util/menu", input__14cAngleMenuItem);
#ifdef SKIP_ASM
// Left/right on the stick changes the angle by a fraction of the Min..Max range, accelerating while held.
tMIR cAngleMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float stick = getRight() - getLeft();
    int dir = (stick <= -0.1f || stick >= 0.1f) ? (stick < 0.0f ? -1 : 1) : 0;

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
    }

    if (dir != 0) {
        float accel = AccelCount * AccelCount * (50.0f * 50.0f / (60.0f * 60.0f * 200.0f)) >? 1.0f;
        float step = 0.00005f;
        step *= accel;
        *Value += stick * step * (Max - Min);
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        getMenu().onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cAngleMenuItem);
#ifdef SKIP_ASM
tRect cAngleMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_ASM("util/menu", render__14cAngleMenuItemRC5tRect);
#ifdef SKIP_ASM
// Shows the angle in degrees.
void cAngleMenuItem::render(const tRect& rect)
{
    char text[100];

    sprintf(text, "%3.2f", *Value * (180.0f / EA::Math::kPi));
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __13cTextMenuItemPCcT1);
#ifdef SKIP_ASM
cTextMenuItem::cTextMenuItem(const char* caption, const char* text) : cMenuItem(-1)
{
    Caption = caption;
    CursorPos = 0;
    strncpy(Text, text, sizeof(Text) - 1);
    Text[sizeof(Text) - 1] = 0;
}
#endif

INCLUDE_ASM("util/menu", input__13cTextMenuItem);
#ifdef SKIP_ASM
// Whether c may be typed into a cTextMenuItem: letters, '_' and '!'. No PSP counterpart (DevvyDont's inline).
static inline bool cTextMenuItem_validChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '!';
}

// Steps *c by step until it is a valid character. No PSP counterpart; retail needs the inline's pointer argument
// (&Text[CursorPos] built as index + this, then + the offset).
static inline void cTextMenuItem_stepChar(char* c, int step)
{
    do {
        *c += step;
    } while (!cTextMenuItem_validChar(*c));
}

// Left/right move the cursor, the shoulder keys cycle the character under it, and a keyboard types
// into the text. Ported from DevvyDont's matching body.
tMIR cTextMenuItem::input()
{
    tMIR result = cMenuItem::input();
    if (result == MIR_Null) {
        int length = strlen(Text);
        int positions = length + 1; // the cursor can sit one past the end
        if (positions >= 16) {
            positions = 15;
        }
        tMenuKeys key = getKey();
        if (key == kMenuKeyLeft) {
            CursorPos = (CursorPos + positions - 1) % positions;
        } else if (key == kMenuKeyRight) {
            CursorPos = (CursorPos + 1) % positions;
        } else if (key == kMenuKeyLeftShift) {
            cTextMenuItem_stepChar(&Text[CursorPos], -1);
        } else if (key == kMenuKeyRightShift) {
            cTextMenuItem_stepChar(&Text[CursorPos], 1);
        } else if (key == kMenuKeyOpt1) {
            if (length < 14) {
                for (int i = CursorPos; i < length; i++) {
                    Text[i + 1] = Text[i];
                }
                Text[CursorPos] = '_';
            }
        } else if (key == kMenuKeyOpt2) {
            if (length != 0 && CursorPos < length) {
                for (int i = CursorPos; i < length - 1; i++) {
                    Text[i] = Text[i + 1];
                }
                Text[length - 1] = 0;
            }
        } else if (key == kMenuKeySelect) {
            result = MIR_NextItem;
        } else {
            int vkey = getMenu().getMenuSys()->getVKey();
            int ascii = getMenu().getMenuSys()->getAsciiKey();
            if (vkey == 8) { // backspace
                if (length != 0 && CursorPos > 0) {
                    for (int i = CursorPos; i < length - 1; i++) {
                        Text[i] = Text[i + 1];
                    }
                    Text[length - 1] = 0;
                    CursorPos--;
                }
            } else if (cTextMenuItem_validChar(ascii)) {
                if (length < 14) {
                    for (int i = CursorPos; i < length; i++) {
                        Text[i + 1] = Text[i];
                    }
                    Text[CursorPos++] = ascii;
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cTextMenuItem);
#ifdef SKIP_ASM
// While the item has the focus and the cursor is at the end, a "_" cursor is shown.
tRect cTextMenuItem::preRender()
{
    char text[32];
    tRect rect;
    bool focused = (this == getMenu().getFocusItem());

    strcpy(text, Text);
    int length = strlen(Text);

    if (focused && CursorPos == length && CursorPos < 15) {
        strcat(text, "_");
    }

    rect = textPreRender(Caption, 0, text);
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__13cTextMenuItemRC5tRect);
#ifdef SKIP_ASM
// The item box, the caption, the text right-aligned (with a "_" cursor at the end, as preRender), and while
// focused a small quad under the character at the cursor, in the text colour.
void cTextMenuItem::render(const tRect& rect)
{
    char text[32];
    bool focused = this == Menu->getFocusItem();
    strcpy(text, Text);
    int length = strlen(Text);
    if (focused && CursorPos == length && CursorPos < 15) {
        strcat(text, "_");
    }
    Menu->drawBox(rect, focused ? kBoxSelectedColor : kBoxUnselectedColor);
    const tRGB& rgb = this == Menu->getFocusItem() ? kTextSelectedColor : kTextUnselectedColor;
    tARGB colour;
    colour.A = 1.0f;
    colour.R = rgb.R;
    colour.G = rgb.G;
    colour.B = rgb.B;
    Menu->getMenuSys()->getFont()->Color = colour;
    Menu->getMenuSys()->getFont()->setShadowOffset(t2Vector(2.0f, 2.0f));
    if (Caption != 0) {
        Menu->getMenuSys()->getFont()->text(rect.X + 16.0f, rect.Y + 6.0f - 1.0f, Caption);
    }
    float width = Menu->getMenuSys()->getFont()->textExtent(text, 0, false);
    Menu->getMenuSys()->getFont()->text(rect.X + (rect.W - width) - 16.0f, rect.Y + 6.0f - 1.0f, text);
    if (focused) {
        float left = Menu->getMenuSys()->getFont()->textExtent(text + CursorPos, 0, false);
        char* next = text + 1;
        float right = Menu->getMenuSys()->getFont()->textExtent(next + CursorPos, 0, false);
        float x1 = rect.X + (rect.W - left) - 16.0f;
        float bottom = rect.Y + rect.H - 6.0f;
        float x2 = rect.X + (rect.W - right) - 16.0f;
        float y1 = bottom - 4.0f;
        float y2 = bottom - 1.0f;
        tBxVertex vertices[4];
        float zero = 0.0f;
        float one = 1.0f;
        t4Vector position;
        position.Vector.X = x1;
        position.Vector.Y = y1;
        position.Vector.Z = zero;
        position.Vector.W = one;
        vertices[0].v = zero;
        vertices[0].u = zero;
        vertices[0].one = one;
        vertices[0].r = static_cast<int>(colour.R * 127.0f);
        vertices[0].g = static_cast<int>(colour.G * 127.0f);
        vertices[0].b = static_cast<int>(colour.B * 127.0f);
        vertices[0].a = 0x7F;
        vertices[0].p = position;
        position.Vector.X = x1;
        position.Vector.Y = y2;
        position.Vector.Z = zero;
        position.Vector.W = one;
        vertices[1] = vertices[0];
        vertices[1].p = position;
        position.Vector.X = x2;
        position.Vector.Y = y1;
        position.Vector.Z = zero;
        position.Vector.W = one;
        vertices[2] = vertices[0];
        vertices[2].p = position;
        position.Vector.X = x2;
        position.Vector.Y = y2;
        position.Vector.Z = zero;
        position.Vector.W = one;
        vertices[3] = vertices[0];
        vertices[3].p = position;
        cGraphicsMan::TheGraphicsMan->SetBlendMode(1);
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
    }
    Menu->getMenuSys()->getFont()->clearShadowOffset();
}
#endif

INCLUDE_ASM("util/menu", __14cColorMenuItemP5tARGBQ214cColorMenuItem9tCMIColor);
#ifdef SKIP_ASM
cColorMenuItem::cColorMenuItem(tARGB* color, tCMIColor adjust) : cMenuItem(-1)
{
    Color = color;
    Adjust = adjust;
}
#endif

INCLUDE_ASM("util/menu", input__14cColorMenuItem);
#ifdef SKIP_ASM
// Left/right on the stick changes the selected channel (clamped to 0..1), accelerating while held.
tMIR cColorMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float stick = getRight() - getLeft();
    int dir = (stick <= -0.1f || stick >= 0.1f) ? (stick < 0.0f ? -1 : 1) : 0;

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
    }

    if (dir != 0) {
        float step = 1.0f / 2560.0f;
        int accel = AccelCount * AccelCount / 288;  // see cIntMenuItem::input
        step *= (accel < 1) ? 1 : accel;

        float value = (*Color)[Adjust];
        value += stick * step;
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        (*Color)[Adjust] = value;
        getMenu().onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cColorMenuItem);
#ifdef SKIP_ASM
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Channel captions, indexed by tCMIColor. (The table's real name isn't known.)
static const char* const ColorNames[] = { "Alpha", "Red", "Green", "Blue" };

// Wide enough for the longest caption, the value and the colour swatch.
tRect cColorMenuItem::preRender()
{
    tRect rect;
    char text[64];

    sprintf(text, "%.3f   999", (*Color)[Adjust]);
    rect.X = rect.Y = 0.0f;
    rect.H = getFont().getMaxCharHeight() + 12.0f;
    rect.W = MAX(MAX(getFont().textExtent(ColorNames[0], 0, false), getFont().textExtent(ColorNames[1], 0, false)),
                 getFont().textExtent(ColorNames[2], 0, false));
    rect.W = rect.W + getFont().textExtent(text, 0, false) + 144.0f;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__14cColorMenuItemRC5tRect);
#ifdef SKIP_ASM
// The channel name, its value (as a fraction and as 0-255) and a bar shading the channel from 0 to 1 with the
// other channels kept, plus a triangle marking the current value above the bar.
void cColorMenuItem::render(const tRect& rect)
{
    Menu->drawBox(rect, this == Menu->getFocusItem());
    float barX = rect.X + rect.W - 16.0f - 80.0f;
    float valueX = barX - 16.0f;
    const tRGB& rgb = this == Menu->getFocusItem() ? kTextSelectedColor : kTextUnselectedColor;
    tARGB colour;
    colour.A = 1.0f;
    colour.R = rgb.R;
    colour.G = rgb.G;
    colour.B = rgb.B;
    Menu->getMenuSys()->getFont()->Color = colour;
    Menu->getMenuSys()->getFont()->setShadowOffset(t2Vector(2.0f, 2.0f));
    Menu->getMenuSys()->getFont()->text(rect.X + 16.0f, rect.Y + 6.0f - 1.0f, ColorNames[Adjust]);
    char text[16];
    sprintf(text, "%.3f  %03d", (*Color)[Adjust], static_cast<int>((*Color)[Adjust] * 255.99f));
    cFont* font = Menu->getMenuSys()->getFont();
    float width = font->textExtent(text, 0, false);
    font->text(valueX - width, rect.Y + 6.0f - 1.0f, text);

    tARGB from = *Color;
    tARGB to = *Color;
    from[Adjust] = 0.0f;
    to[Adjust] = 1.0f;
    tRect bar;
    bar.X = barX;
    bar.Y = rect.Y + rect.H - 6.0f - 10.0f;
    bar.W = 80.0f;
    bar.H = 10.0f;
    tBxVertex vertices[4];
    float zero = 0.0f;
    float one = 1.0f;
    t4Vector position;
    vertices[0].r = static_cast<int>(from.R * 128.0f);
    vertices[0].g = static_cast<int>(from.G * 128.0f);
    vertices[0].b = static_cast<int>(from.B * 128.0f);
    vertices[0].a = 0x80;
    vertices[0].v = zero;
    vertices[0].u = zero;
    vertices[0].one = one;
    position.Vector.X = bar.X;
    position.Vector.Y = bar.Y;
    position.Vector.Z = zero;
    position.Vector.W = one;
    vertices[0].p = position;
    vertices[1].r = static_cast<int>(from.R * 128.0f);
    vertices[1].g = static_cast<int>(from.G * 128.0f);
    vertices[1].b = static_cast<int>(from.B * 128.0f);
    vertices[1].a = 0x80;
    vertices[1].v = zero;
    vertices[1].u = zero;
    vertices[1].one = one;
    position.Vector.X = bar.X;
    position.Vector.Y = bar.Y + bar.H;
    position.Vector.Z = zero;
    position.Vector.W = one;
    vertices[1].p = position;
    vertices[2].r = static_cast<int>(to.R * 128.0f);
    vertices[2].g = static_cast<int>(to.G * 128.0f);
    vertices[2].b = static_cast<int>(to.B * 128.0f);
    vertices[2].a = 0x80;
    vertices[2].v = zero;
    vertices[2].u = zero;
    vertices[2].one = one;
    position.Vector.X = bar.X + bar.W;
    position.Vector.Y = bar.Y;
    position.Vector.Z = zero;
    position.Vector.W = one;
    vertices[2].p = position;
    vertices[3].r = static_cast<int>(to.R * 128.0f);
    vertices[3].g = static_cast<int>(to.G * 128.0f);
    vertices[3].b = static_cast<int>(to.B * 128.0f);
    vertices[3].a = 0x80;
    vertices[3].v = zero;
    vertices[3].u = zero;
    vertices[3].one = one;
    position.Vector.X = bar.X + bar.W;
    position.Vector.Y = bar.Y + bar.H;
    position.Vector.Z = zero;
    position.Vector.W = one;
    vertices[3].p = position;
    if (Color->A != 1.0f) {
        cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
    } else {
        cGraphicsMan::TheGraphicsMan->SetBlendMode(1);
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);

    float marker = bar.X + bar.W * (*Color)[Adjust];
    vertices[0].r = static_cast<int>(colour.R * 128.0f);
    vertices[0].g = static_cast<int>(colour.G * 128.0f);
    vertices[0].b = static_cast<int>(colour.B * 128.0f);
    position.Vector.X = marker - 5.0f;
    position.Vector.Y = bar.Y - 7.0f;
    position.Vector.Z = 0.0f;
    position.Vector.W = 1.0f;
    vertices[0].p = position;
    vertices[1].r = static_cast<int>(colour.R * 128.0f);
    vertices[1].g = static_cast<int>(colour.G * 128.0f);
    vertices[1].b = static_cast<int>(colour.B * 128.0f);
    position.Vector.X = marker;
    position.Vector.Y = bar.Y - 2.0f;
    position.Vector.Z = 0.0f;
    position.Vector.W = 1.0f;
    vertices[1].p = position;
    vertices[2].r = static_cast<int>(colour.R * 128.0f);
    vertices[2].g = static_cast<int>(colour.G * 128.0f);
    vertices[2].b = static_cast<int>(colour.B * 128.0f);
    position.Vector.X = marker + 5.0f;
    position.Vector.Y = bar.Y - 7.0f;
    position.Vector.Z = 0.0f;
    position.Vector.W = 1.0f;
    vertices[2].p = position;
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(3, vertices, 0);
}
#endif

INCLUDE_ASM("util/menu", onCommand__19cExpandMenuItemMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItemMenu::onCommand(cMenuItem* item, int arg)
{
    return Item->onCommand(item, arg);
}
#endif

INCLUDE_ASM("util/menu", onChange__19cExpandMenuItemMenuP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItemMenu::onChange(cMenuItem* item)
{
    Item->onChange(item);
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem() : cMenuItem(-1), Title(0)
{
    ExpandMenu.Item = this;
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItemiP9cMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem(int id, cMenuItem* title) : cMenuItem(id), Title(title)
{
    ExpandMenu.Item = this;
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", zeroValue__15cExpandMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::zeroValue()
{
    ExpandMenu.getFocusItem()->zeroValue();
}
#endif

INCLUDE_ASM("util/menu", addItem__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::addItem(cMenuItem* p, int pos)
{
    ExpandMenu.addItem(p, pos);
}
#endif

INCLUDE_ASM("util/menu", remItem__15cExpandMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::remItem(int index)
{
    ExpandMenu.remItem(index);
}
#endif

INCLUDE_ASM("util/menu", remAllItems__15cExpandMenuItem);
#ifdef SKIP_ASM
// Removes the children, keeping the title line.
void cExpandMenuItem::remAllItems()
{
    ExpandMenu.remAllItems();
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", setTitle__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
// Replaces the title line (always the first child).
void cExpandMenuItem::setTitle(cMenuItem* title)
{
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i] == Title) {
            ExpandMenu.remItem(i);
            break;
        }
    }
    Title = title;
    addItem(title, 0);
}
#endif

INCLUDE_ASM("util/menu", input__15cExpandMenuItem);
#ifdef SKIP_ASM
// Passes input to the focused item of the expanded list. Moving past either end of the list hands the
// move back to the parent menu (the focus inside the list stays where it was).
tMIR cExpandMenuItem::input()
{
    ExpandMenu.checkFocus();
    int oldFocus = ExpandMenu.FocusItem;
    tMIR mir = ExpandMenu.Items[oldFocus]->input();

    if (isLocked()) {
        return mir;
    }

    switch (mir) {
    case MIR_NextItem:
        ExpandMenu.nextFocus();
        if (oldFocus < ExpandMenu.FocusItem) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_NextItem;

    case MIR_PrevItem:
        ExpandMenu.prevFocus();
        if (ExpandMenu.FocusItem < oldFocus) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_PrevItem;
    }
    return mir;
}
#endif

INCLUDE_ASM("util/menu", onCommand__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItem::onCommand(cMenuItem* item, int arg)
{
    return Menu->onCommand(item, arg);
}
#endif

INCLUDE_ASM("util/menu", onChange__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::onChange(cMenuItem* item)
{
    Menu->onChange(this);
}
#endif

INCLUDE_ASM("util/menu", preRender__15cExpandMenuItem);
#ifdef SKIP_ASM
// Measures the child items: the height adds up all of them while this item has the focus and only the title
// otherwise; the width is the widest, with the other children indented by 20.
tRect cExpandMenuItem::preRender()
{
    tRect total;
    total.X = total.Y = total.W = total.H = 0.0f;
    ExpandMenu.MenuSys = getMenu().getMenuSys();

    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            ItemRect[i] = ExpandMenu.Items[i]->preRender();
            if (this == getMenu().getFocusItem() || ExpandMenu.Items[i] == Title) {
                total.H += ItemRect[i].H;
            }
            float width = ItemRect[i].W;
            if (ExpandMenu.Items[i] != Title) {
                width += 20.0f;
            }
            if (total.W < width) {
                total.W = width;
            }
        } else {
            ItemRect[i] = tRect(0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
    return total;
}
#endif

INCLUDE_ASM("util/menu", render__15cExpandMenuItemRC5tRect);
#ifdef SKIP_ASM
// Stacks the lines of the list: the title always, and all of them (indented) while the item has the focus.
void cExpandMenuItem::render(const tRect& irect)
{
    tRect rect = irect;
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            if (this == getMenu().getFocusItem() || ExpandMenu.Items[i] == Title) {
                int indent = ExpandMenu.Items[i] == Title ? 0 : 20;
                ItemRect[i].X = rect.X + indent;
                ItemRect[i].Y = rect.Y;
                ItemRect[i].W = rect.W - indent;
                ExpandMenu.Items[i]->render(ItemRect[i]);
                rect.Y += ItemRect[i].H;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/menu", gainFocus__15cExpandMenuItem12tMIGainFocus);
#ifdef SKIP_ASM
// Entering from above focuses the first item of the list, from below the last.
void cExpandMenuItem::gainFocus(tMIGainFocus whence)
{
    cMenuItem::gainFocus(whence);

    switch (whence) {
    case MIGF_FromAbove:
        ExpandMenu.setFocus(0);
        break;
    case MIGF_FromBelow:
        ExpandMenu.setFocus(-1);
        break;
    }
    ExpandMenu.onGainFocus(Menu->MenuSys);
}
#endif

INCLUDE_ASM("util/menu", loseFocus__15cExpandMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::loseFocus()
{
    cMenuItem::loseFocus();
    ExpandMenu.onLoseFocus();
}
#endif

INCLUDE_ASM("util/menu", __17cRGBTitleMenuItemPCcP5tARGB);
#ifdef SKIP_ASM
cRGBTitleMenuItem::cRGBTitleMenuItem(const char* cap, tARGB* c) : cMenuItem(-1)
{
    Color = c;
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
int cRGBTitleMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
// The caption plus room for the colour swatch: 36 wider and at least 29 high.
tRect cRGBTitleMenuItem::preRender()
{
    tRect r = textPreRender(Caption, 0, 0);
    r.W += 36.0f;
    r.H = r.H >? 29.0f;
    return r;
}
#endif

INCLUDE_ASM("util/menu", render__17cRGBTitleMenuItemRC5tRect);
#ifdef SKIP_ASM
// The caption, then a 20x17 swatch of the colour at the right edge (opaque colours drawn without blending).
void cRGBTitleMenuItem::render(const tRect& rect)
{
    textRender(rect, Caption, 0, 0);
    tBxVertex vertices[4];
    tRect box;
    box.set(rect.X + rect.W - 16.0f - 20.0f, rect.Y + 6.0f + 2.0f, 20.0f, 17.0f);
    vertices[0].r = static_cast<int>(Color->R * 128.0f);
    vertices[0].g = static_cast<int>(Color->G * 128.0f);
    vertices[0].b = static_cast<int>(Color->B * 128.0f);
    vertices[0].a = static_cast<int>(Color->A * 128.0f);
    vertices[0].u = vertices[0].v = 0.0f;
    vertices[0].one = 1.0f;
    vertices[0].p = t4Vector(box.X, box.Y, 0.0f, 1.0f);
    vertices[1].r = static_cast<int>(Color->R * 128.0f);
    vertices[1].g = static_cast<int>(Color->G * 128.0f);
    vertices[1].b = static_cast<int>(Color->B * 128.0f);
    vertices[1].a = static_cast<int>(Color->A * 128.0f);
    vertices[1].u = vertices[1].v = 0.0f;
    vertices[1].one = 1.0f;
    vertices[1].p = t4Vector(box.X, box.Y + box.H, 0.0f, 1.0f);
    vertices[2].r = static_cast<int>(Color->R * 128.0f);
    vertices[2].g = static_cast<int>(Color->G * 128.0f);
    vertices[2].b = static_cast<int>(Color->B * 128.0f);
    vertices[2].a = static_cast<int>(Color->A * 128.0f);
    vertices[2].u = vertices[2].v = 0.0f;
    vertices[2].one = 1.0f;
    vertices[2].p = t4Vector(box.X + box.W, box.Y, 0.0f, 1.0f);
    vertices[3].r = static_cast<int>(Color->R * 128.0f);
    vertices[3].g = static_cast<int>(Color->G * 128.0f);
    vertices[3].b = static_cast<int>(Color->B * 128.0f);
    vertices[3].a = static_cast<int>(Color->A * 128.0f);
    vertices[3].u = vertices[3].v = 0.0f;
    vertices[3].one = 1.0f;
    vertices[3].p = t4Vector(box.X + box.W, box.Y + box.H, 0.0f, 1.0f);
    if (Color->A != 1.0f) {
        cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
    } else {
        cGraphicsMan::TheGraphicsMan->SetBlendMode(1);
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
}
#endif

INCLUDE_ASM("util/menu", __13cARGBMenuItemiPCcP5tARGB);
#ifdef SKIP_ASM
cARGBMenuItem::cARGBMenuItem(int id, const char* caption, tARGB* color)
    : cExpandMenuItem(id, &Title), Color(color), Alpha(color, cColorMenuItem::CMI_Alpha),
      Red(color, cColorMenuItem::CMI_Red), Green(color, cColorMenuItem::CMI_Green),
      Blue(color, cColorMenuItem::CMI_Blue), Title(caption, color)
{
    addItem(&Alpha, -1);
    addItem(&Red, -1);
    addItem(&Green, -1);
    addItem(&Blue, -1);
}
#endif

INCLUDE_ASM("util/menu", input__13cARGBMenuItem);
#ifdef SKIP_ASM
tMIR cARGBMenuItem::input()
{
    return cExpandMenuItem::input();
}
#endif

INCLUDE_ASM("util/menu", __20cVectorTitleMenuItemPCcP8t3Vector);
#ifdef SKIP_ASM
cVectorTitleMenuItem::cVectorTitleMenuItem(const char* cap, t3Vector* v) : cMenuItem(-1)
{
    Vector = v;
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__20cVectorTitleMenuItem);
#ifdef SKIP_ASM
int cVectorTitleMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__20cVectorTitleMenuItem);
#ifdef SKIP_ASM
tRect cVectorTitleMenuItem::preRender()
{
    char text[128];

    sprintf(text, "%.2f, %.2f, %.2f", Vector->Vector.X, Vector->Vector.Y, Vector->Vector.Z);
    return textPreRender(Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", render__20cVectorTitleMenuItemRC5tRect);
#ifdef SKIP_ASM
void cVectorTitleMenuItem::render(const tRect& rect)
{
    char text[128];

    sprintf(text, "%.2f, %.2f, %.2f", Vector->Vector.X, Vector->Vector.Y, Vector->Vector.Z);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __15cVectorMenuItemiP8t3VectorffPCc);
#ifdef SKIP_ASM
cVectorMenuItem::cVectorMenuItem(int id, t3Vector* vector, float min, float max, const char* caption)
    : cExpandMenuItem(id, &Title), Vector(vector), X(0, &vector->Vector.X, min, max, "X"), Y(1, &vector->Vector.Y, min, max, "Y"),
      Z(2, &vector->Vector.Z, min, max, "Z"), Title(caption, vector)
{
    addItem(&X, -1);
    addItem(&Y, -1);
    addItem(&Z, -1);
    Normalize = false;
}
#endif

INCLUDE_ASM("util/menu", input__15cVectorMenuItem);
#ifdef SKIP_ASM
// Normalizes the vector after an edit when Normalize is set.
tMIR cVectorMenuItem::input()
{
    tMIR result = cExpandMenuItem::input();
    if (Normalize) {
        t3Vector unit = !t3Vector(X.getValue(), Y.getValue(), Z.getValue());
        X.setValue(unit.Vector.X);
        Y.setValue(unit.Vector.Y);
        Z.setValue(unit.Vector.Z);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", __14cGraphMenuItemiiiiP8t2VectorRC8t2VectorT6);
#ifdef SKIP_ASM
cGraphMenuItem::cGraphMenuItem(int numPoints, int lockedX, int lockedY, int order,
                                             t2Vector* points, const t2Vector& min, const t2Vector& max)
    : cMenuItem(-1)
{
    NumPoints = numPoints;
    Points = points;
    LockedX = lockedX;
    LockedY = lockedY;
    Order = order;
    Min = min;
    Max = max;
    Caption = "Hello there!";
    CurrentPoint = 0;
    Editing = 0;
}
#endif

INCLUDE_ASM("util/menu", gainFocus__14cGraphMenuItem12tMIGainFocus);
#ifdef SKIP_ASM
void cGraphMenuItem::gainFocus(tMIGainFocus from)
{
    cMenuItem::gainFocus(from);
    Editing = 0;
}
#endif

INCLUDE_ASM("util/menu", input__14cGraphMenuItem);
#ifdef SKIP_ASM
// Select toggles editing. While editing, the shoulder keys pick a point and the stick moves it.
tMIR cGraphMenuItem::input()
{
    tMIR result = MIR_Null;

    if (!isLocked()) {
    bool changed = false;

    if (getKey() == kMenuKeySelect) {
        Editing ^= 1;
    }

    if (Editing) {
        if (getKey() == kMenuKeyBack) {
            Editing = 0;
        } else if (getKey() == kMenuKeyCancel) {
            Editing = 0;
        } else if (Editing) {
            if (getKey() == kMenuKeyLeftShift) {
                if (CurrentPoint > 0) {
                    CurrentPoint--;
                    changed = true;
                }
            } else if (getKey() == kMenuKeyRightShift) {
                if (CurrentPoint < NumPoints - 1) {
                    CurrentPoint++;
                    changed = true;
                }
            }

            // The closest two points may get sideways.
            float minGap = (Max.Vector.X - Min.Vector.X) / (NumPoints * 2 >? 50);

            float stick = getUp() - getDown();
            if (stick != 0.0f) {
                int pointBit = 1 << CurrentPoint;
                if (!(LockedY & pointBit)) {
                    Points[CurrentPoint].Vector.Y += stick * (Max.Vector.Y - Min.Vector.Y) * (1.0f / 120.0f);
                    changed = true;
                    if (Points[CurrentPoint].Vector.Y > Max.Vector.Y) {
                        Points[CurrentPoint].Vector.Y = Max.Vector.Y;
                    }
                    if (Points[CurrentPoint].Vector.Y < Min.Vector.Y) {
                        Points[CurrentPoint].Vector.Y = Min.Vector.Y;
                    }
                    if (CurrentPoint < NumPoints - 1) {
                        if (Order > 0 && Points[CurrentPoint + 1].Vector.Y < Points[CurrentPoint].Vector.Y) {
                            Points[CurrentPoint].Vector.Y = Points[CurrentPoint + 1].Vector.Y;
                        } else if (Order < 0 && Points[CurrentPoint].Vector.Y < Points[CurrentPoint + 1].Vector.Y) {
                            Points[CurrentPoint].Vector.Y = Points[CurrentPoint + 1].Vector.Y;
                        }
                    }
                    if (CurrentPoint > 0) {
                        if (Order > 0 && Points[CurrentPoint].Vector.Y < Points[CurrentPoint - 1].Vector.Y) {
                            Points[CurrentPoint].Vector.Y = Points[CurrentPoint - 1].Vector.Y;
                        } else if (Order < 0 && Points[CurrentPoint - 1].Vector.Y < Points[CurrentPoint].Vector.Y) {
                            Points[CurrentPoint].Vector.Y = Points[CurrentPoint - 1].Vector.Y;
                        }
                    }
                }
            }

            stick = getRight() - getLeft();
            if (stick != 0.0f) {
                int pointBit = 1 << CurrentPoint;
                if (!(LockedX & pointBit)) {
                    Points[CurrentPoint].Vector.X += stick * (Max.Vector.X - Min.Vector.X) * (1.0f / 120.0f);
                    changed = true;
                    if (Points[CurrentPoint].Vector.X > Max.Vector.X) {
                        Points[CurrentPoint].Vector.X = Max.Vector.X;
                    }
                    if (Points[CurrentPoint].Vector.X < Min.Vector.X) {
                        Points[CurrentPoint].Vector.X = Min.Vector.X;
                    }
                    if (CurrentPoint < NumPoints - 1) {
                        float limit = Points[CurrentPoint + 1].Vector.X - minGap;
                        if (limit < Points[CurrentPoint].Vector.X) {
                            Points[CurrentPoint].Vector.X = limit;
                        }
                    }
                    if (CurrentPoint > 0) {
                        float limit = Points[CurrentPoint - 1].Vector.X + minGap;
                        if (Points[CurrentPoint].Vector.X < limit) {
                            Points[CurrentPoint].Vector.X = limit;
                        }
                    }
                }
            }
        } else {
            result = cMenuItem::input();
        }
    } else {
        result = cMenuItem::input();
    }

    if (changed) {
        getMenu().onChange(this);
    }
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cGraphMenuItem);
#ifdef SKIP_ASM
// The box is taller while the graph is being edited.
tRect cGraphMenuItem::preRender()
{
    bool editing = this == getMenu().getFocusItem() && Editing;
    int graphHeight = editing ? 80 : 20;
    int graphWidth = 100;
    float lineHeight = getFont().getMaxCharHeight();

    float width = getFont().textExtent(Caption, 0, false);
    float sampleWidth = getFont().textExtent("9.999,9.999", 0, false);
    if (width < sampleWidth) {
        width = sampleWidth;
    }

    tRect rect;
    rect.X = rect.Y = 0.0f;
    if (editing) {
        float textHeight = lineHeight * 2.0f + 6.0f;
        float boxHeight;
        if (textHeight < graphHeight) {
            boxHeight = graphHeight + 24.0f;
        } else {
            boxHeight = textHeight + 24.0f;
        }
        rect.H = boxHeight;
    } else {
        rect.H = getFont().getMaxCharHeight() + 12.0f;
    }
    rect.W = graphWidth + width + 64.0f;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__14cGraphMenuItemRC5tRect);
#ifdef SKIP_ASM
// Graph colours: the plot box, the curve and the edit marker (PSP names). Not const: util/all_in_one_util.cpp
// defines them as plain globals built by the static initialiser.
extern tARGB kGraphBackColor;
extern tARGB kGraphLineColor;
extern tARGB kGraphCursorColor;

// A graph point's screen x and y. The curve reads its points through these; each call takes its own copy of
// the point's address, as retail does.
static inline float graphX(const t2Vector& p, float scale, float offset)
{
    return p.Vector.X * scale + offset;
}

static inline float graphY(const t2Vector& p, float scale, float offset)
{
    return p.Vector.Y * scale + offset;
}

// Sets the first n vertices' colour (file-local helper; retail reloads the colour after the draw layer store).
static inline void setGraphColour(tBxVertex* vertices, int n, const tARGB& colour)
{
    for (int i = 0; i < n; i++) {
        vertices[i].a = static_cast<int>(colour.A * 128.0f);
        vertices[i].r = static_cast<int>(colour.R * 128.0f);
        vertices[i].g = static_cast<int>(colour.G * 128.0f);
        vertices[i].b = static_cast<int>(colour.B * 128.0f);
    }
}

// The box and caption, the edited point's "x,y" one line lower while editing, and a 100-wide plot at the right:
// a filled box, the y = 0 line when the range spans it, the curve through the points and, while editing, a
// 5x5 marker on the current point. Each layer is drawn one draw layer higher; the layer is restored at the end.
void cGraphMenuItem::render(const tRect& rect)
{
    bool focused = this == Menu->getFocusItem();
    Menu->drawBox(rect, focused);
    float lineHeight = Menu->getMenuSys()->getFont()->getMaxCharHeight();
    const tRGB& rgb = this == Menu->getFocusItem() ? kTextSelectedColor : kTextUnselectedColor;
    tARGB colour;
    colour.A = 1.0f;
    colour.R = rgb.R;
    colour.G = rgb.G;
    colour.B = rgb.B;
    Menu->getMenuSys()->getFont()->Color = colour;
    Menu->getMenuSys()->getFont()->setShadowOffset(t2Vector(2.0f, 2.0f));
    Menu->getMenuSys()->getFont()->text(rect.X + 16.0f, rect.Y + 6.0f - 1.0f, Caption);
    if (Editing && focused) {
        cBXString text = prettyFloat(Points[CurrentPoint].Vector.X) + "," + prettyFloat(Points[CurrentPoint].Vector.Y);
        Menu->getMenuSys()->getFont()->text(rect.X + 32.0f, rect.Y + 12.0f - 1.0f + lineHeight, text);
    }
    float height;
    if (focused && Editing) {
        height = rect.H - 24.0f;
    } else {
        height = rect.H - 12.0f;
    }
    tRect graph;
    graph.W = 100.0f;
    graph.H = height;
    graph.Y = rect.Y + (rect.H - height) * 0.5f;
    graph.X = rect.X + rect.W - 16.0f - graph.W;
    int layer = cGraphicsMan::TheGraphicsMan->CurrentDrawState()->getDrawLayer();
    tBxVertex vertices[4];
    int i;
    for (i = 0; i < 4; i++) {
        vertices[i].a = static_cast<int>(kGraphBackColor.A * 128.0f);
        vertices[i].r = static_cast<int>(kGraphBackColor.R * 128.0f);
        vertices[i].g = static_cast<int>(kGraphBackColor.G * 128.0f);
        vertices[i].b = static_cast<int>(kGraphBackColor.B * 128.0f);
        vertices[i].one = 1.0f;
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    {
        tRect uv;
        uv.X = 0.0f;
        uv.Y = 0.0f;
        uv.W = 1.0f;
        uv.H = 1.0f;
        drawRect(vertices, graph, uv);
    }
    float scaleX = graph.W / (Max.Vector.X - Min.Vector.X);
    float scaleY = graph.H / (Min.Vector.Y - Max.Vector.Y);
    float offsetX = graph.X - Min.Vector.X * scaleX;
    float offsetY = graph.Y - Max.Vector.Y * scaleY;
    if ((Min.Vector.Y >= 0.0f) != (Max.Vector.Y > 0.0f)) {
        cGraphicsMan::TheGraphicsMan->SetDrawLayer((layer + 1) <? 31);
        setGraphColour(vertices, 2, kBoxSelectedColor);
        t4Vector position;
        position.Vector.X = graph.X;
        position.Vector.Y = offsetY;
        position.Vector.Z = 0.0f;
        position.Vector.W = 1.0f;
        vertices[0].p = position;
        position.Vector.X = graph.X + graph.W;
        position.Vector.Y = offsetY;
        position.Vector.Z = 0.0f;
        position.Vector.W = 1.0f;
        vertices[1].p = position;
        GrMan->RenderLineStrip(2, vertices, 0);
    }
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((layer + 2) <? 31);
    // Written out (not setGraphColour): through the helper, %hi(kGraphLineColor) is hoisted to the plot-box
    // setup and kept in s7 (an extra saved register, frame 0x10 bigger).
    for (i = 0; i < 2; i++) {
        vertices[i].a = static_cast<int>(kGraphLineColor.A * 128.0f);
        vertices[i].r = static_cast<int>(kGraphLineColor.R * 128.0f);
        vertices[i].g = static_cast<int>(kGraphLineColor.G * 128.0f);
        vertices[i].b = static_cast<int>(kGraphLineColor.B * 128.0f);
    }
    for (i = 1; i < NumPoints; i++) {
        float x0 = graphX(Points[i - 1], scaleX, offsetX);
        float y0 = graphY(Points[i - 1], scaleY, offsetY);
        float x1 = graphX(Points[i], scaleX, offsetX);
        float y1 = graphY(Points[i], scaleY, offsetY);
        t4Vector position;
        position.Vector.X = x0;
        position.Vector.Y = y0;
        position.Vector.Z = 0.0f;
        position.Vector.W = 1.0f;
        vertices[0].p = position;
        position.Vector.X = x1;
        position.Vector.Y = y1;
        position.Vector.Z = 0.0f;
        position.Vector.W = 1.0f;
        vertices[1].p = position;
        GrMan->RenderLineStrip(2, vertices, 0);
    }
    if (Editing) {
        cGraphicsMan::TheGraphicsMan->SetDrawLayer((layer + 3) <? 31);
        setGraphColour(vertices, 4, kGraphCursorColor);
        tRect marker;
        float x = Points[CurrentPoint].Vector.X * scaleX + offsetX;
        float y = Points[CurrentPoint].Vector.Y * scaleY + offsetY;
        marker.X = x - 2.0f;
        marker.Y = y - 2.0f;
        marker.W = 5.0f;
        marker.H = 5.0f;
        tRect markerUv;
        markerUv.X = 0.0f;
        markerUv.Y = 0.0f;
        markerUv.W = 1.0f;
        markerUv.H = 1.0f;
        drawRect(vertices, marker, markerUv);
    }
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenu);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu() : Error(0), Space(10), Ok(0)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenuPCcT1);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu(const char* error, const char* ok) : Error(error), Space(30), Ok(ok)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_RODATA("util/menu", D_004866B8);

INCLUDE_RODATA("util/menu", D_004866C8);

INCLUDE_RODATA("util/menu", D_004866E0);

INCLUDE_RODATA("util/menu", D_004866F0);

INCLUDE_RODATA("util/menu", D_00486700);

INCLUDE_RODATA("util/menu", D_00486710);

INCLUDE_RODATA("util/menu", D_00486720);

INCLUDE_RODATA("util/menu", D_00486738);

INCLUDE_RODATA("util/menu", D_00486748);

INCLUDE_RODATA("util/menu", D_00486758);

INCLUDE_RODATA("util/menu", D_00486768);

INCLUDE_RODATA("util/menu", D_00486778);

INCLUDE_RODATA("util/menu", D_00486788);

INCLUDE_RODATA("util/menu", D_00486798);

INCLUDE_RODATA("util/menu", _vt$10cErrorMenu);

INCLUDE_RODATA("util/menu", D_00486808);

INCLUDE_RODATA("util/menu", _vt$15cVectorMenuItem);

INCLUDE_RODATA("util/menu", _vt$20cVectorTitleMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cARGBMenuItem);

INCLUDE_RODATA("util/menu", _vt$17cRGBTitleMenuItem);

INCLUDE_RODATA("util/menu", D_004869B8);

INCLUDE_RODATA("util/menu", D_00486A18);

INCLUDE_RODATA("util/menu", _vt$14cColorMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cTextMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cAngleMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cFloatMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cIntMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cCharMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cSpaceMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cNullMenuItem);

INCLUDE_RODATA("util/menu", _vt$17cCallbackMenuItem);

INCLUDE_RODATA("util/menu", _vt$16cCommandMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cPopMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cSubMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cEnumMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cBoolMenuItem);

INCLUDE_RODATA("util/menu", _vt$5cMenu);

INCLUDE_RODATA("util/menu", _vt$9cMenuItem);

INCLUDE_RODATA("util/menu", _vt$11cPS2MemCard);

INCLUDE_RODATA("util/menu", _vt$8cMemCard);

INCLUDE_RODATA("util/menu", kSaveFileSizes);

INCLUDE_RODATA("util/menu", D_00487460);

INCLUDE_RODATA("util/menu", D_00487470);

