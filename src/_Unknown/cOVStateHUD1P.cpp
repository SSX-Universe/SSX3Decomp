#include "common.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "ui/uiengine.h"
#include "util/menu.h"
#include "render/font.h"
#include "string.h"
#include "util/bxustr.h"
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
#include "bx/hashname.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/cOVStateHUD1P", __13cOVStateHUD1PP9cUIEnginei);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P(cUIEngine* engine, int unknown) : cUIState(engine), mbHideHUD(0), mHideHUDOV(0)
{
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onCreateScreen__13cOVStateHUD1P);
#ifdef SKIP_ASM
// HUD element tables (1P at D_00476940 and 2P at D_00477480, 80 tHUDDefs each): element 0 is the boost gauge,
// 48 the course radar and 50 the wipeout meter.
extern const cOVStateHUD1P::tHUDDef D_00476940;
extern const cOVStateHUD1P::tHUDDef D_00477000;
extern const cOVStateHUD1P::tHUDDef D_00477048;
extern const cOVStateHUD1P::tHUDDef D_00477480;
extern const cOVStateHUD1P::tHUDDef D_00477B40;
extern const cOVStateHUD1P::tHUDDef D_00477B88;
extern unsigned int D_004C88D8[26];   // hash names of mpGenTexElem
extern unsigned int D_004C8940[5][3]; // hash names of the boost gauge sets (top, middle, bottom)
extern const char* D_004A21D0[2];     // the two uber help lines (L1 or R1 + square)
extern const char* D_004A21D8;        // the RECOVER help line
extern const char* D_004A21E4;        // ":"
extern const char* D_004A21EC;        // "'"
extern t2Vector D_004A4F50;           // font scale of the help lines
extern t2Vector D_004A4F58;           // font scale of the skip message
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
    for (tUnknownTextPict* pict = gTextPictDB; pict->hashName; pict++) {
        cTextureElement* elem = mpEngine->mTextureBank.getElementByHashname(pict->Unknown04);
        pict->texId = elem->mSourceShape;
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
        mRiderInfo[i].renderCenterAreaDisplay = 0;
        mRiderInfo[i].pointOffset = 0;
    }
    Unknown160 = 0;
    Unknown164 = 0;
    Unknown168 = 0;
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
        size.x *= scale.x;
        size.y *= scale.y;
        t2Vector out;
        out.x = 1.0f;
        out.y = 1.0f;
        scale = out;
        calcElemPos(out, pos, size, scale, D_00477000.pivotX, D_00477000.pivotY, 0);
        tRect rect(out.x, out.y, size.x, size.y);
        mRiderInfo[0].Unknown08.func_0020EB50(screen, rect);
        mRiderInfo[1].Unknown08.func_0020EB50(screen, rect);
    } else {
        t2Vector pos;
        t2Vector size;
        t2Vector scale;
        D_00477B40.getPos(pos);
        D_00477B40.getSize(size, 0);
        D_00477B40.getScale(scale);
        size.x *= scale.x;
        size.y *= scale.y;
        t2Vector out;
        out.x = 1.0f;
        out.y = 1.0f;
        scale = out;
        calcElemPos(out, pos, size, scale, D_00477B40.pivotX, D_00477B40.pivotY, 0);
        tRect rect0(out.x, out.y, size.x, size.y);
        mRiderInfo[0].Unknown08.func_0020EB50(screen, rect0);
        calcElemPos(out, pos, size, scale, D_00477B40.pivotX, D_00477B40.pivotY, 1);
        tRect rect1(out.x, out.y, size.x, size.y);
        mRiderInfo[1].Unknown08.func_0020EB50(screen, rect1);
    }
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    Unknown428 = mpEngine->getFontInterface()->getFontByHashName(GetHashValue32(D_004A21F0));
    mpHUDFont = mpEngine->getFontInterface()->getFontByHashName(GetHashValue32(D_004A21F8));
    mpCountdownElements[3] = findElement(mpEngine, D_004A2200);
    mpCountdownElements[2] = findElement(mpEngine, D_004A2208);
    mpCountdownElements[1] = findElement(mpEngine, D_004A2210);
    mpCountdownElements[0] = findElement(mpEngine, D_004A2218);
    Unknown470 = findElement(mpEngine, D_004A2220);
    for (int i = 0; i < 26; i++) {
        mpGenTexElem[i] = mpEngine->mTextureBank.getElementByHashname(D_004C88D8[i]);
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
            Unknown4FC[i][j] = mpEngine->mTextureBank.getElementByHashname(D_004C8940[i][j]);
        }
    }
    Unknown538 = findElement(mpEngine, D_004A2268);
    {
    t2Vector size;
    D_00476940.getSize(size, 0);
    setupVertBar(Unknown53C[0], size.y);
    D_00477480.getSize(size, 0);
    setupVertBar(Unknown53C[1], size.y);
    D_00477048.getSize(size, 0);
    mWipeoutMeterConfig1P.numMidSegments = 1;
    mWipeoutMeterConfig1P.partScale = 1.0f;
    size.x -= 23.0f;
    if (size.x - 18.0f < 0.0f) {
        mWipeoutMeterConfig1P.numMidSegments = 0;
        mWipeoutMeterConfig1P.partScale = size.x * (1.0f / 18.0f);
    }
    D_00477B88.getSize(size, 0);
    mWipeoutMeterConfig2P.numMidSegments = 1;
    mWipeoutMeterConfig2P.partScale = 1.0f;
    size.x -= 23.0f;
    if (size.x - 18.0f < 0.0f) {
        mWipeoutMeterConfig2P.numMidSegments = 0;
        mWipeoutMeterConfig2P.partScale = size.x * (1.0f / 18.0f);
    }
    }
    switch (option->getOptions().iLanguage) {
    case 0:
    case 2:
        mpTimeDivider = D_004A21E4;
        break;
    case 1:
    case 3:
        mpTimeDivider = D_004A21EC;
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
    makeTextPictLine(&mTextUberHelp, D_004A21D0[mTextUberIndexLast], Unknown428, D_004A4F50);
    makeTextPictLine(&mTextRecoverHelp, D_004A21D8, Unknown428, D_004A4F50);
    makeTextPictLine(&mTextRecoverHelpAlt, D_004A21D8, Unknown428, D_004A4F50);
    {
    unsigned short format[32];
    USTR_strcpyA(format, D_0046EAB8);
    unsigned short* press = SSXApp->getFELocale()->getString(D_0046EAC8);
    unsigned short* toSkip = SSXApp->getFELocale()->getString(D_0046EAD8);
    unsigned short message[32];
    USTR_sprintf(message, format, press, toSkip);
    makeTextPictLine(&mSkipMessage, message, Unknown428, D_004A4F58);
    }
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onUpdate__13cOVStateHUD1P);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", handleEvent__13cOVStateHUD1PiPv);
#ifdef SKIP_ASM
// The HUD's events (numbers have no names): hiding the HUD, the current song title, the event state, the on-screen
// message and the network status line.
// 95.51%: see docs/problematic_functions.md (_Unknown/cOVStateHUD1P).
int cOVStateHUD1P::handleEvent(int event, void* data)
{
    switch (event) {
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
        mMessageFrame = 0;
        strcpy(mMessage, (const unsigned short*)data);
        break;
    case 13:
        mMessage[0] = 0;
        mMessageFrame = 0;
        mRenderFlags &= ~0x20000;
        break;
    case 14:
        mRenderFlags |= 0x40000;
        strcpy(mNetStatusMessage, (const unsigned short*)data);
        break;
    case 15:
        mNetStatusMessage[0] = 0;
        mRenderFlags &= ~0x40000;
        break;
    case 5: {
        mRenderFlags &= ~0x10000;
        const char* title = cAudioInterface::bxAudio()->GetMusicSys()->func_002B40F0(-1);
        unsigned int hash = 0xF0000000;
        if (title && title[0]) {
            mRenderFlags |= 0x10000;
            hash = GetHashValue32(title);
        }
        if (!(mRenderFlags & 0x10000) || hash != mLastSongNameHashId) {
            mLastSongNameHashId = hash;
            mBigRadioAnimFrame = -1.0f;
            mBigRadioBkgdAnimFrame = 0;
            mBigRadioTextAnimFrame = 0;
            mBigRadioTextLinesNum = 0;
            mBigRadioTextLineSongIndexMax = 0;
        }
        break;
    }
    case 6:
        mEventStateFrame = 0;
        mEventStateHFX = 8;
        mEventStateData = 0;
        break;
    case 7:
        mRenderFlags &= 0xFFBDC3FF;
        mLastMissionID = 0xFFFFFFFF;
        mEventStateHFX = 0x50;
        mEventStateFrame = 0;
        mMessageFrame = 0;
        mMessage[0] = 0;
        break;
    case 8:
        Unknown168 = 0;
        Unknown160 = 1;
        break;
    case 9:
        Unknown160 = 0;
        Unknown168 = 0;
        Unknown164 = 0;
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onRender2D__13cOVStateHUD1P);

INCLUDE_ASM("_Unknown/cOVStateHUD1P", calcElemPos__13cOVStateHUD1PR8t2VectorRC8t2VectorN22iii);
#ifdef SKIP_ASM
// Places an element: works out its left edge and top edge from its position, size, scale and alignment.
void cOVStateHUD1P::calcElemPos(t2Vector& out, const t2Vector& pos, const t2Vector& size, const t2Vector& scale,
                                int alignX, int alignY, int flags)
{
    out.x = calcElemPosX(pos.x, size.x, scale.x, alignX, flags);
    out.y = calcElemPosY(pos.y, size.y, scale.y, alignY);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderBitmap__13cOVStateHUD1PP15cTextureElementRC8t2VectorN22RC5tARGB);
#ifdef SKIP_ASM
// Draws the texture's rectangle of the bank texture as a quad of size times scale at pos, in colour.
void cOVStateHUD1P::renderBitmap(cTextureElement* texture, const t2Vector& pos, const t2Vector& size,
                                 const t2Vector& scale, const tARGB& colour)
{
    if (texture == 0) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].A = static_cast<int>(colour.A * 128.0f);
        verts[i].R = static_cast<int>(colour.R * 128.0f);
        verts[i].G = static_cast<int>(colour.G * 128.0f);
        verts[i].B = static_cast<int>(colour.B * 128.0f);
        verts[i].Uv.z = 1.0f;
    }
    float x1 = pos.x + size.x * scale.x;
    float y1 = pos.y + size.y * scale.y;
    verts[0].Uv.x = texture->mLeft;
    verts[0].Uv.y = texture->mTop;
    verts[1].Uv.x = texture->mRight;
    verts[1].Uv.y = texture->mTop;
    verts[2].Uv.x = texture->mLeft;
    verts[2].Uv.y = texture->mBottom;
    verts[3].Uv.x = texture->mRight;
    verts[3].Uv.y = texture->mBottom;
    verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
    verts[1].Position = t4Vector(x1, pos.y, 0.0f, 1.0f);
    verts[2].Position = t4Vector(pos.x, y1, 0.0f, 1.0f);
    verts[3].Position = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderQuad__13cOVStateHUD1PRC8t2VectorN21RC5tARGB);
#ifdef SKIP_ASM
// Untextured: clears texture stage 0, then draws the four corners of size times scale from pos.
void cOVStateHUD1P::renderQuad(const t2Vector& pos, const t2Vector& size, const t2Vector& scale, const tARGB& colour)
{
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].A = static_cast<int>(colour.A * 128.0f);
        verts[i].R = static_cast<int>(colour.R * 255.0f);
        verts[i].G = static_cast<int>(colour.G * 255.0f);
        verts[i].B = static_cast<int>(colour.B * 255.0f);
        verts[i].Uv.z = 1.0f;
    }
    float x1 = pos.x + size.x * scale.x;
    float y1 = pos.y + size.y * scale.y;
    verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
    verts[1].Position = t4Vector(x1, pos.y, 0.0f, 1.0f);
    verts[2].Position = t4Vector(pos.x, y1, 0.0f, 1.0f);
    verts[3].Position = t4Vector(x1, y1, 0.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
}
#endif

INCLUDE_ASM("_Unknown/cOVStateHUD1P", renderExplodeText__13cOVStateHUD1PPCcfP5cFontff);
#ifdef SKIP_ASM
// Draws text one character at a time, each pushed away from the middle of the string by t times an offset made
// from its position and character code, so the text flies apart as t grows.
void cOVStateHUD1P::renderExplodeText(const char* text, float t, cFont* font, float x, float y)
{
    t2Vector scale = font->getScale();
    int len = strlen(text);
    char ch[2];
    ch[1] = 0;
    for (int i = 0; i < len; i++) {
        ch[0] = text[i];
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
        font->text(x + t * dx, y + t * dy, ch);
        const tGlyph* glyph = font->findChar(ch[0]);
        x += (glyph->xoffset + glyph->width) * scale.x;
    }
}
#endif
