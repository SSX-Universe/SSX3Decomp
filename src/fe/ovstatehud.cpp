// PSP fe/ovstatehud.cpp (July 17 has the file too): the text-picture line helpers, cOVStateHUD1P (create, update,
// events, 2D render, the text, time and multi-line text renderers) and cBXLoadIndicator. The HUD's deferred
// constructors, destructors and render helpers are inline/ovstatehud_21CBA0.
#include "common.h"
#include "fe/textpictline.h"
#include "render/font.h"
#include "util/menu.h"
#include "bx/hashname.h"
#include "eamath.h"
#include "util/bxustr.h"
#include "render/graphicsman.h"
#include "argb.h"
#include "fe/ovstatehud.h"
#include "ui/uiengine.h"
#include "string.h"
#include "ustr.h"
#include "bx/bxutil.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "ai/rider.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"
#include "be/beintnetwork.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/berules.h"
#include "main/gamemodeman.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "ai/ridermetrix.h"
#include "fe/festatecharequip.h"
#include "ai/trickname.h"
#include "ai/computer.h"
#include "be/beintcharacter.h"
#include "network/gamecomm.h"
#include "replay/replay.h"
#include <stdio.h>
#include "main/bxloadindicator.h"
#include "confman/cmfe.h"
#include "render/rendertoggles.h"

INCLUDE_ASM("fe/ovstatehud", splitTextPictLine__FP13tTextPictLine);
#ifdef SKIP_ASM
// Cuts the line at each "@name" into runs of text and pictures, measures them and sets the line's size.
void splitTextPictLine(tTextPictLine* pTextPictLine)
{
    cFont* font = pTextPictLine->pFont;
    font->setScale(pTextPictLine->fontScaleBase);
    int count = 0;
    tTextPictElemSpec* elems = pTextPictLine->elems;
    elems[0].width = 0.0f;
    pTextPictLine->numElems = 0;
    elems[0].text = pTextPictLine->text;
    float maxHeight = elems[0].width;
    float width = maxHeight;
    tRect rect;
    unsigned short* p = pTextPictLine->text;
    while (*p) {
        if (*p == '@') {
            *p = 0;
            p++;
            if (*elems[count].text) {
                elems[count].width = font->textExtent(elems[count].text, &rect, true);
                width += elems[count].width;
            }
            count++;
            char name[32];
            char* d = name;
            while (1) {
                if (*p != ' ' && *p != 0) {
                    *d++ = *p++;
                } else {
                    break;
                }
            }
            *d = 0;
            unsigned int hash = GetHashValue32(name);
            const tHUDPictureDB* pict = 0;
            for (const tHUDPictureDB* entry = gTextPictDB; entry->ident; entry++) {
                if (entry->ident == hash) {
                    pict = entry;
                    break;
                }
            }
            elems[count].pict = pict;
            elems[count].width = pict->size.Vector.X;
            width += elems[count].width;
            count++;
            if (maxHeight < pict->size.Vector.Y) {
                maxHeight = pict->size.Vector.Y;
            }
            elems[count].text = p;
            elems[count].width = 0.0f;
            if (*p) {
                p++;
            }
        } else {
            p++;
        }
    }
    if (*elems[count].text) {
        elems[count].width = font->textExtent(elems[count].text, &rect, false);
        width += elems[count].width;
        count++;
    }
    pTextPictLine->numElems = count;
    float textHeight = font->getMaxCharHeight() * pTextPictLine->fontScaleBase.Vector.Y;
    pTextPictLine->width = width;
    pTextPictLine->height = textHeight >? maxHeight; // g++ max operator
    pTextPictLine->fontOffsetY = (pTextPictLine->height - textHeight) * 0.5f;
}
#endif

INCLUDE_ASM("fe/ovstatehud", makeTextPictLine__FP13tTextPictLinePCcP5cFontRC8t2Vector);
#ifdef SKIP_ASM
// The narrow-string overload: the text is widened as it is copied.
void makeTextPictLine(tTextPictLine* pTextPictLine, const char* pMessage, cFont* pFont, const t2Vector& fontScaleBase)
{
    strcpy(pTextPictLine->text, pMessage);
    pTextPictLine->pFont = pFont;
    pTextPictLine->fontScaleBase = fontScaleBase;
    splitTextPictLine(pTextPictLine);
}
#endif

INCLUDE_ASM("fe/ovstatehud", makeTextPictLine__FP13tTextPictLinePCUsP5cFontRC8t2Vector);
#ifdef SKIP_ASM
void makeTextPictLine(tTextPictLine* pTextPictLine, const unsigned short* pMessage, cFont* pFont, const t2Vector& fontScaleBase) {
    strcpy(pTextPictLine->text, pMessage);
    pTextPictLine->pFont = pFont;
    pTextPictLine->fontScaleBase = fontScaleBase;
    splitTextPictLine(pTextPictLine);
}
#endif

INCLUDE_ASM("fe/ovstatehud", drawTextPictLine__FP13tTextPictLineG8t2VectorRC8t2VectorRC5tARGBii);
#ifdef SKIP_ASM
// A picture's texture id, read whole through a call (DevvyDont's texOf), not narrowed to the halfword it is stored in.
static inline int pictTexture(const tHUDPictureDB* pict)
{
    return pict->texID;
}

void drawTextPictLine(tTextPictLine* pTextPictLine, t2Vector pos, const t2Vector& scale, const tARGB& colour, int justificationX,
                      int justificationY)
{
    if (pTextPictLine->numElems) {
        float alpha = colour.A;
        tARGB saved = pTextPictLine->pFont->ShadowColor;
        tARGB shadow = saved;
        t2Vector fontScale;
        float scaleX = scale.Vector.X;
        fontScale.Vector.X = pTextPictLine->fontScaleBase.Vector.X * scaleX;
        fontScale.Vector.Y = pTextPictLine->fontScaleBase.Vector.Y * scale.Vector.Y;
        shadow.A *= alpha;
        pTextPictLine->pFont->setScale(fontScale);
        pTextPictLine->pFont->Color = colour;
        pTextPictLine->pFont->ShadowColor = shadow;
        if (justificationX == 0) {
            float axisScale = scale.Vector.X;
            pos.Vector.X -= pTextPictLine->width * axisScale * 0.5f;
        } else if (justificationX > 0) {
            float axisScale = scale.Vector.X;
            pos.Vector.X -= pTextPictLine->width * axisScale;
        }
        if (justificationY == 0) {
            float axisScale = scale.Vector.Y;
            pos.Vector.Y -= pTextPictLine->height * axisScale * 0.5f;
        } else if (justificationY > 0) {
            float axisScale = scale.Vector.Y;
            pos.Vector.Y -= pTextPictLine->height * axisScale;
        }
        float fontY = pTextPictLine->fontOffsetY * scale.Vector.Y;
        float midY = pos.Vector.Y + pTextPictLine->height * scale.Vector.Y * 0.5f;
        tBxVertex verts[4];
        for (int i = 0; i < 4; i++) {
            verts[i].a = static_cast<int>(colour.A * 128.0f);
            verts[i].r = static_cast<int>(colour.R * 128.0f);
            verts[i].g = static_cast<int>(colour.G * 128.0f);
            verts[i].b = static_cast<int>(colour.B * 128.0f);
            verts[i].one = 1.0f;
        }
        tTextPictElemSpec* elem = pTextPictLine->elems;
        for (int i = 0; i < pTextPictLine->numElems; i++, elem++) {
            if ((i ^ 1) & 1) {
                if (*elem->text) {
                    pTextPictLine->pFont->text(pos.Vector.X, pos.Vector.Y + fontY, elem->text);
                    float advanceScale = scale.Vector.X;
                    pos.Vector.X += elem->width * advanceScale;
                }
            } else {
                const tHUDPictureDB* pict = elem->pict;
                t2Vector size(pict->size.Vector.X * scale.Vector.X, pict->size.Vector.Y * scale.Vector.Y);
                float top = midY - size.Vector.Y * 0.5f;
                float bottom = top + size.Vector.Y;
                verts[0].u = pict->uv0.Vector.X;
                verts[0].v = pict->uv0.Vector.Y;
                verts[1].u = pict->uv1.Vector.X;
                verts[1].v = pict->uv0.Vector.Y;
                verts[2].u = pict->uv0.Vector.X;
                verts[2].v = pict->uv1.Vector.Y;
                verts[3].u = pict->uv1.Vector.X;
                verts[3].v = pict->uv1.Vector.Y;
                verts[0].p = t4Vector(pos.Vector.X, top, 0.0f, 1.0f);
                verts[1].p = t4Vector(pos.Vector.X + size.Vector.X, top, 0.0f, 1.0f);
                verts[2].p = t4Vector(pos.Vector.X, bottom, 0.0f, 1.0f);
                verts[3].p = t4Vector(pos.Vector.X + size.Vector.X, bottom, 0.0f, 1.0f);
                cGraphicsMan::TheGraphicsMan->SetTexture(pictTexture(pict), 0);
                cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
                pos.Vector.X += size.Vector.X;
            }
        }
        pTextPictLine->pFont->ShadowColor = saved;
        pTextPictLine->pFont->setScale(t2Vector(1.0f, 1.0f));
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", __13cOVStateHUD1PP9cUIEnginei);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P(cUIEngine* engine, int unknown) : cUIState(engine), mbHideHUD(0), mHideHUDOV(0)
{
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* kpUberSuperLetters = "UBERSUPER";
#endif
const char* kpHelpTextUber[2] = {"UBER TRICK = @l1 + @square", "UBER TRICK = @r1 + @square"};
const char* kpHelpTextRecover = "RECOVER = @square";
const char* kpMinuteSeparator = ":";
const char* kpSecondMark = "'";
#endif

INCLUDE_ASM("fe/ovstatehud", onCreateScreen__13cOVStateHUD1P);
#ifdef SKIP_ASM
// HUD element tables (1P at D_00476940 and 2P at D_00477480, 80 tHUDDefs each): element 0 is the boost gauge,
// 48 the course radar and 50 the wipeout meter.
extern const cOVStateHUD1P::tHUDDef D_00476940;
extern const cOVStateHUD1P::tHUDDef D_00477000;
extern const cOVStateHUD1P::tHUDDef D_00477048;
extern const cOVStateHUD1P::tHUDDef D_00477480;
extern const cOVStateHUD1P::tHUDDef D_00477B40;
extern const cOVStateHUD1P::tHUDDef D_00477B88;
extern unsigned int kHUDTextureNames[26];   // hash names of mpGenTexElem
extern unsigned int kBoostGaugePieceNames[5][3]; // hash names of the boost gauge sets (top, middle, bottom)
extern const char* kpHelpTextUber[2];     // the two uber help lines (L1 or R1 + square)
extern const char* kpHelpTextRecover;        // the RECOVER help line
extern const char* kpMinuteSeparator;        // ":"
extern const char* kpSecondMark;        // "'"
extern t2Vector gHelpLineFontScale;           // font scale of the help lines
extern t2Vector gSkipMessageFontScale;           // font scale of the skip message
extern char D_004A20D0[];             // "hud"
extern char D_004A21F0[];             // "fefont"
extern char D_004A21F8[];             // "hudfont"
extern char D_004A2200[], D_004A2208[], D_004A2210[], D_004A2218[]; // "nm3w", "nm2w", "nm1w", "go"
extern char D_004A2220[];             // "switch"
extern char D_004A2228[], D_004A2230[], D_004A2238[]; // "nm4w", "nm5w", "nm6w"
extern char D_004A2240[], D_004A2248[], D_004A2250[], D_004A2258[]; // "st_w", "nd_w", "rd_w", "th_w"
extern char D_004A2260[];             // "slash"
extern char D_004A2268[];             // "Sphere"
extern char D_004A2270[];             // "00"
extern char D_004A2108[];             // "-"
extern char D_004A2278[];             // "11"
extern char D_0046EAB8[];             // "%s @skip %s"
extern char D_0046EAC8[];             // "kT_OVRCMNPress"
extern char D_0046EAD8[];             // "kT_OVRCMNToSkip"

// The engine's texture element of the given name.
static inline cTextureElement* findElement(cUIEngine* engine, const char* name)
{
    return engine->getElement(GetHashValue32(name));
}

// A gauge of 23-pixel middle segments between 54 pixels of end pieces: the segment count (rounded, at least
// one) and the scale that makes them fit the element's height.
static inline void setupVertBar(cOVStateHUD1P::tBarConfig& bar, const float& height)
{
    float extra = height - 54.0f;
    if (extra > 23.0f) {
        bar.numMidSegments = static_cast<int>(extra * (1.0f / 23.0f));
        if ((static_cast<float>(bar.numMidSegments) + 0.5f) * 23.0f < extra) {
            bar.numMidSegments++;
        }
    } else {
        bar.numMidSegments = 1;
    }
    bar.partScale = height / (static_cast<float>(bar.numMidSegments) * 23.0f + 54.0f);
}

// Sets up the HUD: the text pictures' textures, the timers, both riders' panels, the fonts and textures, the
// gauge sizes, the time divider for the language and the help lines.
void cOVStateHUD1P::onCreateScreen()
{
    mHashName = GetHashValue32(D_004A20D0);
    for (tHUDPictureDB* pict = gTextPictDB; pict->ident; pict++) {
        cTextureElement* elem = mpEngine->mTextureBank.getElementByHashname(pict->texHashID);
        pict->texID = elem->mSourceShape;
        pict->uv0 = t2Vector(elem->mLeft, elem->mTop);
        pict->uv1 = t2Vector(elem->mRight, elem->mBottom);
    }
    mEventStateHFX = 80;
    mLastSongNameHashId = 0xF0000000;
    mTimeAlertAnimFrame = -1.0f;
    mEventStateFrame = -1.0f;
    mEventStateData = 0;
    mBigRadioAnimFrame = -1.0f;
    mBigRadioBkgdAnimFrame = 0;
    mBigRadioTextAnimFrame = 0;
    mBigRadioTextLinesNum = 0;
    mBigRadioTextLineSongIndexMax = 0;
    mMessageFrame = 0;
    mNISSkipMessageFrame = -1.0f;
    mRenderFlags = 0;
    for (int i = 0; i < 2; i++) {
        mRiderInfo[i].currRank = -1;
        mRiderInfo[i].rider = -1;
        mRiderInfo[i].playerID = -1;
        mRiderInfo[i].rankAnimFrame = 1.0f;
        mRiderInfo[i].rankGlowFrame = -1.0f;
        mRiderInfo[i].uberGlowColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
        mRiderInfo[i].uberGlowFrame = -1.0f;
        mRiderInfo[i].uberSpinFrame = 0.5f;
        mRiderInfo[i].lastPotentialTrickLevel = -1;
        mRiderInfo[i].potentialTrickLevelChangeAnimFrame = -1.0f;
        mRiderInfo[i].beatPointChallenge = 0;
        mRiderInfo[i].pointChallengeSuccessAnimFrame = -1.0f;
        mRiderInfo[i].renderFilterMask = 0;
        mRiderInfo[i].renderAddMask = 0;
        mRiderInfo[i].renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_None;
        mRiderInfo[i].pointOffset = 0;
    }
    mMailAlertActive = 0;
    mMailAlertFlashFrame = 0;
    mMailAlertFrame = 0;
    for (int i = 0; i < 3; i++) {
        mSlopeStylePlaceInfo[i].aiIndex = -1;
    }
    char numLocal = 0;
    for (int i = 0; i < SSXApp->Game->getAI()->getNumPlayers(); i++) {
        cPlayer* player = SSXApp->Game->getAI()->getPlayer(i);
        if (player->Local) {
            mRiderInfo[numLocal].playerID = i;
            mRiderInfo[numLocal].rider = player->getAIIndex();
            numLocal++;
        }
    }
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    if (numLocal == 1) {
        t2Vector pos;
        t2Vector size;
        t2Vector scale;
        D_00477000.getPos(pos);
        D_00477000.getSize(size, 0);
        D_00477000.getScale(scale);
        size.Vector.X *= scale.Vector.X;
        size.Vector.Y *= scale.Vector.Y;
        t2Vector out;
        out.Vector.X = 1.0f;
        out.Vector.Y = 1.0f;
        scale = out;
        calcElemPos(out, pos, size, scale, D_00477000.pivotX, D_00477000.pivotY, 0);
        tRect rect(out.Vector.X, out.Vector.Y, size.Vector.X, size.Vector.Y);
        mRiderInfo[0].riderPart.layout(screen, rect);
        mRiderInfo[1].riderPart.layout(screen, rect);
    } else {
        t2Vector pos;
        t2Vector size;
        t2Vector scale;
        D_00477B40.getPos(pos);
        D_00477B40.getSize(size, 0);
        D_00477B40.getScale(scale);
        size.Vector.X *= scale.Vector.X;
        size.Vector.Y *= scale.Vector.Y;
        t2Vector out;
        out.Vector.X = 1.0f;
        out.Vector.Y = 1.0f;
        scale = out;
        calcElemPos(out, pos, size, scale, D_00477B40.pivotX, D_00477B40.pivotY, 0);
        tRect rect0(out.Vector.X, out.Vector.Y, size.Vector.X, size.Vector.Y);
        mRiderInfo[0].riderPart.layout(screen, rect0);
        calcElemPos(out, pos, size, scale, D_00477B40.pivotX, D_00477B40.pivotY, 1);
        tRect rect1(out.Vector.X, out.Vector.Y, size.Vector.X, size.Vector.Y);
        mRiderInfo[1].riderPart.layout(screen, rect1);
    }
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    mpFEFont = mpEngine->getFontInterface()->getFontByHashName(GetHashValue32(D_004A21F0));
    mpHUDFont = mpEngine->getFontInterface()->getFontByHashName(GetHashValue32(D_004A21F8));
    mpCountdownElements[3] = findElement(mpEngine, D_004A2200);
    mpCountdownElements[2] = findElement(mpEngine, D_004A2208);
    mpCountdownElements[1] = findElement(mpEngine, D_004A2210);
    mpCountdownElements[0] = findElement(mpEngine, D_004A2218);
    mpSwitchElem = findElement(mpEngine, D_004A2220);
    for (int i = 0; i < 26; i++) {
        mpGenTexElem[i] = mpEngine->mTextureBank.getElementByHashname(kHUDTextureNames[i]);
    }
    mGlow.mSourceShape = cGraphicsMan::TheGraphicsMan->getEffectTexMap(0);
    mGlow.mHashID = 0xDEEDDEED;
    mGlow.mWidth = cGraphicsMan::TheGraphicsMan->GetTextureWidth(mGlow.mSourceShape);
    mGlow.mHeight = cGraphicsMan::TheGraphicsMan->GetTextureHeight(mGlow.mSourceShape);
    mpNumWhite[0] = findElement(mpEngine, D_004A2210);
    mpNumWhite[1] = findElement(mpEngine, D_004A2208);
    mpNumWhite[2] = findElement(mpEngine, D_004A2200);
    mpNumWhite[3] = findElement(mpEngine, D_004A2228);
    mpNumWhite[4] = findElement(mpEngine, D_004A2230);
    mpNumWhite[5] = findElement(mpEngine, D_004A2238);
    mpNumOrdinal[0] = findElement(mpEngine, D_004A2240);
    mpNumOrdinal[1] = findElement(mpEngine, D_004A2248);
    mpNumOrdinal[2] = findElement(mpEngine, D_004A2250);
    mpNumOrdinal[3] = findElement(mpEngine, D_004A2258);
    mpNumSlash = findElement(mpEngine, D_004A2260);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 3; j++) {
            mpBoostElem[i][j] = mpEngine->mTextureBank.getElementByHashname(kBoostGaugePieceNames[i][j]);
        }
    }
    mpSphereElem = findElement(mpEngine, D_004A2268);
    {
    t2Vector size;
    D_00476940.getSize(size, 0);
    setupVertBar(mBoostMeterConfig[0], size.Vector.Y);
    D_00477480.getSize(size, 0);
    setupVertBar(mBoostMeterConfig[1], size.Vector.Y);
    D_00477048.getSize(size, 0);
    mWipeoutMeterConfig1P.numMidSegments = 1;
    mWipeoutMeterConfig1P.partScale = 1.0f;
    size.Vector.X -= 23.0f;
    if (size.Vector.X - 18.0f < 0.0f) {
        mWipeoutMeterConfig1P.numMidSegments = 0;
        mWipeoutMeterConfig1P.partScale = size.Vector.X * (1.0f / 18.0f);
    }
    D_00477B88.getSize(size, 0);
    mWipeoutMeterConfig2P.numMidSegments = 1;
    mWipeoutMeterConfig2P.partScale = 1.0f;
    size.Vector.X -= 23.0f;
    if (size.Vector.X - 18.0f < 0.0f) {
        mWipeoutMeterConfig2P.numMidSegments = 0;
        mWipeoutMeterConfig2P.partScale = size.Vector.X * (1.0f / 18.0f);
    }
    }
    switch (option->getOptions().iLanguage) {
    case 0:
    case 2:
        mpTimeDivider = kpMinuteSeparator;
        break;
    case 1:
    case 3:
        mpTimeDivider = kpSecondMark;
        break;
    }
    mTimeSeparatorWidth = mpHUDFont->textExtent(1.0f, 1.0f, mpTimeDivider, 0, false);
    mTimeValueWidth = mpHUDFont->textExtent(1.0f, 1.0f, D_004A2270, 0, false);
    mTimePrefixWidth = mpHUDFont->textExtent(1.0f, 1.0f, D_004A2108, 0, false);
    mDigitOneOffsetX = (mTimeValueWidth - mpHUDFont->textExtent(1.0f, 1.0f, D_004A2278, 0, false)) * 0.25f;
    mTimeHour = 0;
    mTimeMin = 0;
    mTimeSec = 0;
    mTimeSecFrac = 0;
    mLastMissionID = 0xFFFFFFFF;
    mTextUberIndexLast = BXrand() & 1;
    makeTextPictLine(&mTextUberHelp, kpHelpTextUber[mTextUberIndexLast], mpFEFont, gHelpLineFontScale);
    makeTextPictLine(&mTextRecoverHelp, kpHelpTextRecover, mpFEFont, gHelpLineFontScale);
    makeTextPictLine(&mTextRecoverHelpAlt, kpHelpTextRecover, mpFEFont, gHelpLineFontScale);
    {
    unsigned short format[32];
    USTR_strcpyA(format, D_0046EAB8);
    unsigned short* press = SSXApp->getFELocale()->getString(D_0046EAC8);
    unsigned short* toSkip = SSXApp->getFELocale()->getString(D_0046EAD8);
    unsigned short message[32];
    USTR_sprintf(message, format, press, toSkip);
    makeTextPictLine(&mSkipMessage, message, mpFEFont, gSkipMessageFontScale);
    }
}
#endif


// Advances a looping animation frame (PSP inline).
static inline void updateAnimPlayCycle(float& frameVar, float step, float maxFrame)
{
    frameVar += step;
    while (frameVar > maxFrame) {
        frameVar -= maxFrame;
    }
}

// Advances a one-shot animation frame; false (and -1) once it has finished (PSP inline).
static inline bool updateAnimPlayOnce(float& frameVar, float step, float maxFrame)
{
    if (frameVar >= maxFrame) {
        frameVar = -1.0f;
        return false;
    }
    frameVar += step;
    if (frameVar > maxFrame) {
        frameVar = maxFrame;
    }
    return true;
}

INCLUDE_ASM("fe/ovstatehud", onUpdate__13cOVStateHUD1P);
#ifdef SKIP_ASM
extern const unsigned int kGameEventHUDElem[]; // the HUD parts each game event shows (mRenderFlags bits), by event
extern const cOVStateHUD1P::tHUDDef D_00477120; // HUD element 56 (1P table): the big radio text
extern const cOVStateHUD1P::tHUDDef D_00476BEC; // HUD element 19 (1P table): the slopestyle places
extern const char* kpBigRadioFirstLine; // the big radio box's first line
extern char D_004A2138[];      // "%d"
// The uber glow colours by uber level: under 5, under 10, 10 and above.
extern const tARGB kUberGlowColourLevel1;
extern const tARGB kUberGlowColourLevel2;
extern const tARGB kUberGlowColourLevel3;
extern const tARGB kUberGlowColourLevel4;
void updateRadarRiders(); // clears the unnamed rider table (updateRadarRiders.cpp)
extern int gHUDTrackerShown; // set to whether the HUD shows its 0x40 part (read back by isHUDTrackerShown)

// Per frame (PSP name): picks the HUD parts the game mode, mission and options show, runs the big radio box,
// slopestyle places, timer and message animations, then each local rider's place, uber, trick level and point
// challenge state.
void cOVStateHUD1P::onUpdate()
{
    t2Vector zero;
    t2Vector scale;
    t2Vector small;
    cBE::getBE()->getInterface(kInt_Newrace);
    mRenderFlags = kGameEventHUDElem[cBENewRaceInterface::newRace.cGameEvent] | (mRenderFlags & 0x70000);
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int mode = cBENewRaceInterface::newRace.cGameMode;
    int heatScores = false;
    if (gameModeMan->iHeatNum == 2) {
        heatScores = static_cast<unsigned int>(gameModeMan->iHeatNum) >= static_cast<unsigned int>(mode - 1);
    }
    if (gameModeMan->bHasPointTarget) {
        mRenderFlags |= 0x22;
        mRenderFlags &= ~0x100;
    }
    cAI* ai = SSXApp->getGame()->getAI();
    if (ai->NumberOfPlayersAllocated + ai->NumberOfComputersAllocated >= 2) {
        mRenderFlags |= 1;
        mRenderFlags &= ~0x30;
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(cBE::getBE()->getInterface(kInt_Network));
        if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_MULTIPLAYER || network->getIsNetworkGame()) {
            if (mode != 0 && mode != 5) {
                mRenderFlags |= 0x8000000;
            }
        }
    }
    int timer = 0;
    if (mode != 4) {
        tAIState state = SSXApp->getGame()->getAI()->getAIState();
        if (state != AIS_EndRace) {
            timer = 1;
            if (state != AIS_Race) {
                mRenderFlags &= ~1;
            }
        } else {
            mRenderFlags &= ~0x30;
        }
    }
    if (cPauseState::isActive(8) && ScriptEngine->IsNISActive() && ScriptEngine->IsActiveNISSkippable()) {
        if (mNISSkipMessageFrame >= 0.0f) {
            updateAnimPlayCycle(mNISSkipMessageFrame, 0.008333333768f, 1.0f);
        } else {
            mNISSkipMessageFrame = 0.0f;
        }
    } else {
        mNISSkipMessageFrame = -1.0f;
    }
    if (cPauseState::isPaused(1)) {
        return;
    }

    if (mRenderFlags & 0x10000) {
        float frame = mBigRadioAnimFrame;
        float lineHeight = 0.0f;
        if (frame < 0.0f) {
            mBigRadioAnimFrame = 0.0f;
            mBigRadioBkgdAnimFrame = 0.0f;
            mBigRadioTextAnimFrame = 0.0f;
            mBigRadioTextLinesNum = 0;
            mBigRadioTextLineSongIndexMax = 0;
            zero.Vector.X = 0.0f;
            zero.Vector.Y = 0.0f;
            float width = 0.0f;
            float height = 0.0f;
            D_00477120.getScale(scale);
            mpHUDFont->setScale(scale);
            small.Vector.X = scale.Vector.X * cfm_sav::FE_HUD_BigRadio_kBigRadioInfoTextScaleMult;
            small.Vector.Y = scale.Vector.Y * cfm_sav::FE_HUD_BigRadio_kBigRadioInfoTextScaleMult;
            mpFEFont->setScale(small);
            mpHUDFont->setShadowOffset(zero);
            mpFEFont->setShadowOffset(zero);
            lineHeight = mpFEFont->getMaxCharHeight() * scale.Vector.Y * cfm_sav::FE_HUD_BigRadio_kBigRadioInfoTextScaleMult;
            cSSXAudio* audio = cAudioInterface::bxAudio();
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, kpBigRadioFirstLine);
            mBigRadioText[mBigRadioTextLinesNum].width =
                mpHUDFont->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            height = mBigRadioText[mBigRadioTextLinesNum].height = cfm_sav::FE_HUD_BigRadio_kBigRadioTextHeaderHeight;
            mBigRadioTextLinesNum++;
            const char* title = audio->GetMusicSys()->GetSongName(-1);
            do {
                title = mpFEFont->textSmartLimit(title, 300.0f, mBigRadioText[mBigRadioTextLinesNum].text, 0x60);
                mBigRadioText[mBigRadioTextLinesNum].width =
                    mpFEFont->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
                if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                    width = mBigRadioText[mBigRadioTextLinesNum].width;
                }
                mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
                height += mBigRadioText[mBigRadioTextLinesNum].height;
                mBigRadioTextLinesNum++;
            } while (title);
            mBigRadioTextLineSongIndexMax = mBigRadioTextLinesNum - 1;
            height += cfm_sav::FE_HUD_BigRadio_kBigRadioTextBreakLineHeight;
            mBigRadioText[mBigRadioTextLineSongIndexMax].height += cfm_sav::FE_HUD_BigRadio_kBigRadioTextBreakLineHeight;
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, audio->GetMusicSys()->GetSongArtist(-1));
            mBigRadioText[mBigRadioTextLinesNum].width =
                mpFEFont->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
            height += mBigRadioText[mBigRadioTextLinesNum].height;
            mBigRadioTextLinesNum++;
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, audio->GetMusicSys()->GetSongAlbum(-1));
            mBigRadioText[mBigRadioTextLinesNum].width =
                mpFEFont->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
            height += mBigRadioText[mBigRadioTextLinesNum++].height;
            small.Vector.X = 2.0f;
            small.Vector.Y = 2.0f;
            mBigRadioBkgdSize.Vector.X = width + 40.0f;
            mBigRadioBkgdSize.Vector.Y = height + 28.00471306f;
            mpHUDFont->setScale(t2Vector(1.0f, 1.0f));
            mpFEFont->setScale(t2Vector(1.0f, 1.0f));
            mpHUDFont->setShadowOffset(small);
            mpFEFont->setShadowOffset(small);
        } else {
            frame = mBigRadioAnimFrame += 0.01666666754f;
            if (frame < 0.400000006f) {
                mBigRadioTextAnimFrame = 0.0f;
                mBigRadioBkgdAnimFrame = frame * 2.5f;
            } else if (frame < 0.8000000119f) {
                mBigRadioBkgdAnimFrame = 1.0f;
                mBigRadioTextAnimFrame = (frame - 0.400000006f) * 2.5f;
            } else if (frame < 7.199999809f) {
                mBigRadioBkgdAnimFrame = 1.0f;
                mBigRadioTextAnimFrame = 1.0f;
            } else if (frame < 7.599999905f) {
                mBigRadioBkgdAnimFrame = 1.0f;
                mBigRadioTextAnimFrame = 1.0f - (frame - 7.199999809f) * 2.5f;
            } else if (frame < 8.0f) {
                mBigRadioTextAnimFrame = 0.0f;
                mBigRadioBkgdAnimFrame = 1.0f - (frame - 7.599999905f) * 2.5f;
            } else {
                mLastSongNameHashId = 0xF0000000;
                mRenderFlags &= ~0x10000;
                mBigRadioAnimFrame = -1.0f;
                mBigRadioBkgdAnimFrame = 0.0f;
                mBigRadioTextAnimFrame = 0.0f;
                mBigRadioTextLinesNum = 0;
                mBigRadioTextLineSongIndexMax = 0;
            }
        }
    }

    if (mRenderFlags & 0x10) {
        cPlayer* player = SSXApp->getGame()->getAI()->getPlayer(0);
        int score = player->getMetrix()->getTotals().TotalPoints;
        if (heatScores) {
            score += gameModeMan->getHeatScore(player->getAIIndex(), 0);
        }
        D_00476BEC.getScale(zero);
        mpHUDFont->setScale(zero);
        mMaxScoreTextWidth = 0.0f;
        const int* rank = cGameModeMan::iCharRank;
        for (signed char i = 0; i < 3; i++) {
            int other = cGameModeMan::uiFinalScores[static_cast<signed char>(*rank)];
            if (score >= other) {
                mSlopeStylePlaceInfo[i].aiIndex = player->getAIIndex();
                sprintf(mSlopeStylePlaceInfo[i].scoreText, D_004A2138, score);
                score = -1;
            } else {
                mSlopeStylePlaceInfo[i].aiIndex = -1;
                sprintf(mSlopeStylePlaceInfo[i].scoreText, D_004A2138, other);
                rank++;
            }
            float width = mSlopeStylePlaceInfo[i].scoreOffsetX = mpHUDFont->textExtent(mSlopeStylePlaceInfo[i].scoreText, 0, false);
            if (mMaxScoreTextWidth < width) {
                mMaxScoreTextWidth = width;
            }
        }
        for (signed char i = 0; i < 3; i++) {
            mSlopeStylePlaceInfo[i].scoreOffsetX = mMaxScoreTextWidth - mSlopeStylePlaceInfo[i].scoreOffsetX;
        }
    }

    cWScriptMan* wscript = cWScriptMan::TheWScriptMan;
    unsigned int mission = wscript->getLocalMissionId();
    if (mission != 0xFFFFFFFF && wscript->isLocalMissionActive()) {
        mLastMissionID = mission;
        mRenderFlags |= 0x400000;
        mRenderFlags &= ~0x80;
        if (wscript->isPointsEnabled()) {
            mRenderFlags |= 0x400;
            mRenderFlags &= ~0x302;
        }
        if (wscript->isCountEnabled()) {
            mRenderFlags |= 0x800;
        }
        if (wscript->isHeightEnabled()) {
            mRenderFlags |= 0x1000;
        }
        if (wscript->isTrickEnabled()) {
            mRenderFlags |= 0x6000;
        }
        if (wscript->isClockEnabled()) {
            timer = 2;
        }
    }
    if (mEventStateHFX != 0x50 && !updateAnimPlayOnce(mEventStateFrame, 0.01666666754f, 1.0f)) {
        mEventStateFrame = 0.0f;
        mEventStateHFX = 0x50;
    }
    if ((mRenderFlags & 0x20000) && !updateAnimPlayOnce(mMessageFrame, 0.003333485685f, 1.0f)) {
        mMessage[0] = 0;
        mRenderFlags &= ~0x20000;
    }

    bool eventSet = false;
    if (timer) {
        mRenderFlags |= 4;
        int ticks;
        bool countDown = false;
        if (timer == 1) {
            ticks = SSXApp->getGame()->getAI()->getEventTimerTick();
            countDown = gameModeMan->bIsTimedEvent && !cBERules::getNoCheckPoints();
            if (countDown) {
                ticks = static_cast<unsigned int>(SSXApp->getGameManager()->uiTimeLimit * 0.01666666754f) * 60 - ticks;
            }
        } else {
            countDown = wscript->MissionTicksDir < 0;
            ticks = wscript->MissionTicks;
            mRenderFlags |= 8;
        }
        if (ticks <= 0) {
            mTimeHour = 0;
            mTimeMin = 0;
            mTimeSec = 0;
            mTimeSecFrac = 0;
        } else {
            float secs = ticks * 0.01666666754f;
            int whole = static_cast<int>(secs);
            if (!(mRenderFlags & 8)) {
                mTimeSecFrac = 0;
                if (countDown) {
                    if (ticks - whole * 60 > 0) {
                        whole++;
                    }
                }
            } else {
                mTimeSecFrac = static_cast<int>((secs - whole) * 100.0f);
            }
            mTimeHour = whole / 3600;
            whole %= 3600;
            mTimeMin = whole / 60;
            mTimeSec = whole % 60;
        }
        if (countDown && ticks < 601) {
            if (ticks > 0) {
                if (mTimeAlertAnimFrame < 0.0f) {
                    mTimeAlertAnimFrame = 0.0f;
                } else {
                    updateAnimPlayCycle(mTimeAlertAnimFrame, 0.01666666754f, 1.0f);
                }
            } else {
                mTimeAlertAnimFrame = 0.5f;
            }
        } else {
            mTimeAlertAnimFrame = -1.0f;
        }
    }
    if (mMailAlertActive && !mbHideHUD && !mHideHUDOV) {
        mRenderFlags |= 0x80000;
        updateAnimPlayCycle(mMailAlertFlashFrame, 0.01666666754f, 1.0f);
        if (!updateAnimPlayOnce(mMailAlertFrame, 0.01666666754f, 5.0f)) {
            mMailAlertActive = 0;
            mMailAlertFlashFrame = 0.0f;
            mRenderFlags &= ~0x80000;
            mMailAlertFrame = 0.0f;
        }
    }
    if (SSXApp->getGame()->getViewMan()->m_uiNumView >= 2) {
        mRenderFlags &= ~0x1000000;
    }

    bool lowDetail = false;
    cBENewPlayerInterface* newPlayer = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    tBEOptionDB options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))->getOptions();
    if (options.iHUDDetail == 1) {
        lowDetail = true;
        mRenderFlags &= 0xF8EF7FBF;
        if (!(mRenderFlags & 0x2000)) {
            mRenderFlags &= ~0x4000;
        }
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished()) {
        mRenderFlags &= 0x170000;
    }

    for (int i = 0; i < 2; i++) {
        tHUDRiderInfo& info = mRiderInfo[i];
        info.renderFilterMask = 0;
        info.renderAddMask = 0;
        info.pointOffset = 0;
        info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_None;
        if (info.rider < 0) {
            break;
        }
        cRider* rider = SSXApp->getGame()->getAI()->getRider(info.rider);
        if (heatScores) {
            info.pointOffset = gameModeMan->getHeatScore(rider->getAIIndex(), 0);
        }
        if (mode != 4 && rider->isPastFinishLine()) {
            if (rider->getDidNotFinish()) {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_EventOutOfTime;
            } else {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_EventComplete;
            }
            info.renderFilterMask = ~0x100000;
            continue;
        }
        if (newPlayer->hasVisitedPeakWC(info.rider, kPEAK_2) ||
            newPlayer->hasVisitedPeakWC(info.rider, kPEAK_3)) {
            info.renderFilterMask |= 0x1000000;
        }
        cRiderMetrix* metrix = rider->getMetrix();
        if (mRenderFlags & 0x100000) {
            if ((mRenderFlags & 4) &&
                (metrix->hasActiveHUDfx(kHFX_CheckpointTime) || metrix->hasActiveHUDfx(kHFX_SplitTime) ||
                 metrix->hasActiveHUDfx(kHFX_SplitPoints))) {
                info.renderFilterMask |= 0x100000;
            } else if (metrix->hasActiveHUDfx(kHFX_WrongWay)) {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_WrongWay;
            } else if ((mRenderFlags & 0x4000) && metrix->hasActiveHUDfx(kHFX_EarnMonsterTrick)) {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_MonsterTrick;
            } else if (metrix->hasActiveHUDfx(kHFX_Frag)) {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_Frag;
            }
        }
        if (metrix->hasActiveHUDfx(kHFX_EarnCollectible)) {
            info.renderAddMask |= 0x80;
            info.renderFilterMask |= 0x8400031;
            if (info.renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_None ||
                info.renderCenterAreaDisplay >= tHUDRiderInfo::keRenderCenterAreaDisplay_WrongWay) {
                info.renderCenterAreaDisplay = tHUDRiderInfo::keRenderCenterAreaDisplay_EarnCollectible;
            }
        }
        if (metrix->hasActiveHUDfx(kHFX_WipeoutRecover) || metrix->hasActiveHUDfx(kHFX_EarnWipeoutRecover)) {
            info.renderFilterMask |= 0x4000;
        }
        if (mRenderFlags & 1) {
            bool first = rider->RaceRanking == 0;
            if (info.currRank >= 0) {
                if (info.rankAnimFrame >= 0.0f) {
                    updateAnimPlayOnce(info.rankAnimFrame, first ? 0.02645688877f : 0.1484171599f, 1.0f);
                }
                if (info.currRank != rider->RaceRanking) {
                    info.rankAnimFrame = 0.0f;
                }
            }
            info.currRank = rider->RaceRanking;
            if (first) {
                if (info.rankGlowFrame >= 0.0f) {
                    updateAnimPlayCycle(info.rankGlowFrame, 0.02678215876f, 2.0f);
                } else {
                    info.rankGlowFrame = 0.0f;
                }
            } else {
                info.rankGlowFrame = -1.0f;
            }
        } else if (info.currRank >= 0) {
            info.rankAnimFrame = -1.0f;
            info.currRank = -1;
            info.rankGlowFrame = -1.0f;
        }

        cHUDFX* fx = metrix->getHUDfx(kHFX_UberState);
        if (!fx->isFree()) {
            if (fx->Data < 5) {
                info.uberGlowColour = kUberGlowColourLevel1;
            } else if (fx->Data < 10) {
                info.uberGlowColour = kUberGlowColourLevel2;
            } else if (fx->Data == 10) {
                info.uberGlowColour = kUberGlowColourLevel3;
            } else {
                info.uberGlowColour = kUberGlowColourLevel4;
            }
            float percent = fx->getAnimPercent();
            if (percent == 1.0f) {
                info.uberGlowFrame = -1.0f;
                mTextUberIndexLast = (mTextUberIndexLast + 1) % 2;
                makeTextPictLine(&mTextUberHelp, kpHelpTextUber[mTextUberIndexLast], mpFEFont, gHelpLineFontScale);
            } else {
                if (info.uberGlowFrame < 0.0f) {
                    info.uberGlowFrame = 1.0f;
                } else {
                    updateAnimPlayCycle(info.uberGlowFrame,
                                        0.03333333507f / ((1.0f - percent) * 0.9104143977f + cfm_sav::FE_HUD_Boost_kUberGlowCycleMin), 2.0f);
                }
                if (!metrix->hasActiveHUDfx(kHFX_TrickName) && !metrix->hasActiveHUDfx(kHFX_EarnWipeoutRecover) &&
                    !metrix->hasActiveHUDfx(kHFX_WipeoutRecover)) {
                    info.renderAddMask |= 0x2000000;
                }
            }
        } else {
            info.uberGlowFrame = -1.0f;
        }
        fx = metrix->getHUDfx(kHFX_AirUber);
        if (!fx->isFree()) {
            if (info.uberSpinFrame < 0.0f) {
                info.uberSpinFrame = 0.5f;
            } else {
                updateAnimPlayCycle(info.uberSpinFrame, 0.0879163444f, 1.0f);
            }
        } else {
            info.uberSpinFrame = -1.0f;
        }
        fx = metrix->getHUDfx(kHFX_PotentialPoints);
        if (!fx->isFree()) {
            int level = fx->Data;
            if (info.potentialTrickLevelChangeAnimFrame >= 0.0f) {
                updateAnimPlayOnce(info.potentialTrickLevelChangeAnimFrame, 0.02083333395f, 1.0f);
            }
            if (info.lastPotentialTrickLevel >= 0 && info.lastPotentialTrickLevel != level) {
                info.potentialTrickLevelChangeAnimFrame = 0.0f;
            }
            info.lastPotentialTrickLevel = level;
        } else if (info.lastPotentialTrickLevel >= 0) {
            info.potentialTrickLevelChangeAnimFrame = -1.0f;
            info.lastPotentialTrickLevel = -1;
        }
        if (mRenderFlags & 0x20) {
            int points = rider->getMetrix()->getTotals().TotalPoints;
            int target = gameModeMan->uiPointTarget;
            if (info.pointChallengeSuccessAnimFrame >= 0.0f) {
                updateAnimPlayOnce(info.pointChallengeSuccessAnimFrame, 0.01666666754f, 1.0f);
            } else if (!info.beatPointChallenge) {
                if (points >= target) {
                    info.pointChallengeSuccessAnimFrame = 0.0f;
                    info.beatPointChallenge = 1;
                }
            } else if (points < target) {
                info.beatPointChallenge = 0;
                info.pointChallengeSuccessAnimFrame = -1.0f;
            }
        } else if (info.beatPointChallenge && !gameModeMan->bHasPointTarget) {
            info.beatPointChallenge = 0;
            info.pointChallengeSuccessAnimFrame = -1.0f;
        }
        if (!eventSet) {
            fx = metrix->getHUDfx(kHFX_MissionStart);
            if (!fx->isFree() && fx->getAnimPercent() == 0.0f) {
                mEventStateFrame = 0.0f;
                mEventStateHFX = 8;
                eventSet = true;
                mEventStateData = 0;
            }
            if (!eventSet) {
                fx = metrix->getHUDfx(kHFX_MissionSuccess);
                if (!fx->isFree()) {
                    mRenderFlags |= 0x400000;
                    if (fx->getAnimPercent() == 0.0f) {
                        mEventStateFrame = 0.0f;
                        mEventStateHFX = 0x3A;
                        eventSet = true;
                        mEventStateData = fx->DisplayInt;
                    }
                }
            }
        }
        if (lowDetail) {
            info.renderAddMask &= 0xF8EF7FBF;
        }
    }
    if (mEventStateHFX != 0x50) {
        mRenderFlags &= ~0x100000;
    }
    gHUDTrackerShown = (static_cast<int>(mRenderFlags) >> 6) & 1;
    updateRadarRiders();
}
#endif

INCLUDE_RODATA("fe/ovstatehud", D_0046EA50);

INCLUDE_RODATA("fe/ovstatehud", D_0046EAB8);

INCLUDE_RODATA("fe/ovstatehud", D_0046EAC8);

INCLUDE_RODATA("fe/ovstatehud", D_0046EAD8);

INCLUDE_ASM("fe/ovstatehud", handleEvent__13cOVStateHUD1PiPv);
#ifdef SKIP_ASM
// The HUD's events (numbers have no names): hiding the HUD, the current song title, the event state, the on-screen
// message and the network status line.
int cOVStateHUD1P::handleEvent(int msg, void* pParam)
{
    switch (msg) {
    case 0:
        mbHideHUD = 1;
        break;
    case 1:
        mbHideHUD = 0;
        break;
    case 2:
        mHideHUDOV = 0;
        break;
    case 3:
        mHideHUDOV++;
        break;
    case 4:
        if (mHideHUDOV > 0) {
            mHideHUDOV--;
        }
        break;
    case 12:
        mRenderFlags |= 0x20000;
        mMessageFrame = 0.0f;
        strcpy(mMessage, (const unsigned short*)pParam);
        break;
    case 13:
        mMessage[0] = 0;
        mMessageFrame = 0.0f;
        mRenderFlags &= ~0x20000;
        break;
    case 14:
        mRenderFlags |= 0x40000;
        strcpy(mNetStatusMessage, (const unsigned short*)pParam);
        break;
    case 15:
        mNetStatusMessage[0] = 0;
        mRenderFlags &= ~0x40000;
        break;
    case 5: {
        mRenderFlags &= ~0x10000;
        const char* title = cAudioInterface::bxAudio()->GetMusicSys()->GetSongName(-1);
        unsigned int hash = 0xF0000000;
        if (title && title[0]) {
            mRenderFlags |= 0x10000;
            hash = GetHashValue32(title);
        }
        if (!(mRenderFlags & 0x10000) || hash != mLastSongNameHashId) {
            mLastSongNameHashId = hash;
            mBigRadioAnimFrame = -1.0f;
            mBigRadioTextAnimFrame = 0.0f;
            mBigRadioTextLinesNum = 0;
            mBigRadioTextLineSongIndexMax = 0;
            mBigRadioBkgdAnimFrame = 0.0f;
        }
        break;
    }
    case 6:
        mEventStateData = 0;
        mEventStateFrame = 0.0f;
        mEventStateHFX = 8;
        break;
    case 7:
        mRenderFlags &= 0xFFBDC3FF;
        mEventStateHFX = 80;
        mEventStateFrame = 0.0f;
        mMessageFrame = 0.0f;
        mMessage[0] = 0;
        mLastMissionID = 0xFFFFFFFF;
        break;
    case 8:
        mMailAlertFrame = 0.0f;
        mMailAlertActive = 1;
        break;
    case 9:
        mMailAlertActive = 0;
        mMailAlertFrame = 0.0f;
        mMailAlertFlashFrame = 0.0f;
        break;
    }
    return 0;
}
#endif

// NON_MATCHING: 83.67%, a rough port; see docs/problematic_functions.md.
INCLUDE_RODATA("fe/ovstatehud", D_0046EB40);

INCLUDE_RODATA("fe/ovstatehud", D_0046EB50);

INCLUDE_RODATA("fe/ovstatehud", D_0046EB60);

INCLUDE_RODATA("fe/ovstatehud", D_0046EB70);

INCLUDE_RODATA("fe/ovstatehud", D_0046EB80);

INCLUDE_RODATA("fe/ovstatehud", D_0046EB90);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBA0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBB0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBC0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBD0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBE0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EBF0);

INCLUDE_RODATA("fe/ovstatehud", D_0046EC00);

INCLUDE_RODATA("fe/ovstatehud", D_0046EC18);

INCLUDE_RODATA("fe/ovstatehud", D_0046EC28);

INCLUDE_RODATA("fe/ovstatehud", D_0046EC40);

INCLUDE_RODATA("fe/ovstatehud", D_0046EC58);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* kpBigRadioFirstLine = "EA RADIO BIG";
#endif

INCLUDE_ASM("fe/ovstatehud", onRender2D__13cOVStateHUD1P);
#ifdef SKIP_ASM
// The text the HUD draws (unnamed .rodata and .sdata strings).
extern char D_0046EB50[]; // "GOAL: %d"
extern char D_0046EB60[]; // "OPPONENT"
extern char D_0046EB70[]; // "%dX Combo"
extern char D_0046EB80[]; // "LONG RAIL"
extern char D_0046EB90[]; // "LONG PRESS"
extern char D_0046EBA0[]; // "LONG PLANT"
extern char D_0046EBB0[]; // "LONG GRAB"
extern char D_0046EBC0[]; // "Collect +%s"
extern char D_0046EBD0[]; // "RECOVERED!"
extern char D_0046EBE0[]; // "Goal: %d"
extern char D_0046EBF0[]; // "Count: %d / %d"
extern char D_0046EC00[]; // "Height: %d.%02dm"
extern char D_0046EC18[]; // "MISSION SUCCESS"
extern char D_0046EC28[]; // "kT_OVRCMNResumingGame"
extern char D_0046EC40[]; // "kT_OVRCMNTimeLeft"
extern char D_0046EC58[]; // "kT_OVRCMNWaitPlayer"
extern char D_004A2138[]; // "%d"
extern char D_004A2280[]; // "ST"
extern char D_004A2288[]; // "ND"
extern char D_004A2290[]; // "RD"
extern char D_004A2298[]; // "+%d"
extern char D_004A22A0[]; // "%s"
extern char D_004A22B0[]; // "%dX"
extern char D_004A22C0[]; // "+%s"
extern char D_004A22C8[]; // "Combo"
extern char D_004A22D8[]; // "X%s"
extern char D_004A22E0[]; // "BIG AIR"
// Small .sdata constants: the combo count's scale (2.0, 2.4), its offset (0, -1) and the combo icons' gaps. They are
// single floats (4-byte aligned between the format strings; a struct would be aligned to 8).
extern const float kComboCountScaleX;
extern const float kComboCountScaleY;
extern const float kComboCountOffsetX;
extern const float kComboCountOffsetY;
extern const float kComboIconGap;
extern const float kComboSingleIconGap;
// The HUD colours (runtime-initialised tARGB globals in .bss, not yet named).
extern const tARGB kUberPowerGlowColour; // the boost gauges while the uber glow runs
extern const tARGB kBoostBarLowColour; // the boost gauge's three fill colours, low to high
extern const tARGB kBoostBarMidColour;
extern const tARGB kBoostBarHighColour;
extern const tARGB kLandTrickPointColourPeak; // points and cash while they pop
extern const tARGB kLandRepeatTrickPointColourPeak; // repeated trick points while they pop
extern const tARGB kTrickMultAnimColour; // the trick multiplier while it pops
extern const tARGB kSSPlayerRankBoxColour; // the slopestyle place line behind the player's score
extern const tARGB kTimeExpiryWarningColour; // the timer while the time alert flashes
extern const tARGB kPtChallengeSuccessColour; // the point challenge goal
extern const tARGB kComboIncreaseAnimColour; // the combo bonus potential while it pops
extern const tARGB kBonusIncreaseAnimColour; // the bonus potential while it pops
extern const tARGB kEarnBonusConfirmAnimColour; // the earned combo while it pops
extern const tARGB kMailColourNormal; // the element 61 icon, and while mMailAlertFlashFrame is over 0.5
extern const tARGB kMailColourHilite;
extern const tARGB kMessageBkgdColour; // the box behind the message
extern const tARGB kRiderStatusValueMsgColour; // the time bonus
extern const tARGB kOppPointDiffBehindColour; // red, amber and green for the point and time differences
extern const tARGB kOppPointDiffJustBehindColour;
extern const tARGB kOppPointDiffAheadColour;
extern const cOVStateHUD1P::tHUDDef gHUD1P[kHUD_Num]; // the one player HUD layout
extern const cOVStateHUD1P::tHUDDef gHUDSplitScreen[kHUD_Num]; // the split screen HUD layout (descriptive name)

// The race's AI (PSP name; a file-local helper there too).
static inline cAI* AI()
{
    return SSXApp->getGame()->getAI();
}

// A pop in size: 1 plus a sine wave of the given size that dies away as t goes from 0 to 1.
static inline float popScale(float t, float amount)
{
    return cSinCosTable::gSinCosTable[static_cast<int>(t * 12.566371f * (256.0f / EA::Math::kPi)) & 0x1FF] * amount *
               (1.0f - t * t) +
           1.0f;
}

// Blends two colours by k.
static inline void blendColour(tARGB& out, const tARGB& from, const tARGB& to, float k)
{
    out.A = from.A + (to.A - from.A) * k;
    out.R = from.R + (to.R - from.R) * k;
    out.G = from.G + (to.G - from.G) * k;
    out.B = from.B + (to.B - from.B) * k;
}

// Draws the HUD (PSP name): the message boxes, then each local rider's HUD fx, gauges and mission lines, then the
// countdown, network timers and clock.
// 94.73%: same behaviour as retail (audited 2026-12-16); register allocation, stack slots and tail merging differ
// (docs/problematic_functions.md).
void cOVStateHUD1P::onRender2D()
{
    t2Vector one;
    tARGB shadow;
    shadow.A = 1.0f;
    shadow.R = 0.0f;
    shadow.G = 0.0f;
    shadow.B = 0.0f;
    one.Vector.X = 1.0f;
    one.Vector.Y = 1.0f;
    if (cRenderToggles::m_DisableHUD) {
        return;
    }
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, true, false);
    int numViews = SSXApp->getGame()->getViewMan()->getNumView();
    const tHUDDef* defs;
    const tBarConfig* uberBar;
    const tBarConfig* wipeoutBar;
    if (numViews == 1) {
        uberBar = &mBoostMeterConfig[0];
        defs = gHUD1P;
        wipeoutBar = &mWipeoutMeterConfig1P;
    } else {
        uberBar = &mBoostMeterConfig[1];
        defs = gHUDSplitScreen;
        wipeoutBar = &mWipeoutMeterConfig2P;
    }
    if (mRenderFlags & 0x20000) {
        tRect box;
        renderMultiText(mpFEFont, defs, kHUD_Message, mMessage, 0, &box);
        box.X -= 5.0f;
        box.W += 10.0f;
        box.Y -= 5.0f;
        box.H += 10.0f;
        tARGB colour = kMessageBkgdColour;
        t2Vector pos(box.X, box.Y);
        t2Vector size(box.W, box.H);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_Message].layer - 1);
        renderQuad(pos, size, one, colour);
    }
    if (mRenderFlags & 0x40000) {
        renderMultiText(mpFEFont, defs, kHUD_NetStatus, mNetStatusMessage, 0, 0);
    }
    if (!mHideHUDOV && (mRenderFlags & 0x10000) && mBigRadioAnimFrame > 0.0f) {
        renderBigRadio(defs, numViews == 1);
    }
    if (mNISSkipMessageFrame >= 0.0f) {
        renderNISSkipMessage(defs, mNISSkipMessageFrame);
    }
    int hideAll = option->getOptions().iHUDDetail == 2;
    if (mbHideHUD || mHideHUDOV || SSXApp->getGame()->getReplay()->isPlayback()) {
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        cGraphicsMan::TheGraphicsMan->PopViewport();
        cGraphicsMan::TheGraphicsMan->PopView();
        return;
    }

    mpFEFont->ShadowColor = shadow;
    mpFEFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    mpHUDFont->ShadowColor = shadow;
    mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    mpHUDFont->setScale(one);
    for (signed char i = 0; i < 2; i++) {
        tHUDRiderInfo* info = &mRiderInfo[i];
        if (info->rider < 0) {
            break;
        }
        int letter = 0;
        cRider* rider = AI()->getRider(info->rider);
        cRiderMetrix* metrix = rider->getMetrix();
        if (rider->getViewIndex() >= numViews) {
            continue;
        }
        unsigned int flags = (mRenderFlags & ~info->renderFilterMask) | info->renderAddMask;
        if (flags & 0x100000) {
            if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_EventOutOfTime) {
                renderFinishMessage(defs, info, i, true);
            } else if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_EventComplete) {
                renderFinishMessage(defs, info, i, false);
            }
        }
        float wipeFrame = -1.0f;
        int recovered = 0;
        float wipeFill = 0.0f;
        cHUDFX* cashFx = metrix->getHUDfx(kHFX_CashOrPointsAdded);
        float cashScale = 1.0f;
        float cashT = -1.0f;
        if (!cashFx->isFree()) {
            cashT = cashFx->getAnimPercent();
            cashScale = popScale(cashT, 0.2f);
        }
        float collectT = 1.0f;
        const char* bonusLabel = 0;
        if (hideAll) {
            continue;
        }
        for (int j = 0; j < metrix->getNumHUDfx(); j++) {
            cHUDFX* fx = metrix->getHUDfx(j);
            const char* str = fx->getDisplayStr();
            float t = fx->getAnimPercent();
            int data = fx->getData();
            int extra = fx->getAdditionalData();
            switch (fx->getID()) {
            case kHFX_PotentialPower:
                if (flags & 0x200000) {
                    tARGB colour;
                    if (info->uberGlowFrame >= 0.0f) {
                        colour = kUberPowerGlowColour;
                    } else {
                        defs[7].getColour(colour);
                    }
                    renderBar(t, cashScale, 1.0f, defs, 7, 4, uberBar, colour, i, 0);
                }
                break;
            case kHFX_CurrentPower:
                if (flags & 0x200000) {
                    tARGB colour;
                    if (info->uberGlowFrame >= 0.0f) {
                        colour = kUberPowerGlowColour;
                    } else if (t <= 0.35004237f) {
                        colour = kBoostBarLowColour;
                    } else if (t < 0.45003298f) {
                        tARGB from = kBoostBarLowColour;
                        tARGB to = kBoostBarMidColour;
                        blendColour(colour, from, to, ((t - cfm_sav::FE_HUD_Boost_kBoostBarLowThreshold) + 0.049995296f) * 10.000941f);
                    } else if (t <= 0.74995935f) {
                        colour = kBoostBarMidColour;
                    } else if (t < 0.84994996f) {
                        tARGB from = kBoostBarMidColour;
                        tARGB to = kBoostBarHighColour;
                        blendColour(colour, from, to, ((t - cfm_sav::FE_HUD_Boost_kBoostBarMidThreshold) + 0.049995296f) * 10.000941f);
                    } else {
                        colour = kBoostBarHighColour;
                    }
                    renderBar(t, cashScale, 1.0f, defs, 6, 2, uberBar, colour, i, 0);
                }
                break;
            case kHFX_TotalPoints:
                if (flags & 0x402) {
                    char buf[32];
                    int points = fx->DisplayInt + info->pointOffset;
                    if (flags & 0x400) {
                        points = cWScriptMan::getTheWScriptMan()->getNumPointsCurr();
                    }
                    sprintf(buf, D_004A2138, points);
                    if (cashT < 0.0f) {
                        renderText(mpHUDFont, defs, kHUD_TotalPts, buf, i, 0, 0);
                    } else {
                        t2Vector scale(cashScale, cashScale);
                        tARGB colour = kLandTrickPointColourPeak;
                        renderText(mpHUDFont, defs, kHUD_TotalPts, buf, i, &scale, 0, &colour);
                    }
                    if (flags & 0x10) {
                        const char* places[3] = {D_004A2280, D_004A2288, D_004A2290};
                        t2Vector pos;
                        t2Vector scale;
                        tARGB colour;
                        defs[23].getPos(pos);
                        defs[23].getScale(scale);
                        float lineHeight = mpHUDFont->getMaxCharHeight() * scale.Vector.Y;
                        defs[23].getColour(colour);
                        mpHUDFont->Color = colour;
                        mpHUDFont->setScale(scale);
                        float x = pos.Vector.X + scale.Vector.X * cfm_sav::FE_HUD_SlopeStyle_kSSPlayerRankScoreOffsetX;
                        float y = pos.Vector.Y;
                        for (int k = 0; k < 3; k++) {
                            cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[23].layer);
                            mpHUDFont->text(x + mSlopeStylePlaceInfo[k].scoreOffsetX, y,
                                            mSlopeStylePlaceInfo[k].scoreText);
                            y += lineHeight;
                        }
                        t2Vector half(scale.Vector.X * 0.5f, scale.Vector.Y * 0.5f);
                        for (int k = 0; k < 3; k++) {
                            char name[16];
                            if (mSlopeStylePlaceInfo[k].aiIndex < 0) {
                                cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[23].layer);
                                name[0] = k + '1';
                                name[1] = 0;
                                mpHUDFont->setScale(scale);
                                mpHUDFont->text(pos.Vector.X, pos.Vector.Y, name);
                                float width = mpHUDFont->textExtent(mpHUDFont->Scale.Vector.X, mpHUDFont->Scale.Vector.Y, name, 0,
                                                                    false);
                                mpHUDFont->setScale(half);
                                mpHUDFont->text(pos.Vector.X + 1.0f + width, pos.Vector.Y + cfm_sav::FE_HUD_SlopeStyle_kSSPlayerRankOrdinalOffsetY, places[k]);
                            } else {
                                cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[23].layer);
                                mpHUDFont->setScale(scale);
                                cBECharacterInterface* character =
                                    static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
                                strcpy(name, character->getShortName(mSlopeStylePlaceInfo[k].aiIndex));
                                name[3] = 0;
                                mpHUDFont->text(pos.Vector.X, pos.Vector.Y, name);
                                t2Vector boxPos(pos.Vector.X, pos.Vector.Y);
                                t2Vector boxSize((x - pos.Vector.X) + mMaxScoreTextWidth, lineHeight);
                                tARGB boxColour = kSSPlayerRankBoxColour;
                                cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[23].layer - 1);
                                renderQuad(boxPos, boxSize, one, boxColour);
                            }
                            pos.Vector.Y += lineHeight;
                        }
                    }
                    if (flags & 0x20) {
                        char goal[32];
                        sprintf(goal, D_0046EB50, SSXApp->getGameManager()->uiPointTarget);
                        float frame = info->pointChallengeSuccessAnimFrame;
                        t2Vector* scaleMul = 0;
                        t2Vector pop;
                        if (frame > 0.0f) {
                            scaleMul = &pop;
                            float s = popScale(frame, 0.2f);
                            pop = t2Vector(s, s);
                        }
                        // The goal turns the success colour once the challenge is beaten.
                        tARGB colour = kPtChallengeSuccessColour;
                        renderText(mpHUDFont, defs, 23, goal, i, scaleMul, 0, info->beatPointChallenge ? &colour : 0);
                    }
                    if ((flags & 0x8000001) == 0x8000001) {
                        cRider* opponent;
                        if (AI()->getNumPlayers() >= 2) {
                            opponent = AI()->getPlayer(1 - info->playerID);
                        } else {
                            opponent = AI()->getComputer(0);
                        }
                        int diff = opponent->getMetrix()->getTotals().TotalPoints -
                                   rider->getMetrix()->getTotals().TotalPoints;
                        tARGB colour = kOppPointDiffAheadColour;
                        if (diff < -5000) {
                            colour = kOppPointDiffBehindColour;
                        } else if (diff < 1) {
                            colour = kOppPointDiffJustBehindColour;
                        }
                        renderText(mpHUDFont, defs, kHUD_OppScorePointDiffTitle, D_0046EB60, i, 0, 0, &colour);
                        char value[32];
                        if (diff >= 0) {
                            sprintf(value, D_004A2298, diff);
                        } else {
                            sprintf(value, D_004A2138, diff);
                        }
                        renderText(mpHUDFont, defs, kHUD_OppScorePointDiffValue, value, i, 0, 0, &colour);
                    }
                }
                break;
            case kHFX_BuildUber:
                if (flags & 0x200000) {
                    if (data != 0) {
                        mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                        float lo = 0.0f;
                        float hi = 0.11111111f;
                        for (signed char k = 0; k < data; k++) {
                            t2Vector bkgdScale = one;
                            if (t < lo) {
                                break;
                            }
                            int layer = 0;
                            if (t < hi && lo <= t) {
                                float grow = (hi - t) * 1.8001313f + 1.0f;
                                layer = 2;
                                bkgdScale.Vector.X *= grow;
                                bkgdScale.Vector.Y *= grow;
                            }
                            t2Vector scale = bkgdScale;
                            letter = k + 1;
                            renderUberChar(defs, info, i, k, scale, bkgdScale, keUberCharState_UberLocked, layer);
                            lo = hi;
                            hi += 0.11111111f;
                        }
                        mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    }
                }
                break;
            case kHFX_TrickName:
                if (flags & 0x4000) {
                    renderMultiText(mpFEFont, defs, 29, str, i, 0);
                }
                break;
            case kHFX_StyleLabel:
                if (numViews == 1 && (flags & 0x4000000)) {
                    renderText(mpFEFont, defs, kHUD_TrickStyle, str, i, 0, 0);
                }
                break;
            case kHFX_CheckpointTime:
            case kHFX_SplitTime:
                if (flags & 4) {
                    if (mEventStateHFX == 0x50) {
                        float grow = 1.0f;
                        if (t < 0.5f) {
                            t += t;
                            grow = popScale(t, 0.1f);
                        }
                        int elem = kHUD_TimeBonusText;
                        tARGB colour = kRiderStatusValueMsgColour;
                        cTextureElement* texture = mpGenTexElem[7];
                        int time = fx->DisplayInt;
                        if (fx->ID == kHFX_SplitTime) {
                            texture = mpGenTexElem[6];
                            colour = kOppPointDiffAheadColour;
                            elem = kHUD_CheckpointText;
                            if (time < 0) {
                                colour = kOppPointDiffBehindColour;
                            }
                        }
                        const tHUDDef* def = &defs[elem];
                        t2Vector at;
                        t2Vector pos;
                        t2Vector size;
                        t2Vector scale;
                        tARGB elemColour;
                        def->getPos(pos);
                        def->getSize(size, texture);
                        def->getScale(scale);
                        scale.Vector.X *= grow;
                        scale.Vector.Y *= grow;
                        size.Vector.X *= scale.Vector.X;
                        size.Vector.Y *= scale.Vector.Y;
                        calcElemPos(at, pos, size, one, def->pivotX, def->pivotY, i);
                        def->getColour(elemColour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(def->layer);
                        renderBitmap(texture, at, size, one, elemColour);
                        int sign = 4;
                        if (time < 0) {
                            time = -time;
                            sign = 2;
                        }
                        int hours = time / 3600;
                        time %= 3600;
                        int mins = time / 60;
                        int secs = time % 60;
                        at.Vector.X += size.Vector.X * 0.5f;
                        at.Vector.Y += size.Vector.Y;
                        scale.Vector.X *= cfm_sav::FE_HUD_GeneralStatus_kRiderStatusValueMsgScaleMult;
                        scale.Vector.Y *= cfm_sav::FE_HUD_GeneralStatus_kRiderStatusValueMsgScaleMult;
                        renderTime(hours, mins, secs, 0, sign, at, scale, colour, 0, -1, 0);
                    }
                }
                break;
            case kHFX_SplitPoints:
                if (flags & 2) {
                    if (mEventStateHFX != 0x50) {
                        break;
                    }
                    float grow = 1.0f;
                    if (t < 0.5f) {
                        t += t;
                        grow = popScale(t, 0.1f);
                    }
                    t2Vector at;
                    t2Vector pos;
                    t2Vector size;
                    t2Vector scale;
                    tARGB elemColour;
                    defs[kHUD_CheckpointText].getPos(pos);
                    defs[kHUD_CheckpointText].getSize(size, mpGenTexElem[6]);
                    defs[kHUD_CheckpointText].getScale(scale);
                    scale.Vector.X *= grow;
                    scale.Vector.Y *= grow;
                    size.Vector.X *= scale.Vector.X;
                    size.Vector.Y *= scale.Vector.Y;
                    calcElemPos(at, pos, size, one, defs[kHUD_CheckpointText].pivotX, defs[kHUD_CheckpointText].pivotY, i);
                    defs[kHUD_CheckpointText].getColour(elemColour);
                    cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_CheckpointText].layer);
                    renderBitmap(mpGenTexElem[6], at, size, one, elemColour);
                    at.Vector.X += size.Vector.X * 0.5f;
                    at.Vector.Y += size.Vector.Y;
                    scale.Vector.X *= cfm_sav::FE_HUD_GeneralStatus_kRiderStatusValueMsgScaleMult;
                    scale.Vector.Y *= cfm_sav::FE_HUD_GeneralStatus_kRiderStatusValueMsgScaleMult;
                    int points = fx->DisplayInt;
                    char buf[32];
                    tARGB colour = kOppPointDiffAheadColour;
                    if (points >= 0) {
                        colour = kOppPointDiffBehindColour;
                        sprintf(buf, D_004A2298, points);
                    } else {
                        sprintf(buf, D_004A2138, points);
                    }
                    mpHUDFont->setScale(scale);
                    mpHUDFont->Color = colour;
                    mpHUDFont->centertext(at.Vector.X, at.Vector.Y, buf);
                    mpHUDFont->setScale(one);
                }
                break;
            case kHFX_Frag:
                if (flags & 0x100000) {
                    if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_Frag) {
                        t2Vector pos;
                        t2Vector size;
                        t2Vector scale;
                        t2Vector at;
                        tARGB colour;
                        defs[kHUD_Frag].getPos(pos);
                        defs[kHUD_Frag].getSize(size, mpGenTexElem[1]);
                        defs[kHUD_Frag].getScale(scale);
                        calcElemPos(at, pos, size, scale, defs[kHUD_Frag].pivotX, defs[kHUD_Frag].pivotY, i);
                        defs[kHUD_Frag].getColour(colour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_Frag].layer);
                        renderBitmap(mpGenTexElem[1], at, size, scale, colour);
                    }
                }
                break;
            case kHFX_WrongWay:
                if (flags & 0x100000) {
                    if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_WrongWay) {
                        t2Vector pos;
                        t2Vector size;
                        t2Vector scale;
                        t2Vector at;
                        tARGB colour;
                        defs[kHUD_WrongWay].getPos(pos);
                        defs[kHUD_WrongWay].getSize(size, mpGenTexElem[25]);
                        defs[kHUD_WrongWay].getScale(scale);
                        calcElemPos(at, pos, size, scale, defs[kHUD_WrongWay].pivotX, defs[kHUD_WrongWay].pivotY, i);
                        defs[kHUD_WrongWay].getColour(colour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_WrongWay].layer);
                        renderBitmap(mpGenTexElem[25], at, size, scale, colour);
                    }
                }
                break;
            case kHFX_EarnMonsterTrick:
                if (flags & 0x100000) {
                    if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_MonsterTrick) {
                        t2Vector pos;
                        t2Vector size;
                        t2Vector scale;
                        t2Vector at;
                        tARGB colour;
                        defs[kHUD_MonsterTrick].getPos(pos);
                        defs[kHUD_MonsterTrick].getSize(size, mpGenTexElem[24]);
                        defs[kHUD_MonsterTrick].getScale(scale);
                        calcElemPos(at, pos, size, scale, defs[kHUD_MonsterTrick].pivotX, defs[kHUD_MonsterTrick].pivotY, i);
                        defs[kHUD_MonsterTrick].getColour(colour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_MonsterTrick].layer);
                        renderBitmap(mpGenTexElem[24], at, size, scale, colour);
                    }
                }
                break;
            case kHFX_EarnPoints:
            case kHFX_EarnRepeatPoints:
                if (flags & 0x4000000) {
                    if (!(flags & 0x200)) {
                        bool repeat = fx->ID == kHFX_EarnRepeatPoints;
                        mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                        int elem = kHUD_EarnPts;
                        float grow = 1.0f;
                        tRect rect;
                        tARGB colour;
                        t2Vector scale;
                        if (repeat) {
                            elem = kHUD_EarnRepPts;
                        }
                        if (t >= cfm_sav::FE_HUD_Trick_kEarnPointsCashSizeUpAnimFrameEnd) {
                            renderText(mpHUDFont, defs, elem, kHUD_TotalPts, t, str, i, 0, 0, 0, &rect, 127, 127);
                        } else {
                            float u = t * 4.827374f;
                            colour = kLandTrickPointColourPeak;
                            grow = popScale(u, 0.2f);
                            if (repeat) {
                                colour = kLandRepeatTrickPointColourPeak;
                            }
                            scale.Vector.X = grow;
                            scale.Vector.Y = grow;
                            renderText(mpHUDFont, defs, elem, kHUD_TotalPts, t, str, i, &scale, 0, &colour, &rect, 127,
                                       127);
                        }
                        float alpha = 1.0f;
                        t2Vector scaleMul(grow, grow);
                        if (t > 1.0f) {
                            alpha = 0.0f;
                        } else if (t > 0.0f) {
                            alpha -= t;
                        }
                        t2Vector centre(rect.X + rect.W * 0.5f, rect.Y + rect.H * 0.5f);
                        renderTrickLevel(defs, data, i, &centre, &scaleMul, alpha);
                        mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    }
                }
                break;
            case kHFX_EarnComboPoints:
                if (flags & 0x4000000) {
                    if (!(flags & 0x200)) {
                        mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                        tARGB colour;
                        defs[kHUD_EarnCombo].getColour(colour);
                        float grow = 1.0f;
                        if (t < 0.3f) {
                            float u = t * 3.3333333f;
                            colour = kEarnBonusConfirmAnimColour;
                            grow = popScale(u, 0.2f);
                        }
                        t2Vector scale(grow, grow);
                        char buf[32];
                        sprintf(buf, D_004A22A0, str);
                        tRect rect;
                        renderText(mpHUDFont, defs, kHUD_EarnCombo, kHUD_TotalPts, t, buf, i, &scale, 0, &colour,
                                   &rect, 127, 127);
                        if (t < 0.6f) {
                            if (t > 0.3f) {
                                colour.A *= 1.0f - (t - 0.3f) * 3.3333333f;
                            }
                            t2Vector offset(0.0f, -rect.H);
                            sprintf(buf, D_0046EB70, data);
                            renderText(mpHUDFont, defs, kHUD_EarnCombo, buf, i, &scale, &offset, &colour, &rect);
                        }
                        mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    }
                }
                break;
            case kHFX_EarnComboCash:
                if (flags & 0x4000000) {
                    if (flags & 0x200) {
                        mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                        tARGB colour;
                        defs[kHUD_EarnCombo].getColour(colour);
                        float grow = 1.0f;
                        if (t < 0.3f) {
                            float u = t * 3.3333333f;
                            colour = kEarnBonusConfirmAnimColour;
                            grow = popScale(u, 0.2f);
                        }
                        t2Vector scale(grow, grow);
                        char buf[32];
                        tRect rect;
                        renderText(mpHUDFont, defs, kHUD_EarnCombo, kHUD_TotalPts, t, getDollarString(fx->DisplayInt),
                                   i, &scale, 0, &colour, &rect, 127, 127);
                        if (t < 0.6f) {
                            if (t > 0.3f) {
                                colour.A *= 1.0f - (t - 0.3f) * 3.3333333f;
                            }
                            sprintf(buf, D_0046EB70, data);
                            t2Vector offset(0.0f, -rect.H);
                            renderText(mpHUDFont, defs, kHUD_EarnCombo, buf, i, &scale, &offset, &colour, &rect);
                        }
                        mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    }
                }
                break;
            case kHFX_PotentialComboPoints:
                if (flags & 0x4000000) {
                    float grow = 1.0f;
                    tARGB colour = kComboIncreaseAnimColour;
                    const tARGB* colourPtr = 0;
                    float u = fx->getAnimPercent();
                    if (u < grow) {
                        colourPtr = &colour;
                        grow = popScale(u, 0.2f);
                    }
                    t2Vector scale(grow, grow);
                    t2Vector countScale(kComboCountScaleX * grow, kComboCountScaleY * grow);
                    tRect rect;
                    char buf[32];
                    t2Vector offset;
                    int alignX;
                    if (data >= 2) {
                        sprintf(buf, D_004A22B0, data);
                        offset.Vector.X = kComboCountOffsetX;
                        offset.Vector.Y = kComboCountOffsetY;
                        renderText(mpHUDFont, defs, 13, buf, i | 2, &countScale, &offset,
                                   colourPtr, &rect, 1, 0);
                        alignX = -1;
                        tARGB iconColour;
                        t2Vector pos;
                        t2Vector at;
                        t2Vector size(rect.H, rect.H);
                        defs[13].getPos(pos);
                        defs[13].getColour(iconColour);
                        offset.Vector.X += kComboIconGap - rect.W;
                        offset.Vector.Y = 0.0f;
                        if (i) {
                            pos.Vector.X = 640.0f - pos.Vector.X;
                        }
                        pos.Vector.X += offset.Vector.X;
                        calcElemPos(at, pos, size, one, 1, 0, 0);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[13].layer);
                        renderBitmap(mpGenTexElem[9], at, size, one, iconColour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[13].layer + 1);
                        switch (extra) {
                        case 3:
                            renderBitmap(mpGenTexElem[10], at, size, one, iconColour);
                            break;
                        case 2:
                            renderBitmap(mpGenTexElem[11], at, size, one, iconColour);
                            break;
                        case 1:
                            renderBitmap(mpGenTexElem[12], at, size, one, iconColour);
                            break;
                        case 0:
                            renderBitmap(mpGenTexElem[13], at, size, one, iconColour);
                            break;
                        }
                    } else {
                        alignX = 0;
                    }
                    sprintf(buf, D_004A22C0, str);
                    renderText(mpHUDFont, defs, 13, buf, static_cast<signed char>(i | 2),
                               &scale, 0, colourPtr, &rect, alignX, -1);
                    offset.Vector.Y = -rect.H;
                    offset.Vector.X = 0.0f;
                    renderText(mpHUDFont, defs, 13, D_004A22C8, static_cast<signed char>(i | 2),
                               &scale, &offset, colourPtr, &rect, alignX, -1);
                    if (data == 1) {
                        tARGB iconColour;
                        t2Vector pos;
                        t2Vector at;
                        t2Vector size(rect.H * 2.4f, rect.H * 2.4f);
                        defs[13].getPos(pos);
                        defs[13].getColour(iconColour);
                        offset.Vector.X += kComboSingleIconGap - rect.W * 0.5f;
                        offset.Vector.Y = 0.0f;
                        if (i) {
                            pos.Vector.X = 640.0f - pos.Vector.X;
                        }
                        pos.Vector.X += offset.Vector.X;
                        calcElemPos(at, pos, size, one, 1, 0, 0);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[13].layer);
                        renderBitmap(mpGenTexElem[9], at, size, one, iconColour);
                        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[13].layer + 1);
                        switch (extra) {
                        case 3:
                            renderBitmap(mpGenTexElem[10], at, size, one, iconColour);
                            break;
                        case 2:
                            renderBitmap(mpGenTexElem[11], at, size, one, iconColour);
                            break;
                        case 1:
                            renderBitmap(mpGenTexElem[12], at, size, one, iconColour);
                            break;
                        case 0:
                            renderBitmap(mpGenTexElem[13], at, size, one, iconColour);
                            break;
                        }
                    }
                }
                break;
            case kHFX_PotentialBonusPoints:
                if (flags & 0x4000000) {
                    float grow = 1.0f;
                    tARGB colour = kBonusIncreaseAnimColour;
                    const tARGB* colourPtr = 0;
                    float u = fx->getAnimPercent();
                    if (u < grow) {
                        colourPtr = &colour;
                        grow = popScale(u, 0.2f);
                    }
                    t2Vector scale(grow, grow);
                    char buf[32];
                    sprintf(buf, D_004A22C0, str);
                    renderText(mpHUDFont, defs, kHUD_BonusPotential, buf, i, &scale, 0, colourPtr);
                    cTextureElement* texture = mpGenTexElem[23];
                    t2Vector at;
                    t2Vector pos;
                    t2Vector size;
                    t2Vector elemScale;
                    tARGB elemColour;
                    defs[kHUD_BonusPotentialDesc].getPos(pos);
                    defs[kHUD_BonusPotentialDesc].getSize(size, texture);
                    defs[kHUD_BonusPotentialDesc].getScale(elemScale);
                    elemScale.Vector.X *= grow;
                    elemScale.Vector.Y *= grow;
                    size.Vector.X *= elemScale.Vector.X;
                    size.Vector.Y *= elemScale.Vector.Y;
                    calcElemPos(at, pos, size, one, defs[kHUD_BonusPotentialDesc].pivotX, defs[kHUD_BonusPotentialDesc].pivotY, i);
                    if (colourPtr != 0) {
                        elemColour = *colourPtr;
                    } else {
                        defs[kHUD_BonusPotentialDesc].getColour(elemColour);
                    }
                    cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[15].layer);
                    renderBitmap(texture, at, size, one, elemColour);
                }
                break;
            case kHFX_LosePoints:
            case kHFX_LoseComboBonusPoints:
            case kHFX_LoseBonusPoints:
                if (flags & 0x4000000) {
                    int elem = kHUD_LosePts0;
                    if (fx->ID == kHFX_LoseComboBonusPoints) {
                        elem = 13;
                    } else if (fx->ID == kHFX_LoseBonusPoints) {
                        elem = kHUD_BonusPotential;
                    }
                    mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                    const tHUDDef* from = &defs[elem];
                    float t2 = t * t;
                    t2Vector fromPos;
                    t2Vector toPos;
                    from->getPos(fromPos);
                    defs[kHUD_LosePts1].getPos(toPos);
                    float width = mpHUDFont->textExtent(mpHUDFont->Scale.Vector.X, mpHUDFont->Scale.Vector.Y, str, 0, false);
                    t2Vector fromAt;
                    t2Vector toAt;
                    calcElemPos(fromAt, fromPos, t2Vector(width, 0.0f), one, from->pivotX, from->pivotY, i);
                    calcElemPos(toAt, toPos, t2Vector(width, 0.0f), one, defs[kHUD_LosePts1].pivotX, defs[kHUD_LosePts1].pivotY, i);
                    t2Vector at = (toAt - fromAt) * t2 + fromAt;
                    t4Vector fromColour;
                    t4Vector toColour;
                    from->getColour(fromColour);
                    defs[kHUD_LosePts1].getColour(toColour);
                    t4Vector colour = (toColour - fromColour) * t + fromColour;
                    mpHUDFont->Color = tARGB(colour.Vector.W, colour.Vector.X, colour.Vector.Y, colour.Vector.Z);
                    t2Vector fromScale;
                    t2Vector toScale;
                    from->getScale(fromScale);
                    defs[kHUD_LosePts1].getScale(toScale);
                    t2Vector scale = (toScale - fromScale) * t + fromScale;
                    mpHUDFont->setScale(scale);
                    cGraphicsMan::TheGraphicsMan->SetDrawLayer(from->layer);
                    renderExplodeText(str, t, mpHUDFont, at.Vector.X, at.Vector.Y);
                    mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                }
                break;
            case kHFX_PotentialPoints:
                if (flags & 0x4000000) {
                    t2Vector scale(1.0f, 1.0f);
                    float frame = info->potentialTrickLevelChangeAnimFrame;
                    if (frame >= 0.0f) {
                        float grow = popScale(frame, 0.2f);
                        scale.Vector.X = grow;
                        scale.Vector.Y = grow;
                    }
                    renderText(mpHUDFont, defs, kHUD_PotentialPts, str, i, 0, 0);
                    renderTrickLevel(defs, data, i, 0, &scale, 1.0f);
                }
                break;
            case kHFX_TrickMultiplier:
                if (flags & 0x4000000) {
                    char buf[16];
                    sprintf(buf, D_004A22D8, str);
                    if (t < 1.0f) {
                        tARGB colour = kTrickMultAnimColour;
                        float grow = popScale(t, 0.15f);
                        t2Vector scale(grow, grow);
                        renderText(mpHUDFont, defs, kHUD_TrickMultiplier, buf, i, &scale, 0, &colour);
                    } else {
                        renderText(mpHUDFont, defs, kHUD_TrickMultiplier, buf, i, 0, 0);
                    }
                }
                break;
            case kHFX_EarnAirTimePoints:
                bonusLabel = D_004A22E0;
                break;
            case kHFX_EarnLongRailPoints:
                bonusLabel = D_0046EB80;
                break;
            case kHFX_EarnLongPressPoints:
                bonusLabel = D_0046EB90;
                break;
            case kHFX_EarnLongHandplantPoints:
                bonusLabel = D_0046EBA0;
                break;
            case kHFX_EarnLongGrabPoints:
                bonusLabel = D_0046EBB0;
                break;
            case kHFX_EarnCollectible:
                collectT = t;
                if (flags & 0x100000) {
                    if (info->renderCenterAreaDisplay == tHUDRiderInfo::keRenderCenterAreaDisplay_EarnCollectible) {
                        char buf[32];
                        sprintf(buf, D_0046EBC0, getDollarString(fx->DisplayInt));
                        renderText(mpHUDFont, defs, kHUD_EarnCollectible, buf, i, 0, 0);
                    }
                }
                break;
            case kHFX_AirUber:
                if (flags & 0x200000) {
                    if (info->uberSpinFrame < 0.0f) {
                        break;
                    }
                    mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                    signed char k = letter;
                    t2Vector bkgdScale = one;
                    int end = letter + data;
                    bkgdScale.Vector.X *= (info->uberSpinFrame - 0.5f) + (info->uberSpinFrame - 0.5f);
                    for (; k < end; k++) {
                        t2Vector scale = one;
                        renderUberChar(defs, info, i, k, scale, bkgdScale, keUberCharState_UberInProgress, 0);
                    }
                    mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    letter = end;
                }
                break;
            case kHFX_EarnWipeoutRecover:
                renderText(mpFEFont, defs, kHUD_WipeOutRecoverMsg, D_0046EBD0, i, 0, 0);
                recovered = 1;
                wipeFrame = t;
                wipeFill = 1.0f;
                break;
            case kHFX_WipeoutRecover:
                if (wipeFrame < 0.0f) {
                    wipeFrame = 0.0f;
                    wipeFill = t;
                }
                break;
            case kHFX_TotalCash:
                if (flags & 0x100) {
                    if (cashT < 0.0f) {
                        renderText(mpHUDFont, defs, 56, getDollarString(fx->DisplayInt), i, 0, 0);
                    } else {
                        t2Vector scale(cashScale, cashScale);
                        tARGB colour = kLandTrickPointColourPeak;
                        renderText(mpHUDFont, defs, 56, getDollarString(fx->DisplayInt), i, &scale, 0, &colour);
                    }
                }
                break;
            case kHFX_EarnBonusCash:
            case kHFX_EarnTrickPointCash:
                if (flags & 0x4000000) {
                    if (flags & 0x200) {
                        mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                        if (t >= cfm_sav::FE_HUD_Trick_kEarnPointsCashSizeUpAnimFrameEnd) {
                            renderText(mpHUDFont, defs, kHUD_PotentialPts, 56, t, getDollarString(fx->DisplayInt), i,
                                       0, 0, 0, 0, 127, 127);
                        } else {
                            float u = t * 4.827374f;
                            tARGB colour = kLandTrickPointColourPeak;
                            float grow = popScale(u, 0.2f);
                            t2Vector scale(grow, grow);
                            renderText(mpHUDFont, defs, kHUD_PotentialPts, 56, t, getDollarString(fx->DisplayInt), i,
                                       &scale, 0, &colour, 0, 127, 127);
                        }
                        mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
                    }
                }
                break;
            }
        }

        if (bonusLabel && numViews == 1 && (flags & 0x4000000)) {
            renderText(mpFEFont, defs, kHUD_Bonus, bonusLabel, i, 0, 0);
        }
        if (wipeFrame >= 0.0f) {
            float grow = 1.0f;
            if (wipeFrame < cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverSuccessMeterScaleMultEndFrame) {
                float u = wipeFrame * 3.3330898f;
                grow = cSinCosTable::gSinCosTable[static_cast<int>(u * 12.566371f * (256.0f / EA::Math::kPi)) & 0x1FF] *
                           cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverSuccessMeterScaleMultChangeMax * (1.0f - u * u) +
                       1.0f;
            }
            float alpha = 1.0f;
            if (wipeFrame > cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverSuccessMeterFadeOutEndFrame) {
                alpha = 0.0f;
            } else if (wipeFrame > cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverSuccessMeterFadeOutStartFrame) {
                alpha = 1.0f - (wipeFrame - cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverSuccessMeterFadeOutStartFrame) * 4.9981575f;
            }
            t2Vector scale(grow, grow);
            renderWipeoutMeter(defs, wipeoutBar, wipeFill, i, !recovered && (flags & 0x1000000), scale, alpha);
        }
        if (flags & 0x200000) {
            int glowLayer = defs[5].layer - 1;
            bool glowing = info->uberGlowFrame >= 0.0f;
            {
                t2Vector at;
                t2Vector pos;
                t2Vector size;
                tARGB colour;
                defs[3].getPos(pos);
                defs[3].getSize(size, mpSphereElem);
                if (glowing) {
                    colour = info->uberGlowColour;
                    float frame = info->uberGlowFrame;
                    if (frame < 1.0f) {
                        size.Vector.X *= frame;
                    } else {
                        size.Vector.X *= 2.0f - frame;
                    }
                } else {
                    defs[3].getColour(colour);
                }
                calcElemPos(at, pos, size, one, defs[3].pivotX, defs[3].pivotY, i);
                cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[3].layer);
                renderBitmap(mpSphereElem, at, size, one, colour);
                at.Vector.X -= cfm_sav::FE_HUD_Boost_kUberBoostGlobeGlowSizeOffset;
                at.Vector.Y -= cfm_sav::FE_HUD_Boost_kUberBoostGlobeGlowSizeOffset;
                size.Vector.X += 34.001957f;
                size.Vector.Y += 34.001957f;
                if (info->uberGlowFrame >= 0.0f) {
                    cGraphicsMan::TheGraphicsMan->SetDrawLayer(glowLayer);
                    renderGlow(info->uberGlowColour, at, size, info->uberGlowFrame, 1.0f, 1.0f, cfm_sav::FE_HUD_Boost_kUberGlowAlphaMin, cfm_sav::FE_HUD_Boost_kUberGlowAlphaMax);
                }
            }
            tARGB colour;
            tRect rect;
            if (glowing) {
                colour = info->uberGlowColour;
            } else {
                defs[4].getColour(colour);
            }
            renderBar(1.0f, cashScale, 1.0f, defs, 4, 0, uberBar, colour, i, &rect);
            if (info->uberGlowFrame >= 0.0f) {
                t2Vector rectPos(rect.X, rect.Y);
                t2Vector rectSize(rect.W, rect.H);
                cGraphicsMan::TheGraphicsMan->SetDrawLayer(glowLayer);
                renderGlow(info->uberGlowColour, rectPos, rectSize, info->uberGlowFrame, cfm_sav::FE_HUD_Boost_kBoostBarUberCoilScaleX, cfm_sav::FE_HUD_Boost_kBoostBarUberCoilScaleY, cfm_sav::FE_HUD_Boost_kUberGlowAlphaMin,
                           cfm_sav::FE_HUD_Boost_kUberGlowAlphaMax);
            }
            int set;
            if (glowing) {
                colour = info->uberGlowColour;
                set = 3;
            } else {
                defs[5].getColour(colour);
                set = 1;
            }
            renderBar(1.0f, cashScale, 1.0f, defs, 5, set, uberBar, colour, i, &rect);
            if (info->uberGlowFrame >= 0.0f) {
                t2Vector rectPos(rect.X, rect.Y);
                t2Vector rectSize(rect.W, rect.H);
                cGraphicsMan::TheGraphicsMan->SetDrawLayer(glowLayer);
                renderGlow(info->uberGlowColour, rectPos, rectSize, info->uberGlowFrame, cfm_sav::FE_HUD_Boost_kBoostBarUberStemScaleX, cfm_sav::FE_HUD_Boost_kBoostBarUberStemScaleY, cfm_sav::FE_HUD_Boost_kUberGlowAlphaMin,
                           cfm_sav::FE_HUD_Boost_kUberGlowAlphaMax);
            }
            if (letter < 9) {
                mpHUDFont->setShadowOffset(t2Vector(0.0f, 0.0f));
                for (signed char k = letter; k < 9; k++) {
                    t2Vector scale = one;
                    renderUberChar(defs, info, i, k, scale, one, keUberCharState_Unlit, 0);
                }
                mpHUDFont->setShadowOffset(t2Vector(2.0f, 2.0f));
            }
            if ((flags & 0x3000000) == 0x3000000) {
                t2Vector helpPos;
                t2Vector helpScale;
                tARGB helpColour;
                defs[kHUD_UberHelpText].getPos(helpPos);
                defs[kHUD_UberHelpText].getScale(helpScale);
                defs[kHUD_UberHelpText].getColour(helpColour);
                drawTextPictLine(&mTextUberHelp, helpPos, helpScale, helpColour, defs[kHUD_UberHelpText].pivotX, defs[kHUD_UberHelpText].pivotY);
            }
        }
        if ((flags & 1) && info->currRank >= 0) {
            renderRank(defs, info, i);
        }
        if (flags & 0x8000) {
            renderSpeed(defs, rider, i);
        }
        if (flags & 0x10000000) {
            t2Vector pos;
            t2Vector size;
            t2Vector scale;
            t2Vector at;
            tARGB colour;
            defs[kHUD_Switch].getPos(pos);
            defs[kHUD_Switch].getSize(size, mpSwitchElem);
            defs[kHUD_Switch].getScale(scale);
            calcElemPos(at, pos, size, scale, defs[kHUD_Switch].pivotX, defs[kHUD_Switch].pivotY, i);
            defs[kHUD_Switch].getColour(colour);
            if (rider->IsRidingFakie == rider->IsGoofyStance) {
                colour.A *= 0.2f;
            }
            cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_Switch].layer);
            renderBitmap(mpSwitchElem, at, size, scale, colour);
        }
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(cBE::getBE()->getInterface(kInt_Network));
        int showTracker = 1;
        if (network->getIsNetworkGame() && rider->isLocal()) {
            showTracker = (static_cast<int>(flags) >> 6) & 1;
        }
        if (showTracker) {
            if (numViews < 2) {
                info->riderPart.renderProgress(rider);
            } else {
                info->riderPart.renderTracker(rider, i != 0);
            }
        }
        if (flags & 0x80) {
            renderSectionStatus(collectT, defs, rider, i);
        }
        if (flags & 0x403C00) {
            if (flags & 0x400000) {
                renderMissionIndicator(defs);
            }
            cWScriptMan* wscript = cWScriptMan::getTheWScriptMan();
            int elem = kHUD_MissionMeter1;
            char buf[128];
            if (flags & 0x400) {
                if (wscript->getNumPointsGoal() >= 0) {
                    sprintf(buf, D_0046EBE0, wscript->getNumPointsGoal());
                    renderText(mpHUDFont, defs, elem++, buf, 0, 0, 0);
                }
            }
            if (flags & 0x800) {
                sprintf(buf, D_0046EBF0, wscript->getCountCurr(), wscript->getCountMax());
                renderText(mpHUDFont, defs, elem++, buf, 0, 0, 0);
            }
            if (flags & 0x1000) {
                float height = wscript->getHeightCurr();
                int metres = static_cast<int>(height * 0.01f);
                sprintf(buf, D_0046EC00, metres, static_cast<int>((height * 0.01f - metres) * 100.0f + 0.5f));
                renderText(mpHUDFont, defs, elem, buf, 0, 0, 0);
            }
            if (flags & 0x2000) {
                gGenTrickName(buf, wscript->getTrickCurr(), 0x80);
                t2Vector size;
                t2Vector pos;
                t2Vector scale;
                char lines[5][50];
                defs[kHUD_MissionTrick].getSize(size, 0);
                defs[kHUD_MissionTrick].getPos(pos);
                defs[kHUD_MissionTrick].getScale(scale);
                mpHUDFont->setScale(scale);
                const char* text = buf;
                signed char numLines = 0;
                do {
                    text = mpHUDFont->textSmartLimit(mpHUDFont->Scale.Vector.X, text, size.Vector.X, lines[numLines], 50);
                    numLines++;
                } while (text);
                tARGB colour;
                defs[kHUD_MissionTrick].getColour(colour);
                mpHUDFont->Color = colour;
                cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_MissionTrick].layer);
                float lineHeight = mpHUDFont->getMaxCharHeight() * scale.Vector.Y;
                float y = calcElemPosY(pos.Vector.Y, lineHeight * numLines, 1.0f, defs[kHUD_MissionTrick].pivotY);
                for (signed char k = 0; k < numLines; k++) {
                    float width = mpHUDFont->textExtent(mpHUDFont->Scale.Vector.X, mpHUDFont->Scale.Vector.Y, lines[k], 0, false);
                    float x = calcElemPosX(pos.Vector.X, width, 1.0f, defs[kHUD_MissionTrick].pivotX, 0);
                    mpHUDFont->text(x, y, lines[k]);
                    y += lineHeight;
                }
                mpHUDFont->setScale(one);
            }
        }
    }

    switch (mEventStateHFX) {
    case 8: {
        cTextureElement* texture = mpCountdownElements[0];
        t2Vector pos;
        t2Vector size;
        t2Vector scale;
        t2Vector at;
        tARGB colour;
        defs[kHUD_CountGo].getPos(pos);
        defs[kHUD_CountGo].getSize(size, texture);
        defs[kHUD_CountGo].getScale(scale);
        float grow = mEventStateFrame * 0.6f + 0.4f;
        size.Vector.X *= grow;
        size.Vector.Y *= grow;
        calcElemPos(at, pos, size, scale, defs[kHUD_CountGo].pivotX, defs[kHUD_CountGo].pivotY, 0);
        defs[kHUD_CountGo].getColour(colour);
        colour.A = 1.0f - (mEventStateFrame - 0.6f) * 1.6666666f;
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[kHUD_CountGo].layer);
        renderBitmap(texture, at, size, scale, colour);
        break;
    }
    case 0x3A: {
        float frame = mEventStateFrame;
        float alpha = 1.0f;
        if (frame > 0.6f) {
            alpha = 1.0f - (frame - 0.6f) * 1.6666666f;
        }
        float grow = frame * 0.6f + 0.4f;
        t2Vector scale(grow, grow);
        tARGB colour;
        defs[kHUD_MissionSuccessText].getColour(colour);
        colour.A *= alpha;
        renderText(mpHUDFont, defs, kHUD_MissionSuccessText, D_0046EC18, 0, &scale, 0, &colour);
        if (mEventStateData > 0) {
            defs[kHUD_MissionSuccessText + 1].getColour(colour);
            colour.A *= alpha;
            renderText(mpHUDFont, defs, kHUD_MissionSuccessText + 1, getDollarString(mEventStateData), 0, &scale, 0,
                       &colour);
        }
        break;
    }
    case 0x50: {
        int ticks = SSXApp->getGame()->getAI()->getCountdownTicksLeft();
        if (ticks > 0) {
            int part = ticks % 60;
            float alpha = 1.0f;
            int number = (part != 0) + ticks / 60;
            float frame = part * 0.016666668f;
            cTextureElement* texture = mpCountdownElements[number];
            if (frame < 0.1f) {
                alpha = frame * 10.0f;
            } else if (frame > 0.6f) {
                alpha = 1.0f - (frame - 0.6f) * 1.6666666f;
            }
            const tHUDDef* def = &defs[number + kHUD_CountGo];
            t2Vector pos;
            t2Vector size;
            t2Vector scale;
            t2Vector at;
            tARGB colour;
            def->getPos(pos);
            def->getSize(size, texture);
            def->getScale(scale);
            float grow = frame * 0.6f + 0.4f;
            size.Vector.X *= grow;
            size.Vector.Y *= grow;
            calcElemPos(at, pos, size, scale, def->pivotX, def->pivotY, 0);
            def->getColour(colour);
            colour.A = alpha;
            cGraphicsMan::TheGraphicsMan->SetDrawLayer(def->layer);
            renderBitmap(texture, at, size, scale, colour);
        }
        break;
    }
    }
    if (cGameComm::mGameComm) {
        int unpause = cGameComm::mGameComm->mUnPauseTimer;
        if (unpause > 0) {
            int seconds = (unpause - 1) / 60 + 1;
            float alpha = 1.0f;
            float frame = (unpause % 60) * 0.016666668f;
            if (frame < 0.1f) {
                alpha = frame * 10.0f;
            } else if (frame > 0.6f) {
                alpha = 1.0f - (frame - 0.6f) * 1.6666666f;
            }
            tARGB colour;
            defs[kHUD_NetCountdown].getColour(colour);
            float grow = frame * 0.6f + 0.4f;
            colour.A *= alpha;
            t2Vector scale(grow, grow);
            char buf[16];
            sprintf(buf, D_004A2138, seconds);
            renderText(mpFEFont, defs, kHUD_NetCountdownStart, SSXApp->getFELocale()->getString(D_0046EC28), 0, 0,
                       0);
            renderText(mpFEFont, defs, kHUD_NetCountdown, buf, 0, &scale, 0, &colour);
        }
        int endTimer = AI()->getEndOfRaceTimer();
        if (endTimer > 0) {
            int secs = static_cast<int>(endTimer * 0.016666668f);
            int mins = secs / 60;
            int rem = secs % 60;
            unsigned short* title = SSXApp->getFELocale()->getString(D_0046EC40);
            for (int k = 0; k < 2; k++) {
                cRider* rider = AI()->getRider(k);
                if (rider->isPastFinishLine() && rider->isLocal()) {
                    title = SSXApp->getFELocale()->getString(D_0046EC58);
                    break;
                }
            }
            renderText(mpFEFont, defs, kHUD_EndOfRaceTitle, title, 0, 0, 0);
            renderTime(0, mins, rem, 0, 0, defs, kHUD_EndOfRaceTimer, 0, 0, 0, 0);
        }
    }
    if (!hideAll) {
        if (mRenderFlags & 4) {
            tARGB alert = kTimeExpiryWarningColour;
            renderTime(mTimeHour, mTimeMin, mTimeSec, mTimeSecFrac, (static_cast<int>(mRenderFlags) >> 3) & 1,
                          defs, kHUD_Time, 0, 0, 0, mTimeAlertAnimFrame >= 0.5f ? &alert : 0);
        }
        if (mRenderFlags & 0x80000) {
            tARGB colour = kMailColourNormal;
            if (mMailAlertFlashFrame > 0.5f) {
                colour = kMailColourHilite;
            }
            t2Vector pos;
            t2Vector size;
            t2Vector scale;
            t2Vector at;
            defs[61].getPos(pos);
            defs[61].getSize(size, mpGenTexElem[4]);
            defs[61].getScale(scale);
            calcElemPos(at, pos, size, scale, defs[61].pivotX, defs[61].pivotY, 0);
            cGraphicsMan::TheGraphicsMan->SetDrawLayer(defs[61].layer);
            renderBitmap(mpGenTexElem[4], at, size, scale, colour);
        }
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopView();
}
#endif

INCLUDE_ASM("fe/ovstatehud", calcElemPos__13cOVStateHUD1PR8t2VectorRC8t2VectorN22iii);
#ifdef SKIP_ASM
// Places an element: works out its left edge and top edge from its position, size, scale and alignment.
void cOVStateHUD1P::calcElemPos(t2Vector& result, const t2Vector& pos, const t2Vector& size, const t2Vector& scale,
                                int pivotX, int pivotY, int reflect)
{
    result.Vector.X = calcElemPosX(pos.Vector.X, size.Vector.X, scale.Vector.X, pivotX, reflect);
    result.Vector.Y = calcElemPosY(pos.Vector.Y, size.Vector.Y, scale.Vector.Y, pivotY);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderBitmap__13cOVStateHUD1PP15cTextureElementRC8t2VectorN22RC5tARGB);
#ifdef SKIP_ASM
// Draws the texture's rectangle of the bank texture as a quad of size times scale at pos, in colour.
void cOVStateHUD1P::renderBitmap(cTextureElement* pElement, const t2Vector& pos, const t2Vector& size,
                                 const t2Vector& scale, const tARGB& clr)
{
    if (pElement == 0) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(pElement->mSourceShape, 0);
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].a = static_cast<int>(clr.A * 128.0f);
        verts[i].r = static_cast<int>(clr.R * 128.0f);
        verts[i].g = static_cast<int>(clr.G * 128.0f);
        verts[i].b = static_cast<int>(clr.B * 128.0f);
        verts[i].one = 1.0f;
    }
    float x1 = pos.Vector.X + size.Vector.X * scale.Vector.X;
    float y1 = pos.Vector.Y + size.Vector.Y * scale.Vector.Y;
    verts[0].u = pElement->mLeft;
    verts[0].v = pElement->mTop;
    verts[1].u = pElement->mRight;
    verts[1].v = pElement->mTop;
    verts[2].u = pElement->mLeft;
    verts[2].v = pElement->mBottom;
    verts[3].u = pElement->mRight;
    verts[3].v = pElement->mBottom;
    verts[0].p = t4Vector(pos.Vector.X, pos.Vector.Y, 0.0f, 1.0f);
    verts[1].p = t4Vector(x1, pos.Vector.Y, 0.0f, 1.0f);
    verts[2].p = t4Vector(pos.Vector.X, y1, 0.0f, 1.0f);
    verts[3].p = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderQuad__13cOVStateHUD1PRC8t2VectorN21RC5tARGB);
#ifdef SKIP_ASM
// Untextured: clears texture stage 0, then draws the four corners of size times scale from pos.
void cOVStateHUD1P::renderQuad(const t2Vector& pos, const t2Vector& size, const t2Vector& scale, const tARGB& clr)
{
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].a = static_cast<int>(clr.A * 128.0f);
        verts[i].r = static_cast<int>(clr.R * 255.0f);
        verts[i].g = static_cast<int>(clr.G * 255.0f);
        verts[i].b = static_cast<int>(clr.B * 255.0f);
        verts[i].one = 1.0f;
    }
    float x1 = pos.Vector.X + size.Vector.X * scale.Vector.X;
    float y1 = pos.Vector.Y + size.Vector.Y * scale.Vector.Y;
    verts[0].p = t4Vector(pos.Vector.X, pos.Vector.Y, 0.0f, 1.0f);
    verts[1].p = t4Vector(x1, pos.Vector.Y, 0.0f, 1.0f);
    verts[2].p = t4Vector(pos.Vector.X, y1, 0.0f, 1.0f);
    verts[3].p = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderExplodeText__13cOVStateHUD1PPCcfP5cFontff);
#ifdef SKIP_ASM
// Draws text one character at a time, each pushed away from the middle of the string by t times an offset made
// from its position and character code, so the text flies apart as t grows.
void cOVStateHUD1P::renderExplodeText(const char* pText, float animFrame, cFont* pFont, float leftPosX, float topPosY)
{
    t2Vector scale = pFont->getScale();
    int len = strlen(pText);
    char ch[2];
    ch[1] = 0;
    for (int i = 0; i < len; i++) {
        ch[0] = pText[i];
        bool left = false;
        int dist = i - (len >> 1);
        if (dist == 0) {
            dist++;
        } else if (dist < 0) {
            left = true;
            dist = -dist;
        }
        float dx = (dist * (ch[0] & 0xF) * 4) & 0x7F;
        float dy = -(float)(((dist + dist) * ((ch[0] & 0x7F) >> 1) * 5) & 0x7F);
        if (left) {
            dx = -dx;
        }
        pFont->text(leftPosX + animFrame * dx, topPosY + animFrame * dy, ch);
        const tGlyph* glyph = pFont->findChar(ch[0]);
        leftPosX += (glyph->xoffset + glyph->width) * scale.Vector.X;
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderTime__13cOVStateHUD1PiiiiiPCQ213cOVStateHUD1P7tHUDDefiiPC8t2VectorT9PC5tARGB);
#ifdef SKIP_ASM
// renderTime placed, scaled and coloured by element idx of defs: its position plus posOff and its scale times
// scaleMul when given, its colour unless color overrides it, its pivots and the reflect flags (devvy: renderTime1).
void cOVStateHUD1P::renderTime(int hour, int min, int sec, int frac, int flags, const tHUDDef* defs, int idx,
                                  int reflect, const t2Vector* scaleMul, const t2Vector* posOff, const tARGB* color)
{
    t2Vector pos;
    t2Vector scale;
    tARGB col;
    const tHUDDef* def = &defs[idx];
    def->getPos(pos);
    def->getScale(scale);
    if (scaleMul != 0) {
        scale.Vector.X *= scaleMul->Vector.X;
        scale.Vector.Y *= scaleMul->Vector.Y;
    }
    if (posOff != 0) {
        pos.Vector.X += posOff->Vector.X;
        pos.Vector.Y += posOff->Vector.Y;
    }
    if (color == 0) {
        def->getColour(col);
    } else {
        col = *color;
    }
    renderTime(hour, min, sec, frac, flags, pos, scale, col, defs[idx].pivotX, defs[idx].pivotY, reflect);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderTime__13cOVStateHUD1PiiiiiRC8t2VectorT6RC5tARGBiii);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderTime(int hour, int min, int sec, int frac, int flags, const t2Vector& pos,
                               const t2Vector& scale, const tARGB& colour, int alignX, int alignY, int alignFlags)
{
    float pairs = 3.0f;
    if (flags & 1) {
        pairs = 4.0f;
    }
    t2Vector size;
    t2Vector at;
    size.Vector.Y = mpHUDFont->MaxCharHeight * mpHUDFont->BaseScale.Vector.Y;
    size.Vector.X = mTimeValueWidth * pairs + (mTimeSeparatorWidth + 2.0f + 2.0f) * (pairs - 1.0f);
    calcElemPos(at, pos, size, scale, alignX, alignY, alignFlags);
    mpHUDFont->setScale(scale);
    mpHUDFont->setColor(colour);

    float valueStep = (mTimeValueWidth + 2.0f) * scale.Vector.X;
    float separatorStep = (mTimeSeparatorWidth + 2.0f) * scale.Vector.X;
    float digitOne = mDigitOneOffsetX * scale.Vector.X;
    if (flags & 6) {
        if (flags & 2) {
            mpHUDFont->text(at.Vector.X, at.Vector.Y, "-");
        } else {
            mpHUDFont->text(at.Vector.X, at.Vector.Y, "+");
        }
        at.Vector.X += mTimePrefixWidth;
    }

    char digits[3][4];
    sprintf(digits[0], "%02d", hour);
    sprintf(digits[1], "%02d", min);
    sprintf(digits[2], "%02d", sec);
    // A '1' is narrower: move the pair right by the offset for each one.
    float firstOffset = 0;
    if (digits[0][0] == '1') {
        firstOffset = digitOne;
    }
    if (digits[0][1] == '1') {
        firstOffset += digitOne;
    }
    mpHUDFont->text(at.Vector.X + firstOffset, at.Vector.Y, digits[0]);
    at.Vector.X += valueStep;
    for (int i = 1; i < 3; i++) {
        char* pair = digits[i];
        mpHUDFont->text(at.Vector.X, at.Vector.Y, mpTimeDivider);
        at.Vector.X += separatorStep;
        float offset = 0;
        if (pair[0] == '1') {
            offset = digitOne;
        }
        if (pair[1] == '1') {
            offset += digitOne;
        }
        mpHUDFont->text(at.Vector.X + offset, at.Vector.Y, pair);
        at.Vector.X += valueStep;
    }
    if (flags & 1) {
        mpHUDFont->func_001DC990(at.Vector.X, at.Vector.Y, ".%02d", frac);
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCciPC8t2VectorT6PC5tARGBP5tRectii);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderText(cFont* pFont, const tHUDDef* pHUDDef, int hudElem, const char* pText, int reflect,
                               const t2Vector* pScaleMult, const t2Vector* pPosOffset, const tARGB* pOverrideColour, tRect* pDrawDim,
                               int overridePivotX, int overridePivotY)
{
    t2Vector one(1.0f, 1.0f);
    t2Vector pos;
    t2Vector scale;
    tRect extent;
    t2Vector at;
    const tHUDDef* def = &pHUDDef[hudElem];
    def->getPos(pos);
    def->getScale(scale);
    if (pScaleMult != 0) {
        scale.Vector.X *= pScaleMult->Vector.X;
        scale.Vector.Y *= pScaleMult->Vector.Y;
    }
    pFont->setScale(scale);
    pFont->textExtent(pText, &extent, false);
    int ax = (overridePivotX == 127) ? def->pivotX : overridePivotX;
    int ay = (overridePivotY == 127) ? pHUDDef[hudElem].pivotY : overridePivotY;
    calcElemPos(at, pos, t2Vector(extent.W, extent.H), one, ax, ay, reflect);
    if (pPosOffset != 0) {
        at.Vector.X += pPosOffset->Vector.X;
        at.Vector.Y += pPosOffset->Vector.Y;
    }
    if (pDrawDim != 0) {
        pDrawDim->X = at.Vector.X;
        pDrawDim->Y = at.Vector.Y;
        pDrawDim->W = extent.W;
        pDrawDim->H = extent.H;
    }
    tARGB colour;
    if (pOverrideColour == 0) {
        pHUDDef[hudElem].getColour(colour);
    } else {
        colour = *pOverrideColour;
    }
    tARGB shadow(colour.A, 0.0f, 0.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[hudElem].layer);
    pFont->setColor(colour);
    pFont->ShadowColor = shadow;
    pFont->text(at.Vector.X, at.Vector.Y, pText);
    pFont->ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    pFont->setScale(one);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiifPCciPC8t2VectorT8PC5tARGBP5tRectii);
#ifdef SKIP_ASM
// Draws text between two HUD elements (PSP name and signature): blend 0 is element idx1 and 1 element idx2, with
// the position, the scale and (without a colour) the colour interpolated; the end colour fades out. 127 for alignX
// or alignY takes the element pivots. The layer is element 26s.
void cOVStateHUD1P::renderText(cFont* pFont, const tHUDDef* pHUDDef, int hudElemStart, int hudElemEnd, float pct, const char* pText,
                               int reflect, const t2Vector* pScaleMult, const t2Vector* pPosOffset, const tARGB* pOverrideColour,
                               tRect* pDrawDim, int overridePivotX, int overridePivotY)
{
    t2Vector scale;
    tRect extent;
    t2Vector pos1;
    t2Vector esc1;
    t2Vector pos2;
    t2Vector esc2;
    t2Vector out1;
    t2Vector out2;
    t2Vector size1;
    t2Vector size2;
    t2Vector resEsc;
    t2Vector resPos;
    t2Vector dEsc;
    scale.Vector.X = 1.0f;
    scale.Vector.Y = 1.0f;
    pFont->Scale.Vector.X = pFont->BaseScale.Vector.X;
    pFont->Scale.Vector.Y = pFont->BaseScale.Vector.Y;
    pFont->textExtent(pFont->Scale.Vector.X, pFont->Scale.Vector.Y, pText, &extent, false);
    const tHUDDef* startDef = &pHUDDef[hudElemStart];
    startDef->getPos(pos1);
    startDef->getScale(esc1);
    if (pScaleMult != 0) {
        esc1.Vector.X *= pScaleMult->Vector.X;
        esc1.Vector.Y *= pScaleMult->Vector.Y;
    }
    const tHUDDef* endDef = &pHUDDef[hudElemEnd];
    endDef->getPos(pos2);
    endDef->getScale(esc2);
    if (pScaleMult != 0) {
        esc2.Vector.X *= pScaleMult->Vector.X;
        esc2.Vector.Y *= pScaleMult->Vector.Y;
    }
    size1.Vector.X = extent.W * esc1.Vector.X;
    size1.Vector.Y = extent.H * esc1.Vector.Y;
    size2.Vector.X = extent.W * esc2.Vector.X;
    size2.Vector.Y = extent.H * esc2.Vector.Y;
    int ax1 = (overridePivotX == 127) ? startDef->pivotX : (signed char)overridePivotX;
    int ay1 = (overridePivotY == 127) ? pHUDDef[hudElemStart].pivotY : (signed char)overridePivotY;
    int ax2 = (overridePivotX == 127) ? pHUDDef[hudElemEnd].pivotX : (signed char)overridePivotX;
    int ay2 = (overridePivotY == 127) ? pHUDDef[hudElemEnd].pivotY : (signed char)overridePivotY;
    calcElemPos(out1, pos1, size1, scale, ax1, ay1, reflect);
    calcElemPos(out2, pos2, size2, scale, ax2, ay2, reflect);
    dEsc.Vector.X = esc2.Vector.X - esc1.Vector.X;
    dEsc.Vector.Y = esc2.Vector.Y - esc1.Vector.Y;
    {
        t2Vector dOutT;
        t2Vector dOut;
        dOut.Vector.X = out2.Vector.X - out1.Vector.X;
        dOut.Vector.Y = out2.Vector.Y - out1.Vector.Y;
        dOutT.Vector.X = dOut.Vector.X * pct;
        dOutT.Vector.Y = dOut.Vector.Y * pct;
        resPos.Vector.X = dOutT.Vector.X + out1.Vector.X;
        resPos.Vector.Y = dOutT.Vector.Y + out1.Vector.Y;
        resEsc.Vector.X = dEsc.Vector.X * pct + esc1.Vector.X;
        resEsc.Vector.Y = dEsc.Vector.Y * pct + esc1.Vector.Y;
    }
    if (pPosOffset != 0) {
        resPos.Vector.X = resPos.Vector.X + pPosOffset->Vector.X;
        resPos.Vector.Y = resPos.Vector.Y + pPosOffset->Vector.Y;
    }
    if (pDrawDim != 0) {
        pDrawDim->X = resPos.Vector.X;
        pDrawDim->Y = resPos.Vector.Y;
        pDrawDim->W = extent.W * resEsc.Vector.X;
        pDrawDim->H = extent.H * resEsc.Vector.Y;
    }
    tARGB col;
    if (pOverrideColour == 0) {
        t4Vector startColour;
        t4Vector endColour;
        pHUDDef[hudElemStart].getColour(startColour);
        pHUDDef[hudElemEnd].getColour(endColour);
        endColour.Vector.W = 0.0f;
        t4Vector blended = (endColour - startColour) * pct + startColour;
        col = tARGB(blended.Vector.W, blended.Vector.X, blended.Vector.Y, blended.Vector.Z);
    } else {
        col = *pOverrideColour;
        col.A = col.A * (1.0f - pct);
    }
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[26].layer);
    pFont->Color = col;
    float baseScaleX = pFont->BaseScale.Vector.X;
    float blendScaleX = resEsc.Vector.X;
    float blendScaleY = resEsc.Vector.Y;
    float baseScaleY = pFont->BaseScale.Vector.Y;
    pFont->Scale.Vector.Y = baseScaleY * blendScaleY;
    pFont->Scale.Vector.X = baseScaleX * blendScaleX;
    pFont->text(resPos.Vector.X, resPos.Vector.Y, pText);
    pFont->Scale.Vector.X = pFont->BaseScale.Vector.X * scale.Vector.X;
    pFont->Scale.Vector.Y = pFont->BaseScale.Vector.Y * scale.Vector.Y;
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCUsiPC8t2VectorT6PC5tARGBP5tRectii);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderText(cFont* pFont, const tHUDDef* pHUDDef, int hudElem, const unsigned short* pText, int reflect,
                               const t2Vector* pScaleMult, const t2Vector* pPosOffset, const tARGB* pOverrideColour, tRect* pDrawDim,
                               int overridePivotX, int overridePivotY)
{
    t2Vector one(1.0f, 1.0f);
    t2Vector pos;
    t2Vector scale;
    tRect extent;
    t2Vector at;
    const tHUDDef* def = &pHUDDef[hudElem];
    def->getPos(pos);
    def->getScale(scale);
    if (pScaleMult != 0) {
        scale.Vector.X *= pScaleMult->Vector.X;
        scale.Vector.Y *= pScaleMult->Vector.Y;
    }
    pFont->setScale(scale);
    pFont->textExtent(pText, &extent, false);
    int ax = (overridePivotX == 127) ? def->pivotX : overridePivotX;
    int ay = (overridePivotY == 127) ? pHUDDef[hudElem].pivotY : overridePivotY;
    calcElemPos(at, pos, t2Vector(extent.W, extent.H), one, ax, ay, reflect);
    if (pPosOffset != 0) {
        at.Vector.X += pPosOffset->Vector.X;
        at.Vector.Y += pPosOffset->Vector.Y;
    }
    if (pDrawDim != 0) {
        pDrawDim->X = at.Vector.X;
        pDrawDim->Y = at.Vector.Y;
        pDrawDim->W = extent.W;
        pDrawDim->H = extent.H;
    }
    tARGB colour;
    if (pOverrideColour == 0) {
        pHUDDef[hudElem].getColour(colour);
    } else {
        colour = *pOverrideColour;
    }
    tARGB shadow(colour.A, 0.0f, 0.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[hudElem].layer);
    pFont->setColor(colour);
    pFont->ShadowColor = shadow;
    pFont->text(at.Vector.X, at.Vector.Y, pText);
    pFont->ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    pFont->setScale(one);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiifPCUsiPC8t2VectorT8PC5tARGBP5tRectii);
#ifdef SKIP_ASM
// The 16-bit string form of renderText above (the PSP has the wide overload of the one-element
// renderText only): the same blend between elements idx1 and idx2, measured and drawn with the wide cFont calls.
// Nothing in retail calls it.
void cOVStateHUD1P::renderText(cFont* pFont, const tHUDDef* pHUDDef, int hudElemStart, int hudElemEnd, float pct,
                               const unsigned short* pText, int reflect, const t2Vector* pScaleMult,
                               const t2Vector* pPosOffset, const tARGB* pOverrideColour, tRect* pDrawDim, int overridePivotX, int overridePivotY)
{
    t2Vector scale;
    tRect extent;
    t2Vector pos1;
    t2Vector esc1;
    t2Vector pos2;
    t2Vector esc2;
    t2Vector out1;
    t2Vector out2;
    t2Vector size1;
    t2Vector size2;
    t2Vector resEsc;
    t2Vector resPos;
    t2Vector dEsc;
    scale.Vector.X = 1.0f;
    scale.Vector.Y = 1.0f;
    pFont->Scale.Vector.X = pFont->BaseScale.Vector.X;
    pFont->Scale.Vector.Y = pFont->BaseScale.Vector.Y;
    pFont->textExtent(pFont->Scale.Vector.X, pFont->Scale.Vector.Y, pText, &extent, false);
    const tHUDDef* startDef = &pHUDDef[hudElemStart];
    startDef->getPos(pos1);
    startDef->getScale(esc1);
    if (pScaleMult != 0) {
        esc1.Vector.X *= pScaleMult->Vector.X;
        esc1.Vector.Y *= pScaleMult->Vector.Y;
    }
    const tHUDDef* endDef = &pHUDDef[hudElemEnd];
    endDef->getPos(pos2);
    endDef->getScale(esc2);
    if (pScaleMult != 0) {
        esc2.Vector.X *= pScaleMult->Vector.X;
        esc2.Vector.Y *= pScaleMult->Vector.Y;
    }
    size1.Vector.X = extent.W * esc1.Vector.X;
    size1.Vector.Y = extent.H * esc1.Vector.Y;
    size2.Vector.X = extent.W * esc2.Vector.X;
    size2.Vector.Y = extent.H * esc2.Vector.Y;
    int ax1 = (overridePivotX == 127) ? startDef->pivotX : (signed char)overridePivotX;
    int ay1 = (overridePivotY == 127) ? pHUDDef[hudElemStart].pivotY : (signed char)overridePivotY;
    int ax2 = (overridePivotX == 127) ? pHUDDef[hudElemEnd].pivotX : (signed char)overridePivotX;
    int ay2 = (overridePivotY == 127) ? pHUDDef[hudElemEnd].pivotY : (signed char)overridePivotY;
    calcElemPos(out1, pos1, size1, scale, ax1, ay1, reflect);
    calcElemPos(out2, pos2, size2, scale, ax2, ay2, reflect);
    dEsc.Vector.X = esc2.Vector.X - esc1.Vector.X;
    dEsc.Vector.Y = esc2.Vector.Y - esc1.Vector.Y;
    {
        t2Vector dOutT;
        t2Vector dOut;
        dOut.Vector.X = out2.Vector.X - out1.Vector.X;
        dOut.Vector.Y = out2.Vector.Y - out1.Vector.Y;
        dOutT.Vector.X = dOut.Vector.X * pct;
        dOutT.Vector.Y = dOut.Vector.Y * pct;
        resPos.Vector.X = dOutT.Vector.X + out1.Vector.X;
        resPos.Vector.Y = dOutT.Vector.Y + out1.Vector.Y;
        resEsc.Vector.X = dEsc.Vector.X * pct + esc1.Vector.X;
        resEsc.Vector.Y = dEsc.Vector.Y * pct + esc1.Vector.Y;
    }
    if (pPosOffset != 0) {
        resPos.Vector.X = resPos.Vector.X + pPosOffset->Vector.X;
        resPos.Vector.Y = resPos.Vector.Y + pPosOffset->Vector.Y;
    }
    if (pDrawDim != 0) {
        pDrawDim->X = resPos.Vector.X;
        pDrawDim->Y = resPos.Vector.Y;
        pDrawDim->W = extent.W * resEsc.Vector.X;
        pDrawDim->H = extent.H * resEsc.Vector.Y;
    }
    tARGB col;
    if (pOverrideColour == 0) {
        t4Vector startColour;
        t4Vector endColour;
        pHUDDef[hudElemStart].getColour(startColour);
        pHUDDef[hudElemEnd].getColour(endColour);
        endColour.Vector.W = 0.0f;
        t4Vector blended = (endColour - startColour) * pct + startColour;
        col = tARGB(blended.Vector.W, blended.Vector.X, blended.Vector.Y, blended.Vector.Z);
    } else {
        col = *pOverrideColour;
        col.A = col.A * (1.0f - pct);
    }
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[26].layer);
    pFont->Color = col;
    float baseScaleX = pFont->BaseScale.Vector.X;
    float blendScaleX = resEsc.Vector.X;
    float blendScaleY = resEsc.Vector.Y;
    float baseScaleY = pFont->BaseScale.Vector.Y;
    pFont->Scale.Vector.Y = baseScaleY * blendScaleY;
    pFont->Scale.Vector.X = baseScaleX * blendScaleX;
    pFont->text(resPos.Vector.X, resPos.Vector.Y, pText);
    pFont->Scale.Vector.X = pFont->BaseScale.Vector.X * scale.Vector.X;
    pFont->Scale.Vector.Y = pFont->BaseScale.Vector.Y * scale.Vector.Y;
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderMultiText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCciP5tRect);
#ifdef SKIP_ASM
// Moves v back by half of size (pivot 0) or all of it (pivot above 0).
static inline float alignPos(float v, int pivot, float size)
{
    if (pivot == 0) {
        v -= size * 0.5f;
    } else if (pivot > 0) {
        v -= size;
    }
    return v;
}

// Draws str wrapped to element idx's width (up to five lines of 50 characters, cut with the fefont font at the
// element's scale), stacked from the element's place by its pivots; bit 0 of reflect mirrors x about 640 and,
// without bit 1, flips the x pivot. rect, when given, gets the leftmost x, the top, the widest line and the
// height. PSP name and signature.
void cOVStateHUD1P::renderMultiText(cFont* pFont, const tHUDDef* pHUDDef, int hudElem, const char* pText, int reflect,
                                    tRect* pDrawDim)
{
    t2Vector size;
    t2Vector pos;
    t2Vector scale;
    char lines[5][50];
    tARGB colour;
    t2Vector one;
    int count = 0;
    const tHUDDef* def = &pHUDDef[hudElem];
    def->getSize(size, 0);
    def->getPos(pos);
    def->getScale(scale);
    mpFEFont->setScale(scale);
    const char* rest = pText;
    while (rest != 0) {
        rest = mpFEFont->textSmartLimit(mpFEFont->Scale.Vector.X, rest, size.Vector.X, lines[count], 50);
        count++;
    }
    pHUDDef[hudElem].getColour(colour);
    pFont->setColor(colour);
    float lines_f = count;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[hudElem].layer);
    float lineHeight = pFont->MaxCharHeight * pFont->BaseScale.Vector.Y * scale.Vector.Y;
    float height = lineHeight * lines_f;
    float y = alignPos(pos.Vector.Y, pHUDDef[hudElem].pivotY, height);
    if (pDrawDim != 0) {
        pDrawDim->X = 65536.0f;
        pDrawDim->Y = y;
        pDrawDim->W = 0.0f;
        pDrawDim->H = height;
    }
    int i = 0;
    if (count > 0) {
        do {
            char* line = lines[i];
            float width = pFont->textExtent(pFont->Scale.Vector.X, pFont->Scale.Vector.Y, line, 0, false);
            float x = pos.Vector.X;
            int alignX = pHUDDef[hudElem].pivotX;
            if (reflect & 1) {
                x = 640.0f - x;
                if (!(reflect & 2)) {
                    alignX = -alignX;
                }
            }
            if (alignX == 0) {
                x -= width * 0.5f;
            } else if (alignX > 0) {
                x -= width;
            }
            pFont->text(x, y, line);
            if (pDrawDim != 0) {
                if (x < pDrawDim->X) {
                    pDrawDim->X = x;
                }
                if (pDrawDim->W < width) {
                    pDrawDim->W = width;
                }
            }
            y += lineHeight;
        } while (++i < count);
    }
    one.Vector.X = 1.0f;
    one.Vector.Y = 1.0f;
    pFont->setScale(one);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderMultiText__13cOVStateHUD1PP5cFontPCQ213cOVStateHUD1P7tHUDDefiPCUsiP5tRect);
#ifdef SKIP_ASM
// The unsigned short (wide text) overload of the one above, except that the wrap width is always element 29's.
// Draws str wrapped to element idx's width (up to five lines of 50 characters, cut with the fefont font at the
// element's scale), stacked from the element's place by its pivots; bit 0 of reflect mirrors x about 640 and,
// without bit 1, flips the x pivot. rect, when given, gets the leftmost x, the top, the widest line and the
// height. PSP name and signature.
void cOVStateHUD1P::renderMultiText(cFont* pFont, const tHUDDef* pHUDDef, int hudElem, const unsigned short* pText, int reflect,
                                    tRect* pDrawDim)
{
    t2Vector size;
    t2Vector pos;
    t2Vector scale;
    unsigned short lines[5][50];
    tARGB colour;
    t2Vector one;
    int count = 0;
    pHUDDef[29].getSize(size, 0);
    const tHUDDef* def = &pHUDDef[hudElem];
    def->getPos(pos);
    def->getScale(scale);
    mpFEFont->setScale(scale);
    const unsigned short* rest = pText;
    while (rest != 0) {
        rest = mpFEFont->textSmartLimit(mpFEFont->Scale.Vector.X, rest, size.Vector.X, lines[count], 50);
        count++;
    }
    pHUDDef[hudElem].getColour(colour);
    pFont->setColor(colour);
    float lines_f = count;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[hudElem].layer);
    float lineHeight = pFont->MaxCharHeight * pFont->BaseScale.Vector.Y * scale.Vector.Y;
    float height = lineHeight * lines_f;
    float y = alignPos(pos.Vector.Y, pHUDDef[hudElem].pivotY, height);
    if (pDrawDim != 0) {
        pDrawDim->X = 65536.0f;
        pDrawDim->Y = y;
        pDrawDim->W = 0.0f;
        pDrawDim->H = height;
    }
    int i = 0;
    if (count > 0) {
        do {
            unsigned short* line = lines[i];
            float width = pFont->textExtent(pFont->Scale.Vector.X, pFont->Scale.Vector.Y, line, 0, false);
            float x = pos.Vector.X;
            int alignX = pHUDDef[hudElem].pivotX;
            if (reflect & 1) {
                x = 640.0f - x;
                if (!(reflect & 2)) {
                    alignX = -alignX;
                }
            }
            if (alignX == 0) {
                x -= width * 0.5f;
            } else if (alignX > 0) {
                x -= width;
            }
            pFont->text(x, y, line);
            if (pDrawDim != 0) {
                if (x < pDrawDim->X) {
                    pDrawDim->X = x;
                }
                if (pDrawDim->W < width) {
                    pDrawDim->W = width;
                }
            }
            y += lineHeight;
        } while (++i < count);
    }
    one.Vector.X = 1.0f;
    one.Vector.Y = 1.0f;
    pFont->setScale(one);
}
#endif

INCLUDE_ASM("fe/ovstatehud", __16cBXLoadIndicator);
#ifdef SKIP_ASM
cBXLoadIndicator::cBXLoadIndicator()
{
    mpLoadText = 0;
    mpFont = 0;
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("fe/ovstatehud", Init__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Init()
{
    mpLoadText = SSXApp->getFELocale()->getString("kT_ovrcmnloading");
    mpFont = SSXApp->getGame()->getUI()->getFontInterface()->getFontByHashName(GetHashValue32("fefont"));
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("fe/ovstatehud", DeInit__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::DeInit()
{
    mpLoadText = 0;
    mpFont = 0;
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("fe/ovstatehud", Update__16cBXLoadIndicator);
#ifdef SKIP_ASM
// While something is loading, the indicator animates over two seconds, wrapping round.
void cBXLoadIndicator::Update()
{
    if (mLoadIndicators != 0) {
        float* frame = &mAnimFrame;
        float period = 2.0f;
        float t = *frame + 1.0f / 60.0f;
        *frame = t;
        if (t > period) {
            do {
                t -= period;
            } while (t > period);
            *frame = t;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", Render__16cBXLoadIndicator);
#ifdef SKIP_ASM
// Draws the "loading" text with a pulsing spinner sprite beside it, in a 640x480 orthographic view.
void cBXLoadIndicator::Render()
{
    struct tPod {
        float x, y;
    };
    static tPod sShadowOffset;
    static int sInit;
    if (mLoadIndicators == 0) {
        return;
    }
    if (!sInit) {
        sInit = 1;
        sShadowOffset.x = 3.0f;
        sShadowOffset.y = 3.0f;
    }
    float pulse = mAnimFrame - 1.0f;
    if (pulse < 0.0f) {
        pulse = -pulse;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, true, false);
    mpFont->Color = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
    mpFont->setScale(0.7f, 0.7f);
    mpFont->ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    mpFont->ShadowOffset = *reinterpret_cast<t2Vector*>(&sShadowOffset);
    float width = mpFont->textExtent(mpFont->Scale.Vector.X, mpFont->Scale.Vector.Y, mpLoadText, 0, false);
    t4Vector pos(620.0f - width, 445.0f - mpFont->getMaxCharHeight() * 0.35f, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(31);
    mpFont->text(pos.Vector.X, pos.Vector.Y, mpLoadText);
    mpFont->ShadowOffset = t2Vector(2.0f, 2.0f);
    // The spinner sits left of the text on the 445 line (retail resets y, not the text's raised y).
    pos.Vector.X -= 17.0f;
    pos.Vector.Y = 445.0f;
    t2Vector size;
    t2Vector uv0(0.0f, 0.0f);
    size.Vector.X = pulse * 18.0f;
    size.Vector.Y = 18.0f;
    t2Vector uv1(1.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(70), 0);
    cGraphicsMan::TheGraphicsMan->DrawSprite(pos, size, uv0, uv1, tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("fe/ovstatehud", Show__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Show(eLoadIndicator indicator)
{
    mLoadIndicators |= 1 << indicator;
}
#endif

INCLUDE_ASM("fe/ovstatehud", Hide__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
// Clears the indicator's bit; the animation restarts when none is left.
void cBXLoadIndicator::Hide(eLoadIndicator indicator)
{
    mLoadIndicators &= ~(1 << indicator);
    if (mLoadIndicators == 0) {
        mAnimFrame = 0.0f;
    }
}
#endif

INCLUDE_RODATA("fe/ovstatehud", D_0046ED40);

INCLUDE_RODATA("fe/ovstatehud", D_0046ED68);

INCLUDE_RODATA("fe/ovstatehud", D_0046ED78);


#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it (the linked build takes it from the asm piece).
// The combo count's scale and offset and the combo meter's icon spacing, in retail's .sdata order.
extern const float kComboCountScaleX = 2.0f;
extern const float kComboCountScaleY = 2.4f;
extern const float kComboCountOffsetX = 0.0f;
extern const float kComboCountOffsetY = -1.0f;
extern const float kComboIconGap = -4.0f;
extern const float kComboSingleIconGap = -16.0f;
#endif
