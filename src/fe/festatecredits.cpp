#include "common.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"
#include <stdio.h>
#include "fe/festatecredits.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiicon.h"
#include "ui/uimenu.h"
#include "ui/uitextscroll.h"
#include "bx/hashname.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("fe/festatecredits", __17cFEOptionsCreditsP9cUIEngine);
#ifdef SKIP_ASM
cFEOptionsCredits::cFEOptionsCredits(cUIEngine* engine) : cFEState(engine)
{
    mPixelOffset = -100;
    mPixelDelta = 1;
    setHashName(0x24);
    mpDolbyIcon = 0;
    mpTextScroll = 0;
    mpWidget = 0;
}
#endif

INCLUDE_ASM("fe/festatecredits", _$_17cFEOptionsCredits);
#ifdef SKIP_ASM
cFEOptionsCredits::~cFEOptionsCredits()
{
}
#endif

INCLUDE_ASM("fe/festatecredits", onCreateScreen__15cFEStateCredits);
#ifdef SKIP_ASM
void cFEStateCredits::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("26credits"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
    if (menu) {
        menu->mDisableDirSound = 1;
    }
    mpDolbyIcon = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0000")));
    if (mpDolbyIcon) {
        mpDolbyIcon->setVisible(false);
    }
    mpDolbyIcon = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0001")));
    if (mpDolbyIcon) {
        mpDolbyIcon->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatecredits", onGainFocus__15cFEStateCreditsP8cUIState);
#ifdef SKIP_ASM
void cFEStateCredits::onGainFocus(cUIState* state)
{
    t3Vector size;
    char name[32];
    int i;

    mpTextScroll = static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("TextScroll")));
    if (mpTextScroll) {
        mpTextScroll->getSize(size);
        size.Vector.X = 600.0f;
        mpTextScroll->setSize(size);
        mpTextScroll->setVisible(false);

        for (i = 0; i < 7; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS006a"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS006b"));
        for (i = 7; i < 47; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        for (i = 49; i < 75; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS074a"));
        for (i = 75; i < 81; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS087"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS088"));
        for (i = 90; i < 146; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS147"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS148"));
        sprintf(name, "kT_CREDITS%03d", 150);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 151);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 152);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 153);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        for (i = 154; i < 168; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
    }
    cFEState::onGainFocus(state);
}
#endif

INCLUDE_RODATA("fe/festatecredits", D_0045DB80);

INCLUDE_RODATA("fe/festatecredits", D_0045DB90);

INCLUDE_RODATA("fe/festatecredits", D_0045DBA0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBB0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBC0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBD0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBE0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBF0);

INCLUDE_RODATA("fe/festatecredits", D_0045DC00);

INCLUDE_RODATA("fe/festatecredits", D_0045DC10);

INCLUDE_RODATA("fe/festatecredits", D_0045DC20);

INCLUDE_RODATA("fe/festatecredits", D_0045DC30);

INCLUDE_RODATA("fe/festatecredits", D_0045DC40);

INCLUDE_ASM("fe/festatecredits", onRender2D__17cFEOptionsCredits);
#ifdef SKIP_ASM
// Draws the visible credits lines centred, scrolled by mPixelOffset. A "~" line shows the icon, a "^" line is drawn
// white at the scroll's scale, the rest in its colour slightly smaller. The scroll position wraps at either end.
void cFEOptionsCredits::onRender2D()
{
    if (mpTextScroll) {
        t3Vector pos = mpTextScroll->mPosition;
        t3Vector scale = mpTextScroll->mScale;
        t3Vector size;
        mpTextScroll->getSize(size);
        cFont* font = mpTextScroll->getFont();
        if (font) {
            float charHeight = font->getMaxCharHeight();
            float lineScale = scale.Vector.Y;
            float areaHeight = size.Vector.Y;
            tARGB headerColour(1.0f, 1.0f, 1.0f, 1.0f);
            tARGB colour = mpTextScroll->mColour;
            bool iconShown = false;
            cGraphicsMan::TheGraphicsMan->SetDrawLayer(21);
            char lineHeight = static_cast<int>(lineScale * charHeight) + 3;
            int firstLine = mPixelOffset / lineHeight;
            int offset = mPixelOffset % lineHeight;
            char numLines = static_cast<int>(areaHeight / lineHeight);
            if (offset < 0) {
                offset = -mPixelOffset % lineHeight;
            }
            for (int i = 0; i < numLines; i++) {
                unsigned short* string = mpTextScroll->getStringByIndex(i + firstLine);
                if (string) {
                    while (*string == ' ') {
                        string++;
                    }
                    t3Vector linePos = pos;
                    if (mPixelOffset > 0) {
                        linePos.Vector.Y -= offset;
                    } else {
                        linePos.Vector.Y += offset;
                    }
                    if (*string == '~' && mpDolbyIcon) {
                        t3Vector iconSize;
                        mpDolbyIcon->getSize(iconSize);
                        iconShown = true;
                        linePos.Vector.X = (640.0f - iconSize.Vector.X) * 0.5f;
                        mpDolbyIcon->setPosition(linePos);
                        mpDolbyIcon->setVisible(true);
                    } else {
                        t2Vector textScale(scale.Vector.X, scale.Vector.Y);
                        if (*string == '^') {
                            font->setColor(headerColour);
                            string++;
                        } else {
                            font->setColor(colour);
                            textScale.Vector.X -= 0.1f;
                            textScale.Vector.Y -= 0.1f;
                        }
                        tRect rect;
                        font->textExtent(textScale.Vector.X, textScale.Vector.Y, string, &rect, false);
                        float x = linePos.Vector.X = (640.0f - rect.W) * 0.5f;
                        float y = linePos.Vector.Y;
                        font->setScale(textScale);
                        font->text(x, y, string);
                        font->Scale = font->BaseScale;
                    }
                }
                pos.Vector.Y += lineHeight;
            }
            if (!iconShown && mpDolbyIcon) {
                mpDolbyIcon->setVisible(false);
            }
            int height = numLines * lineHeight;
            int end = mpTextScroll->mLineSize * lineHeight + height;
            if (mPixelOffset < -height && mPixelDelta < 0) {
                mPixelOffset = end;
            }
            if (end < mPixelOffset && mPixelDelta > 0) {
                mPixelOffset = -height;
            }
        }
    }
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festatecredits", onUpdate__17cFEOptionsCredits);
#ifdef SKIP_ASM
void cFEOptionsCredits::onUpdate()
{
    mPixelOffset += mPixelDelta;
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatecredits", onInputBegin__17cFEOptionsCreditsP8cUIInput);
#ifdef SKIP_ASM
bool cFEOptionsCredits::onInputBegin(cUIInput* input)
{
    if (input->isUp()) {
        if (mPixelDelta >= -7) {
            mPixelDelta--;
        }
        return true;
    }
    if (input->isDown()) {
        if (mPixelDelta < 8) {
            mPixelDelta++;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatecredits", onWidgetMenu__17cFEOptionsCreditsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEOptionsCredits::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONNEXT:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatecredits", onWidgetEvent__17cFEOptionsCreditsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEOptionsCredits::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    if (event == cUIState::kONPREV) {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, 0x24);
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
    }
}
#endif
