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
#include "be/beintnetwork.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/berules.h"
#include "main/gamemodeman.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "ai/ridermetrix.h"
#include "fe/textpictline.h"
#include <stdio.h>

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


// Advances a looping animation frame (PSP inline).
static inline void updateAnimPlayCycle(float& frame, float rate, float max)
{
    frame += rate;
    while (frame > max) {
        frame -= max;
    }
}

// Advances a one-shot animation frame; false (and -1) once it has finished (PSP inline).
static inline bool updateAnimPlayOnce(float& frame, float rate, float max)
{
    if (frame >= max) {
        frame = -1.0f;
        return false;
    }
    frame += rate;
    if (frame > max) {
        frame = max;
    }
    return true;
}

INCLUDE_ASM("_Unknown/cOVStateHUD1P", onUpdate__13cOVStateHUD1P);
#ifdef SKIP_ASM
extern const unsigned int D_00478078[]; // the HUD parts each game event shows (mRenderFlags bits), by event
extern const cOVStateHUD1P::tHUDDef D_00477120; // HUD element 56 (1P table): the big radio text
extern const cOVStateHUD1P::tHUDDef D_00476BEC; // HUD element 19 (1P table): the slopestyle places
extern const char* D_004A227C; // the big radio box's first line
extern char D_004A2138[];      // "%d"
// The uber glow colours by uber level: under 5, under 10, 10 and above.
extern const tARGB D_004C8428;
extern const tARGB D_004C8448;
extern const tARGB D_004C8468;
extern const tARGB D_004C8488;
void func_0020ED20(); // clears the unnamed rider table (func_0020ED20.cpp)
extern int D_004A275C; // set to whether the HUD shows its 0x40 part (read back by func_0021CB98)

// Per frame (PSP name): picks the HUD parts the game mode, mission and options show, runs the big radio box,
// slopestyle places, timer and message animations, then each local rider's place, uber, trick level and point
// challenge state.
void cOVStateHUD1P::onUpdate()
{
    t2Vector zero;
    t2Vector scale;
    t2Vector small;
    cBE::getBE()->getInterface(kInt_Newrace);
    mRenderFlags = D_00478078[cBENewRaceInterface::newRace.cGameEvent] | (mRenderFlags & 0x70000);
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int mode = cBENewRaceInterface::newRace.cGameMode;
    int heatScores = false;
    if (gameModeMan->iHeatNum == 2) {
        heatScores = static_cast<unsigned int>(mode - 1) <= static_cast<unsigned int>(gameModeMan->iHeatNum);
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
        if (cBENewRaceInterface::newRace.cGamePath != 2 || network->getIsNetworkGame()) {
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
        if (mBigRadioAnimFrame < 0.0f) {
            mBigRadioAnimFrame = 0.0f;
            mBigRadioBkgdAnimFrame = 0.0f;
            mBigRadioTextAnimFrame = 0.0f;
            mBigRadioTextLinesNum = 0;
            mBigRadioTextLineSongIndexMax = 0;
            zero.x = 0.0f;
            zero.y = 0.0f;
            float width = 0.0f;
            float height = 0.0f;
            D_00477120.getScale(scale);
            mpHUDFont->setScale(scale);
            small.x = scale.x * 0.7500171661f;
            small.y = scale.y * 0.7500171661f;
            Unknown428->setScale(small);
            mpHUDFont->setShadowOffset(zero);
            Unknown428->setShadowOffset(zero);
            float lineHeight = Unknown428->getMaxCharHeight() * scale.y * 0.7500171661f;
            cSSXAudio* audio = cAudioInterface::bxAudio();
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, D_004A227C);
            mBigRadioText[mBigRadioTextLinesNum].width =
                mpHUDFont->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            height = 20.99884033f;
            mBigRadioText[mBigRadioTextLinesNum].height = height;
            mBigRadioTextLinesNum++;
            const char* title = audio->GetMusicSys()->func_002B40F0(-1);
            do {
                title = Unknown428->textSmartLimit(Unknown428->Scale.x, title, 300.0f,
                                                   mBigRadioText[mBigRadioTextLinesNum].text, 0x60);
                mBigRadioText[mBigRadioTextLinesNum].width =
                    Unknown428->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
                if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                    width = mBigRadioText[mBigRadioTextLinesNum].width;
                }
                mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
                height += mBigRadioText[mBigRadioTextLinesNum].height;
                mBigRadioTextLineSongIndexMax = mBigRadioTextLinesNum++;
            } while (title);
            height += 2.999871016f;
            mBigRadioText[mBigRadioTextLineSongIndexMax].height += 2.999871016f;
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, audio->GetMusicSys()->func_002B4120(-1));
            mBigRadioText[mBigRadioTextLinesNum].width =
                Unknown428->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
            height += mBigRadioText[mBigRadioTextLinesNum++].height;
            strcpy(mBigRadioText[mBigRadioTextLinesNum].text, audio->GetMusicSys()->func_002B4150(-1));
            mBigRadioText[mBigRadioTextLinesNum].width =
                Unknown428->textExtent(mBigRadioText[mBigRadioTextLinesNum].text, 0, false);
            if (width < mBigRadioText[mBigRadioTextLinesNum].width) {
                width = mBigRadioText[mBigRadioTextLinesNum].width;
            }
            mBigRadioText[mBigRadioTextLinesNum].height = lineHeight;
            height += mBigRadioText[mBigRadioTextLinesNum++].height;
            t2Vector one(1.0f, 1.0f);
            small.y = 2.0f;
            small.x = 2.0f;
            mBigRadioBkgdSize.x = width + 40.0f;
            mBigRadioBkgdSize.y = height + 28.00471306f;
            mpHUDFont->setScale(one);
            Unknown428->setScale(one);
            mpHUDFont->setShadowOffset(small);
            Unknown428->setShadowOffset(small);
        } else {
            float frame = mBigRadioAnimFrame += 0.01666666754f;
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
        int countDown;
        if (timer == 1) {
            countDown = false;
            ticks = SSXApp->getGame()->getAI()->getEventTimerTick();
            if (gameModeMan->bIsTimedEvent) {
                countDown = !cBERules::getNoCheckPoints() ? timer : 0;
            }
            if (countDown) {
                ticks = static_cast<unsigned int>(SSXApp->getGameManager()->uiTimeLimit * 0.01666666754f) * 60 - ticks;
            }
        } else {
            ticks = wscript->MissionTicks;
            countDown = wscript->MissionTicksDir < 0;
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
                    whole += ticks - whole * 60 > 0;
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
    if (Unknown160 && !mbHideHUD && !mHideHUDOV) {
        mRenderFlags |= 0x80000;
        updateAnimPlayCycle(Unknown164, 0.01666666754f, 1.0f);
        if (!updateAnimPlayOnce(Unknown168, 0.01666666754f, 5.0f)) {
            Unknown160 = 0;
            Unknown164 = 0.0f;
            mRenderFlags &= ~0x80000;
            Unknown168 = 0.0f;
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
        info.renderCenterAreaDisplay = 0;
        if (info.rider < 0) {
            break;
        }
        cRider* rider = SSXApp->getGame()->getAI()->getRider(info.rider);
        if (heatScores) {
            info.pointOffset = gameModeMan->getHeatScore(rider->getAIIndex(), 0);
        }
        if (mode != 4 && rider->isPastFinishLine()) {
            if (rider->getDidNotFinish()) {
                info.renderCenterAreaDisplay = 2;
            } else {
                info.renderCenterAreaDisplay = 1;
            }
            info.renderFilterMask = ~0x100000;
            continue;
        }
        if (newPlayer->hasVisitedPeakWC(info.rider, static_cast<eBEPeakID>(1)) ||
            newPlayer->hasVisitedPeakWC(info.rider, static_cast<eBEPeakID>(2))) {
            info.renderFilterMask |= 0x1000000;
        }
        cRiderMetrix* metrix = rider->getMetrix();
        if (mRenderFlags & 0x100000) {
            if ((mRenderFlags & 4) &&
                (metrix->hasActiveHUDfx(kHFX_CheckpointTime) || metrix->hasActiveHUDfx(kHFX_SplitTime) ||
                 metrix->hasActiveHUDfx(kHFX_SplitPoints))) {
                info.renderFilterMask |= 0x100000;
            } else if (metrix->hasActiveHUDfx(kHFX_WrongWay)) {
                info.renderCenterAreaDisplay = 4;
            } else if ((mRenderFlags & 0x4000) && metrix->hasActiveHUDfx(kHFX_EarnMonsterTrick)) {
                info.renderCenterAreaDisplay = 5;
            } else if (metrix->hasActiveHUDfx(kHFX_Frag)) {
                info.renderCenterAreaDisplay = 6;
            }
        }
        if (metrix->hasActiveHUDfx(kHFX_EarnCollectible)) {
            info.renderAddMask |= 0x80;
            info.renderFilterMask |= 0x8400031;
            if (info.renderCenterAreaDisplay == 0 || info.renderCenterAreaDisplay >= 4) {
                info.renderCenterAreaDisplay = 3;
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
                info.uberGlowColour = D_004C8428;
            } else if (fx->Data < 10) {
                info.uberGlowColour = D_004C8448;
            } else if (fx->Data == 10) {
                info.uberGlowColour = D_004C8468;
            } else {
                info.uberGlowColour = D_004C8488;
            }
            float percent = fx->getAnimPercent();
            if (percent == 1.0f) {
                info.uberGlowFrame = -1.0f;
                mTextUberIndexLast = (mTextUberIndexLast + 1) % 2;
                makeTextPictLine(&mTextUberHelp, D_004A21D0[mTextUberIndexLast], Unknown428, D_004A4F50);
            } else {
                if (info.uberGlowFrame < 0.0f) {
                    info.uberGlowFrame = 1.0f;
                } else {
                    updateAnimPlayCycle(info.uberGlowFrame,
                                        0.03333333507f / ((1.0f - percent) * 0.9104143977f + 0.0299725607f), 2.0f);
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
    D_004A275C = (static_cast<int>(mRenderFlags) >> 6) & 1;
    func_0020ED20();
}
#endif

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
