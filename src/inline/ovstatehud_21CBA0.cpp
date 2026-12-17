// The HUD's deferred code at the end of the front-end unity unit (after fe/all_in_one_fe2's initialiser): the
// cOVStateHUD1P and standings screens' constructors and destructors, header inline copies (pragma
// ovstateeventresults.h) and the HUD render helpers GCC emitted out of line here. cOVStateHUD1P's own code is
// fe/ovstatehud (0x1E92A8).
#include "common.h"
#include "be/beintmission.h"
#include "main/sectionman.h"
#include "eamath.h"
#include "be/beintoption.h"
#include "path/pathsys.h"
#include <string.h>
#include "fe/textpictline.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "argb.h"
#ifdef SKIP_ASM
#pragma implementation "ovstateeventresults.h"
#endif
#include "ui/uiicon.h"
#include <stdarg.h>
#include <stdio.h>
#include "bx/hashname.h"
#include "fe/ovstatehud.h"
#include "fe/ovstatehiscorelist.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "ui/uiengine.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "main/gamemodeman.h"
#include "confman/cmfe.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A22E8[] = "*";
// The next two are cOVStateHUD1P::renderTime's (fe/ovstatehud, 0x1F1840): retail puts them between
// this unit's own .sdata strings, so they are defined here.
char D_004A22F0[] = "%02d";
char D_004A22F8[] = ".%02d";
char D_004A2300[] = "%d/%d";
char D_004A2308[] = "KM/H";
char D_004A2310[] = "MPH";
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", __13cOVStateHUD1P);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P() : cUIState(0)
{
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_13cOVStateHUD1P);
#ifdef SKIP_ASM
cOVStateHUD1P::~cOVStateHUD1P()
{
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", __Q27cUIIcon9tAttrIcon);
#ifdef SKIP_ASM
cUIIcon::tAttrIcon::tAttrIcon()
{
    mIconTiled = false;
    mIconFlip = false;
    mIconRotate = 0;
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_23cOVState_HEAT_STANDINGS);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __23cOVState_HEAT_STANDINGSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_HEAT_STANDINGS::cOVState_HEAT_STANDINGS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_24cOVState_FINAL_STANDINGS);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __24cOVState_FINAL_STANDINGSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_FINAL_STANDINGS::cOVState_FINAL_STANDINGS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_30cOVState_PEAKCHALLENGE_RESULTS);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __30cOVState_PEAKCHALLENGE_RESULTSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_PEAKCHALLENGE_RESULTS::cOVState_PEAKCHALLENGE_RESULTS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_22cOVState_RACE_FINISHOV);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __22cOVState_RACE_FINISHOVP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_RACE_FINISHOV::cOVState_RACE_FINISHOV(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_29cOVState_BASSSP_QUAL_FINISHOV);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __29cOVState_BASSSP_QUAL_FINISHOVP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_BASSSP_QUAL_FINISHOV::cOVState_BASSSP_QUAL_FINISHOV(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_30cOVState_MULTIPLAYER_STANDINGS);

INCLUDE_ASM("inline/ovstatehud_21CBA0", __30cOVState_MULTIPLAYER_STANDINGSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_MULTIPLAYER_STANDINGS::cOVState_MULTIPLAYER_STANDINGS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", __19cOVStateHiScoreList);
#ifdef SKIP_ASM
cOVStateHiScoreList::cOVStateHiScoreList() : cOVState(0, kOVSTATE_NULL)
{
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", __19cOVStateHiScoreListP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVStateHiScoreList::cOVStateHiScoreList(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
{
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", _$_19cOVStateHiScoreList);
#ifdef SKIP_ASM
cOVStateHiScoreList::~cOVStateHiScoreList()
{
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", textf__5cFontffPCce);
#ifdef SKIP_ASM
void cFont::textf(float x, float y, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vtextf(x, y, format, args);
}
#endif

// Sets a vertex position's z and w (an inline call: retail walks a second pointer to the positions).
static inline void setZW(t4Vector& v, float z, float w)
{
    v.z = z;
    v.w = w;
}

// Places a quad's four vertices (top left, top right, bottom left, bottom right).
static inline void setQuadPos(tBxVertex* vertices, float x0, float y0, float x1, float y1)
{
    vertices[0].p.x = x0;
    vertices[0].p.y = y0;
    vertices[1].p.x = x1;
    vertices[1].p.y = y0;
    vertices[2].p.x = x0;
    vertices[2].p.y = y1;
    vertices[3].p.x = x1;
    vertices[3].p.y = y1;
}

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderBar__13cOVStateHUD1PfffPCQ213cOVStateHUD1P7tHUDDefciPCQ213cOVStateHUD1P10tBarConfigRC5tARGBiP5tRect);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderBar(float fill, float sx, float sy, const tHUDDef* defs, char element, int set,
                                  const tBarConfig* bar, const tARGB& colour, int flags, tRect* rect)
{
    t2Vector hudPos;
    t2Vector at;
    t2Vector size;
    t2Vector scale;
    t2Vector one;
    cTextureElement** textures = mpBoostElem[set];
    const tHUDDef* def = &defs[element];
    def->getPos(hudPos);
    def->getSize(size, 0);
    def->getScale(scale);
    scale.x *= sx;
    scale.y *= sy;
    size.x *= scale.x;
    size.y *= scale.y;
    scale.y *= bar->partScale;
    one.x = 1.0f;
    one.y = 1.0f;
    calcElemPos(at, hudPos, size, one, def->pivotX, def->pivotY, flags);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(def->layer);
    tBxVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].a = static_cast<int>(colour.A * 128.0f);
        vertices[i].r = static_cast<int>(colour.R * 128.0f);
        vertices[i].g = static_cast<int>(colour.G * 128.0f);
        vertices[i].b = static_cast<int>(colour.B * 128.0f);
        vertices[i].one = 1.0f;
        setZW(vertices[i].p, 0.0f, 1.0f);
    }
    if (fill == 1.0f) {
        if (rect != 0) {
            rect->X = at.x;
            rect->Y = at.y;
            rect->W = size.x;
            rect->H = size.y;
        }
        at.y += size.y;
        {
            cTextureElement* texture = textures[2];
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            float height = scale.y * 23.0f;
    vertices[0].u = texture->mLeft;
    vertices[0].v = texture->mTop;
    vertices[1].u = texture->mRight;
    vertices[1].v = texture->mTop;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            setQuadPos(vertices, at.x, at.y - height, at.x + size.x, at.y);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
            at.y -= height;
        }
        {
            cTextureElement* texture = textures[1];
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            float height = scale.y * 23.0f;
    vertices[0].u = texture->mLeft;
    vertices[0].v = texture->mTop;
    vertices[1].u = texture->mRight;
    vertices[1].v = texture->mTop;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            for (int i = 0; i < bar->numMidSegments; i++) {
                setQuadPos(vertices, at.x, at.y - height, at.x + size.x, at.y);
                cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
                at.y -= height;
            }
        }
        {
            cTextureElement* texture = textures[0];
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].u = texture->mLeft;
    vertices[0].v = texture->mTop;
    vertices[1].u = texture->mRight;
    vertices[1].v = texture->mTop;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            setQuadPos(vertices, at.x, at.y - scale.y * 31.0f, at.x + size.x, at.y);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        }
    } else {
        float bottom = at.y + size.y;
        float top = at.y + size.y * (1.0f - fill);
        if (rect != 0) {
            rect->X = at.x;
            rect->H = bottom - top;
            rect->W = size.x;
            rect->Y = top;
        }
        {
            cTextureElement* texture = textures[2];
            float height = scale.y * 23.0f;
            float y = bottom - height;
            float v = texture->mTop;
            bool clipped = y <= top;
            if (clipped) {
                v = v + (texture->mBottom - v) * (top - y) / height;
                y = top;
            }
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].u = texture->mLeft;
    vertices[0].v = v;
    vertices[1].u = texture->mRight;
    vertices[1].v = v;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
            bottom = y;
            if (clipped) {
                return;
            }
        }
        {
            cTextureElement* texture = textures[1];
            float height = scale.y * 23.0f;
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].u = texture->mLeft;
    vertices[0].v = texture->mTop;
    vertices[1].u = texture->mRight;
    vertices[1].v = texture->mTop;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            for (int i = 0; i < bar->numMidSegments; i++) {
                float y = bottom - height;
                bool last = y <= top;
                if (last) {
                    float v = texture->mTop + (texture->mBottom - texture->mTop) * (top - y) / height;
                    vertices[0].v = v;
                    vertices[1].v = v;
                    y = top;
                }
                setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
                cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
                bottom = y;
                if (last) {
                    return;
                }
            }
        }
        {
            cTextureElement* texture = textures[0];
            float height = scale.y * 31.0f;
            float y = bottom - height;
            float v = texture->mTop;
            bool clipped = y <= top;
            if (clipped) {
                v = v + (texture->mBottom - v) * (top - y) / height;
                y = top;
            }
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].u = texture->mLeft;
    vertices[0].v = v;
    vertices[1].u = texture->mRight;
    vertices[1].v = v;
    vertices[2].u = texture->mLeft;
    vertices[2].v = texture->mBottom;
    vertices[3].u = texture->mRight;
    vertices[3].v = texture->mBottom;
            setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        }
    }
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderWipeoutMeter__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPCQ213cOVStateHUD1P10tBarConfigfibR8t2Vectorf);
#ifdef SKIP_ASM
// The wipeout bar fill colour (a runtime-initialised tARGB global in .bss, not yet named).
extern const tARGB kWipeoutRecoverFillColour;

void cOVStateHUD1P::renderWipeoutMeter(const tHUDDef* pHUDDef, const tBarConfig* pConfig, float pct, int reflect, bool showHelpText,
                                       t2Vector& scaleMult, float alphaMult)
{
    int mapping = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                      ->getControllerMapping(mRiderInfo[reflect].rider);
    t2Vector hudPos;
    t2Vector scale;
    if (showHelpText) {
        tARGB colour;
        pHUDDef[kHUD_WipeOutRecoverMeterHelp].getPos(hudPos);
        pHUDDef[kHUD_WipeOutRecoverMeterHelp].getScale(scale);
        pHUDDef[kHUD_WipeOutRecoverMeterHelp].getColour(colour);
        if (mapping == 0) {
            drawTextPictLine(&mTextRecoverHelp, hudPos, scale, colour, pHUDDef[kHUD_WipeOutRecoverMeterHelp].pivotX,
                             pHUDDef[kHUD_WipeOutRecoverMeterHelp].pivotY);
        } else {
            drawTextPictLine(&mTextRecoverHelpAlt, hudPos, scale, colour, pHUDDef[kHUD_WipeOutRecoverMeterHelp].pivotX,
                             pHUDDef[kHUD_WipeOutRecoverMeterHelp].pivotY);
        }
    }
    t2Vector size;
    t2Vector at;
    t2Vector tmp;
    pHUDDef[kHUD_WipeOutRecoverMeter].getPos(hudPos);
    pHUDDef[kHUD_WipeOutRecoverMeter].getSize(size, 0);
    pHUDDef[kHUD_WipeOutRecoverMeter].getScale(scale);
    scale.x *= scaleMult.x;
    scale.y *= scaleMult.y;
    size.x *= scale.x;
    size.y *= scale.y;
    tmp.x = 1.0f;
    tmp.y = 1.0f;
    calcElemPos(at, hudPos, size, tmp, pHUDDef[kHUD_WipeOutRecoverMeter].pivotX, pHUDDef[kHUD_WipeOutRecoverMeter].pivotY,
                reflect);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_WipeOutRecoverMeter].layer);
    tBxVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].a = static_cast<int>(alphaMult * 128.0f);
        vertices[i].r = 0x80;
        vertices[i].g = 0x80;
        vertices[i].b = 0x80;
        vertices[i].one = 1.0f;
    }
    {
        cTextureElement* texture = mpGenTexElem[mapping == 0 ? 18 : 19];
        tmp.x = scale.x * 20.0f;
        tmp.y = scale.y * 20.0f;
        t2Vector iconPos;
        iconPos.x = at.x;
        iconPos.y = at.y + (size.y - tmp.y) * 0.5f;
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].u = texture->mLeft;
        vertices[0].v = texture->mTop;
        vertices[1].u = texture->mRight;
        vertices[1].v = texture->mTop;
        vertices[2].u = texture->mLeft;
        vertices[2].v = texture->mBottom;
        vertices[3].u = texture->mRight;
        vertices[3].v = texture->mBottom;
        vertices[0].p = t4Vector(iconPos.x, iconPos.y, 0.0f, 1.0f);
        vertices[1].p = t4Vector(iconPos.x + tmp.x, iconPos.y, 0.0f, 1.0f);
        vertices[2].p = t4Vector(iconPos.x, iconPos.y + tmp.y, 0.0f, 1.0f);
        vertices[3].p = t4Vector(iconPos.x + tmp.x, iconPos.y + tmp.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
    }
    float gap = tmp.x + scale.x * 3.0f;
    at.x += gap;
    size.x -= gap;
    tmp = at;
    float capWidth = scale.x * (pConfig->partScale * 9.0f);
    {
        cTextureElement* texture = mpGenTexElem[16];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].u = texture->mLeft;
        vertices[0].v = texture->mTop;
        vertices[1].u = texture->mRight;
        vertices[1].v = texture->mTop;
        vertices[2].u = texture->mLeft;
        vertices[2].v = texture->mBottom;
        vertices[3].u = texture->mRight;
        vertices[3].v = texture->mBottom;
        vertices[0].p = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].p = t4Vector(at.x + capWidth, at.y, 0.0f, 1.0f);
        vertices[2].p = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].p = t4Vector(at.x + capWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        at.x += capWidth;
    }
    if (pConfig->numMidSegments > 0) {
        cTextureElement* texture = mpGenTexElem[17];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        float midWidth = size.x - (capWidth + capWidth);
        vertices[0].u = texture->mLeft;
        vertices[0].v = texture->mTop;
        vertices[1].u = texture->mRight;
        vertices[1].v = texture->mTop;
        vertices[2].u = texture->mLeft;
        vertices[2].v = texture->mBottom;
        vertices[3].u = texture->mRight;
        vertices[3].v = texture->mBottom;
        vertices[0].p = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].p = t4Vector(at.x + midWidth, at.y, 0.0f, 1.0f);
        vertices[2].p = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].p = t4Vector(at.x + midWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        at.x += midWidth;
    }
    {
        cTextureElement* texture = mpGenTexElem[16];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].u = texture->mRight;
        vertices[0].v = texture->mTop;
        vertices[1].u = texture->mLeft;
        vertices[1].v = texture->mTop;
        vertices[2].u = texture->mRight;
        vertices[2].v = texture->mBottom;
        vertices[3].u = texture->mLeft;
        vertices[3].v = texture->mBottom;
        vertices[0].p = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].p = t4Vector(at.x + capWidth, at.y, 0.0f, 1.0f);
        vertices[2].p = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].p = t4Vector(at.x + capWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        at.x += capWidth;
    }
    if (pct <= 0.0f) {
        return;
    }
    static t2Vector inset(3.0f, 3.0f);
    t2Vector border;
    border.x = inset.x * scale.x;
    border.y = inset.y * scale.y;
    t2Vector fillSize;
    fillSize.x = (size.x - (border.x + border.x)) * pct;
    fillSize.y = size.y - (border.y + border.y);
    tARGB colour = kWipeoutRecoverFillColour;
    colour.A *= alphaMult;
    tmp.x += border.x;
    tmp.y += border.y;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_WipeOutRecoverMeter].layer + 1);
    t2Vector one;
    one.x = 1.0f;
    one.y = 1.0f;
    renderQuad(tmp, fillSize, one, colour);
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderRank__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoi);
#ifdef SKIP_ASM
// The place elements: [0]-[5] the digits, [6] the suffix, [7] the slash and [8] the rider count (unnamed table in
// .data; see docs/unnamed_symbols.md).
extern const cOVStateHUD1P::tHUDDef D_00477F30[9];

// Element 24 places the digit-and-suffix box. While rankAnimFrame >= 0 first place pulses in size and the other
// places fade in; while rankGlowFrame >= 0 the glow is drawn round the digit and the suffix one layer lower.
void cOVStateHUD1P::renderRank(const tHUDDef* pHUDDef, tHUDRiderInfo* pRiderInfo, int reflect)
{
    t2Vector scale;
    tARGB colour;
    t2Vector elemScale;
    t2Vector pos;
    t2Vector suffixSize;
    t2Vector digitSize;
    t2Vector boxSize;
    t2Vector at;
    tARGB totalColour;
    t2Vector totalSize;
    t2Vector suffixAt;
    scale.x = 1.0f;
    scale.y = 1.0f;
    float grow = 1.0f;
    cRider* rider = SSXApp->Game->AI->Riders[pRiderInfo->rider];
    D_00477F30[rider->RaceRanking].getColour(colour);
    float frame = pRiderInfo->rankAnimFrame;
    if (frame >= 0.0f) {
        if (rider->RaceRanking == 0) {
            grow = cSinCosTable::gSinCosTable[static_cast<int>(frame * 12.566371f * (256.0f / EA::Math::kPi)) & 0x1FF] *
                   cfm_sav::FE_HUD_Rank_kRankChangeScaleChangeMax *
                       (1.0f - frame * frame) +
                   grow;
        } else {
            colour.A *= frame * 0.5f + 0.5f;
        }
    }
    pHUDDef[kHUD_Rank].getScale(elemScale);
    pHUDDef[kHUD_Rank].getPos(pos);
    D_00477F30[6].getSize(suffixSize, 0);
    suffixSize.x *= elemScale.x;
    suffixSize.y *= elemScale.y;
    D_00477F30[rider->RaceRanking].getSize(digitSize, mpNumWhite[rider->RaceRanking]);
    digitSize.x *= elemScale.x;
    digitSize.y *= elemScale.y;
    boxSize.x = digitSize.x + suffixSize.x;
    boxSize.y = digitSize.y;
    calcElemPos(at, pos, boxSize, scale, pHUDDef[kHUD_Rank].pivotX, pHUDDef[kHUD_Rank].pivotY, reflect);
    at.x += digitSize.x;
    at.y += suffixSize.y;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_Rank].layer);
    D_00477F30[7].getColour(totalColour);
    D_00477F30[7].getSize(totalSize, 0);
    totalSize.x *= elemScale.x;
    totalSize.y *= elemScale.y;
    renderBitmap(mpNumSlash, at, totalSize, scale, totalColour);
    at.x += totalSize.x;
    D_00477F30[8].getColour(totalColour);
    D_00477F30[8].getSize(totalSize, 0);
    cBE::getBE()->getInterface(kInt_Newrace);
    renderBitmap(mpNumWhite[cBENewRaceInterface::newRace.iNumberRiders - 1], at, totalSize, elemScale, totalColour);
    if (grow != 1.0f) {
        digitSize.x *= grow;
        digitSize.y *= grow;
        suffixSize.x *= grow;
        suffixSize.y *= grow;
        boxSize.x *= grow;
        boxSize.y *= grow;
    }
    calcElemPos(at, pos, boxSize, scale, pHUDDef[kHUD_Rank].pivotX, pHUDDef[kHUD_Rank].pivotY, reflect);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_Rank].layer);
    renderBitmap(mpNumWhite[rider->RaceRanking], at, digitSize, scale, colour);
    signed char ordinal = rider->RaceRanking < 4 ? rider->RaceRanking : 3;
    suffixAt = at;
    suffixAt.x += digitSize.x;
    renderBitmap(mpNumOrdinal[ordinal], suffixAt, suffixSize, scale, colour);
    if (pRiderInfo->rankGlowFrame >= 0.0f) {
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_Rank].layer - 1);
        renderGlow(colour, at, digitSize, pRiderInfo->rankGlowFrame, cfm_sav::FE_HUD_Rank_kRankGlowDimScale, cfm_sav::FE_HUD_Rank_kRankGlowDimScale, 0.5f, 1.0f);
        renderGlow(colour, suffixAt, suffixSize, pRiderInfo->rankGlowFrame, cfm_sav::FE_HUD_Rank_kRankGlowDimScale, cfm_sav::FE_HUD_Rank_kRankGlowDimScale, 0.5f, 1.0f);
    }
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", calcElemPosX__13cOVStateHUD1Pfffii);
#ifdef SKIP_ASM
float cOVStateHUD1P::calcElemPosX(float posX, float sizeX, float scaleX, int pivotX, int reflect)
{
    int side = pivotX;
    if (reflect & 1) {
        side = -pivotX;
        if (reflect & 2) {
            side = pivotX;
        }
        posX = 640.0f - posX;
    }
    if (side == 0) {
        posX -= scaleX * sizeX * 0.5f;
    } else if (side > 0) {
        posX -= scaleX * sizeX;
    }
    return posX;
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", calcElemPosY__13cOVStateHUD1Pfffi);
#ifdef SKIP_ASM
float cOVStateHUD1P::calcElemPosY(float posY, float sizeY, float scaleY, int pivotY)
{
    if (pivotY == 0) {
        posY -= scaleY * sizeY * 0.5f;
    } else if (pivotY > 0) {
        posY -= scaleY * sizeY;
    }
    return posY;
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderGlow__13cOVStateHUD1PG5tARGBG8t2VectorT2fffff);
#ifdef SKIP_ASM
// inline: renderUberChar, later in the file, has an inlined copy; renderRank, earlier, calls it.
inline void cOVStateHUD1P::renderGlow(tARGB colour, t2Vector pos, t2Vector size, float phase, float sx, float sy,
                                  float alphaMin, float alphaMax)
{
    float range = alphaMax - alphaMin;
    colour.A = colour.A * (alphaMin + (phase > 1.0f ? range * (2.0f - phase) : range * phase));
    float dw = size.x * (sx - 1.0f);
    float dh = size.y * (sy - 1.0f);
    pos.x -= dw * 0.5f;
    pos.y -= dh * 0.5f;
    size.x += dw;
    size.y += dh;
    int id = mGlow.mSourceShape;
    sDrawState* ds = cGraphicsMan::TheGraphicsMan->m_pCurrentDrawState;
    ds->m_textureState.m_texid[0] = id;
    t2Vector* p = &pos;
    if (size.x > 72.0f) {
        float mid = (mGlow.mLeft + mGlow.mRight) * 0.5f;
        float edge = 36.0f;
        renderGlowStrip(colour, *p, edge, size.y, mGlow.mLeft, mGlow.mTop, mid, mGlow.mBottom);
        p->x += edge;
        renderGlowStrip(colour, *p, size.x - 72.0f, size.y, mid, mGlow.mTop, mid, mGlow.mBottom);
        p->x += size.x - 72.0f;
        renderGlowStrip(colour, *p, edge, size.y, mid, mGlow.mTop, mGlow.mRight, mGlow.mBottom);
    } else {
        renderGlowStrip(colour, *p, size.x, size.y, mGlow.mLeft, mGlow.mTop, mGlow.mRight, mGlow.mBottom);
    }
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderGlowStrip__13cOVStateHUD1PRC5tARGBR8t2Vectorffffff);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderGlowStrip(const tARGB& colour, t2Vector& pos, float width, float height, float u0, float v0,
                                  float u1, float v1)
{
    if (height > 72.0f) {
        tBxVertex verts[8];
        for (int i = 0; i < 8; i++) {
            verts[i].a = static_cast<int>(colour.A * 128.0f);
            verts[i].r = static_cast<int>(colour.R * 128.0f);
            verts[i].g = static_cast<int>(colour.G * 128.0f);
            verts[i].b = static_cast<int>(colour.B * 128.0f);
            verts[i].one = 1.0f;
            if (i & 1) {
                verts[i].u = u1;
            } else {
                verts[i].u = u0;
            }
        }
        float mid = (v0 + v1) * 0.5f;
        verts[0].v = v0;
        verts[1].v = v0;
        verts[2].v = mid;
        verts[3].v = mid;
        verts[4].v = mid;
        verts[5].v = mid;
        verts[6].v = v1;
        verts[7].v = v1;
        verts[0].p = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
        verts[1].p = t4Vector(pos.x + width, pos.y, 0.0f, 1.0f);
        verts[2].p = t4Vector(pos.x, pos.y + 36.0f, 0.0f, 1.0f);
        verts[3].p = t4Vector(pos.x + width, pos.y + 36.0f, 0.0f, 1.0f);
        verts[4].p = t4Vector(pos.x, pos.y + height - 36.0f, 0.0f, 1.0f);
        verts[5].p = t4Vector(pos.x + width, pos.y + height - 36.0f, 0.0f, 1.0f);
        verts[6].p = t4Vector(pos.x, pos.y + height, 0.0f, 1.0f);
        verts[7].p = t4Vector(pos.x + width, pos.y + height, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(8, verts, 0);
    } else {
        tBxVertex verts[4];
        for (int i = 0; i < 4; i++) {
            verts[i].a = static_cast<int>(colour.A * 128.0f);
            verts[i].r = static_cast<int>(colour.R * 128.0f);
            verts[i].g = static_cast<int>(colour.G * 128.0f);
            verts[i].b = static_cast<int>(colour.B * 128.0f);
            verts[i].one = 1.0f;
            if (i & 1) {
                verts[i].u = u1;
            } else {
                verts[i].u = u0;
            }
        }
        verts[0].v = v0;
        verts[1].v = v0;
        verts[2].v = v1;
        verts[3].v = v1;
        verts[0].p = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
        verts[1].p = t4Vector(pos.x + width, pos.y, 0.0f, 1.0f);
        verts[2].p = t4Vector(pos.x, pos.y + height, 0.0f, 1.0f);
        verts[3].p = t4Vector(pos.x + width, pos.y + height, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    }
}
#endif

// 93.39%, see docs/problematic_functions.md.
INCLUDE_ASM("inline/ovstatehud_21CBA0", renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii);
#ifdef SKIP_ASM
// "UBERSUPER" (unnamed .sdata pointer; see docs/unnamed_symbols.md).
extern const char* kpUberSuperLetters;

// The letter's element is 30 + 2 * idx (with mode set, the mirrored order below) and its background the next one.
void cOVStateHUD1P::renderUberChar(const tHUDDef* defs, tHUDRiderInfo* info, int mode, int idx, t2Vector& scale,
                                   const t2Vector& bkgdScale, int kind, int layer)
{
    t2Vector one(1.0f, 1.0f);
    int order[9] = {36, 34, 32, 30, 46, 44, 42, 40, 38};
    char text[2] = "*";
    t2Vector pos;
    t2Vector size;
    t2Vector at;
    tARGB colour;
    signed char element;
    if (mode == 0) {
        element = idx * 2 + 30;
    } else {
        element = order[idx];
    }
    colour.A = 0.4f;
    colour.R = 1.0f;
    colour.G = 1.0f;
    colour.B = 1.0f;
    tARGB* c = &colour;
    if (kind == 2) {
        defs[element].getColour(*c);
    }
    text[0] = kpUberSuperLetters[idx];
    defs[element].getPos(pos);
    defs[element].getSize(size, 0);
    calcElemPos(at, pos, size, scale, defs[element].pivotX, defs[element].pivotY, mode);
    float& sx = scale.x;
    float& sy = scale.y;
    sx = sx * (1.0f / 18.0f) * size.x;
    sy = sy * (1.0f / 18.0f) * size.y;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[element].layer + layer);
    mpHUDFont->Color = colour;
    mpHUDFont->setScale(scale);
    mpHUDFont->text(at.x, at.y, text);
    mpHUDFont->setScale(one);
    if (kind != 0) {
        int bkgdElement = element + 1;
        const tHUDDef* bkgd = &defs[bkgdElement];
        bkgd->getPos(pos);
        bkgd->getSize(size, 0);
        size.x *= bkgdScale.x;
        size.y *= bkgdScale.y;
        calcElemPos(at, pos, size, one, defs[element].pivotX, defs[element].pivotY, mode);
        bkgd->getColour(*c);
        mpHUDFont->Color = colour;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(bkgd->layer + layer);
        renderBitmap(mpGenTexElem[0], at, size, one, *c);
        if (kind == 2 && info->uberGlowFrame >= 0.0f) {
            int under = layer - 1;
            cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(bkgd->layer + under);
            renderGlow(info->uberGlowColour, at, size, info->uberGlowFrame, 3.4f, 3.4f, cfm_sav::FE_HUD_Boost_kUberGlowAlphaMin,
                          cfm_sav::FE_HUD_Boost_kUberGlowAlphaMax);
        }
    }
}
#endif

// The icon colours by count (1 to 5); runtime-initialised tARGB globals in .bss, descriptive names.
extern const tARGB kTrickColourLevel1;
extern const tARGB kTrickColourLevel2;
extern const tARGB kTrickColourLevel3;
extern const tARGB kTrickColourLevel4;
extern const tARGB kTrickColourLevel5;

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderTrickLevel__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefiiPC8t2VectorT4f);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderTrickLevel(const tHUDDef* pHUDDef, int trickLevel, int reflect, const t2Vector* pOverrideCenterPos,
                                  const t2Vector* pScaleMult, float alphaMult)
{
    if (trickLevel > 0) {
        tARGB colours[5] = {kTrickColourLevel1, kTrickColourLevel2, kTrickColourLevel3, kTrickColourLevel4, kTrickColourLevel5};
        t2Vector hudPos;
        t2Vector at;
        t2Vector texSize;
        t2Vector scale;
        t2Vector size;
        pHUDDef[kHUD_TrickLevel].getPos(hudPos);
        pHUDDef[kHUD_TrickLevel].getSize(texSize, mpGenTexElem[3]);
        pHUDDef[kHUD_TrickLevel].getScale(scale);
        if (pScaleMult != 0) {
            scale.x *= pScaleMult->x;
            scale.y *= pScaleMult->y;
        }
        if (pOverrideCenterPos == 0) {
            size.x = texSize.x * trickLevel + (trickLevel - 1) * 2.0f;
            size.y = texSize.y;
            calcElemPos(at, hudPos, size, scale, pHUDDef[kHUD_TrickLevel].pivotX, pHUDDef[kHUD_TrickLevel].pivotY, reflect);
        } else {
            at = *pOverrideCenterPos;
            at.x -= (texSize.x * trickLevel + (trickLevel - 1) * 2.0f) * scale.x * 0.5f;
            at.y -= texSize.y * scale.y * 0.5f;
        }
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_TrickLevel].layer);
        float step = (texSize.x + 2.0f) * scale.x;
        tARGB colour = colours[trickLevel - 1];
        colour.A *= alphaMult;
        for (int i = 0; i < trickLevel; i++) {
            renderBitmap(mpGenTexElem[3], at, texSize, scale, colour);
            at.x += step;
        }
    }
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib);
#ifdef SKIP_ASM
// The finish text colour (a runtime-initialised tARGB global in .bss, not yet named).
extern const tARGB kFinishResultsMsgColour;

// The "fini" banner with the rider's final time (hh:mm:ss in the timed modes) or score centred under it, or the
// "timeup" banner alone.
void cOVStateHUD1P::renderFinishMessage(const tHUDDef* pHUDDef, tHUDRiderInfo* pRiderInfo, int reflect, bool outOfTime)
{
    t2Vector scale;
    t2Vector at;
    t2Vector hudPos;
    t2Vector size;
    t2Vector elemScale;
    tARGB colour;
    char text[64];
    tARGB textColour;
    int element = kHUD_Finish;
    cRider* rider = SSXApp->Game->AI->Riders[pRiderInfo->rider];
    cTextureElement* texture = mpGenTexElem[8];
    if (outOfTime) {
        texture = mpGenTexElem[2];
        element = kHUD_TimeExpired;
    }
    const tHUDDef& def = pHUDDef[element];
    scale.x = 1.0f;
    scale.y = 1.0f;
    def.getPos(hudPos);
    def.getSize(size, texture);
    def.getScale(elemScale);
    size.x *= elemScale.x;
    size.y *= elemScale.y;
    calcElemPos(at, hudPos, size, scale, def.pivotX, def.pivotY, reflect);
    def.getColour(colour);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(def.layer);
    renderBitmap(texture, at, size, scale, colour);
    if (!outOfTime) {
        cBE::getBE()->getInterface(kInt_Newrace);
        int mode = cBENewRaceInterface::newRace.cGameMode;
        int index = rider->getAIIndex();
        int value = cGameModeMan::uiFinalScores[index];
        if (mode == 0 || mode == 5) {
            int seconds = static_cast<int>(value * (1.0f / 60.0f));
            int rest = seconds % 3600;
            sprintf(text, "%02d:%02d:%02d", seconds / 3600, rest / 60, rest % 60);
        } else {
            sprintf(text, "%d", value + pRiderInfo->pointOffset);
        }
        at.x += size.x * 0.5f;
        at.y += size.y;
        elemScale.x *= cfm_sav::FE_HUD_Finish_kFinishResultsMsgScaleMult;
        elemScale.y *= cfm_sav::FE_HUD_Finish_kFinishResultsMsgScaleMult;
        mpHUDFont->setScale(elemScale);
        textColour = kFinishResultsMsgColour;
        mpHUDFont->Color = textColour;
        mpHUDFont->centertext(at.x, at.y, text);
        mpHUDFont->setScale(scale);
    }
}
#endif

INCLUDE_RODATA("inline/ovstatehud_21CBA0", D_00477F30);

INCLUDE_RODATA("inline/ovstatehud_21CBA0", D_00478008);

INCLUDE_RODATA("inline/ovstatehud_21CBA0", D_0047802C);

extern const tARGB kGetCollectibleCountChangeColour;

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderSectionStatus__13cOVStateHUD1PfPCQ213cOVStateHUD1P7tHUDDefP6cRideri);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderSectionStatus(float alpha, const tHUDDef* defs, cRider* rider, int flags)
{
    cSectionMan* sectionMan = SSXApp->getGame()->getSectionMan();
    eBELocationID location = sectionMan->mBELocationID;
    if (!sectionMan->isActive(location)) {
        return;
    }
    t2Vector one(1.0f, 1.0f);
    float grow = 1.0f;
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (alpha < cfm_sav::FE_HUD_Collectibles_kGetCollectibleAnimDuration) {
        grow = getConfirmScaleMult(alpha * 2.272963524f, cfm_sav::FE_HUD_Collectibles_kGetCollectibleScaleMultChangeMax);
    }
    t2Vector at;
    t2Vector pos;
    t2Vector size;
    t2Vector scale;
    defs[57].getPos(pos);
    defs[57].getSize(size, mpGenTexElem[5]);
    defs[57].getScale(scale);
    size.x *= grow;
    size.y *= grow;
    scale.x *= grow;
    scale.y *= grow;
    calcElemPos(at, pos, size, one, defs[57].pivotX, defs[57].pivotY, flags);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[57].layer);
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    renderBitmap(mpGenTexElem[5], at, size, one, colour);
    at.x += size.x;
    at.y += (size.y - mpHUDFont->getMaxCharHeight() * scale.y) * 0.5f;
    if (alpha > cfm_sav::FE_HUD_Collectibles_kGetCollectibleAnimDuration) {
        defs[57].getColour(colour);
    } else {
        colour = kGetCollectibleCountChangeColour;
    }
    mpHUDFont->setScale(scale);
    mpHUDFont->setColor(colour);
    char text[64];
    sprintf(text, "%d/%d", mission->getCurrentCollectForSection(rider->getAIIndex(), location),
            mission->getTotalCollectForSection(location));
    mpHUDFont->text(at.x, at.y, text);
    mpHUDFont->setScale(one);
}
#endif

extern const char D_004A2138[]; // "%d"
extern const tARGB kMissionStatusCompleteColour;
extern const tARGB kMissionStatusIncompleteColour;
extern const tARGB kMissionIDColour;

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderMissionIndicator__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDef);
#ifdef SKIP_ASM
// A component read by value (the const t2vect::x() and y() of the PSP build; no PS2 source name). GCC expands the
// inline call before the other operand, so this component is loaded first.
static inline float vecX(const t2Vector& v) { return v.x; }
static inline float vecY(const t2Vector& v) { return v.y; }
void cOVStateHUD1P::renderMissionIndicator(const tHUDDef* defs)
{
    static t2Vector one(1.0f, 1.0f);
    static t2Vector border(6.0f, 6.0f);
    static t2Vector iconSize(34.0f, 34.0f);
    t2Vector centre = border + iconSize * 0.5f;
    t2Vector at;
    tARGB colour;
    t2Vector pos;
    t2Vector size;
    const tHUDDef& def = defs[kHUD_MissionIndicator];
    int layer = def.layer;
    def.getPos(pos);
    def.getSize(size, mpGenTexElem[14]);
    calcElemPos(at, pos, size, one, def.pivotX, def.pivotY, 0);
    def.getColour(colour);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    renderBitmap(mpGenTexElem[14], at, size, one, colour);
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (!mission->isMissionCompleted(mLastMissionID)) {
        colour = kMissionStatusIncompleteColour;
    } else {
        colour = kMissionStatusCompleteColour;
    }
    // The PSP build has the same y from at.x.
    t2Vector iconAt(at.x + border.x, at.x + border.y);
    layer++;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    renderBitmap(mpGenTexElem[15], iconAt, iconSize, one, colour);
    float textHeight = mpHUDFont->getMaxCharHeight() * 0.3880567849f;
    int idx = mission->getMissionIdx(mLastMissionID);
    colour = kMissionIDColour;
    mpHUDFont->setColor(colour);
    {
        // setScale(kMissionIDScale, kMissionIDScale) written through references, as in cHUDRadar: the stores in
        // retail are not struct stores (the PSP setScale goes through t2vect::x() and y()), so the graphics manager
        // is loaded after them.
        cFont* font = mpHUDFont;
        float& scaleX = font->Scale.x;
        float& scaleY = font->Scale.y;
        scaleX = font->BaseScale.x * cfm_sav::FE_HUD_Mission_kMissionIDScale;
        scaleY = font->BaseScale.y * cfm_sav::FE_HUD_Mission_kMissionIDScale;
    }
    layer += 2;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    mpHUDFont->centertextf(at.x + vecX(centre), at.y + vecY(centre) - textHeight, D_004A2138, idx + 1);
    mpHUDFont->setScale(1.0f, 1.0f);
}
#endif

extern const char D_004A2138[]; // "%d"

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderSpeed__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefP6cRideri);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderSpeed(const tHUDDef* pHUDDef, cRider* pRider, int reflect)
{
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    tBEOptionDB options = option->getOptions();
    const char* kph = "KM/H";
    const char* mph = "MPH";
    const char* units = kph;
    float speed = cps2kph(~pRider->getVelocity());
    if (!options.iUseMetricUnits) {
        speed *= 0.621f;
        units = mph;
    }
    t2Vector pos;
    t2Vector scale;
    tARGB colour;
    pHUDDef[kHUD_Speed].getPos(pos);
    pHUDDef[kHUD_Speed].getScale(scale);
    pHUDDef[kHUD_Speed].getColour(colour);
    mpHUDFont->setColor(colour);
    mpHUDFont->setScale(scale);
    tRect rect;
    mpHUDFont->textExtent(units, &rect, false);
    t2Vector at;
    t2Vector size;
    size.x = rect.W;
    size.y = rect.H;
    calcElemPos(at, pos, size, t2Vector(1.0f, 1.0f), pHUDDef[kHUD_Speed].pivotX, pHUDDef[kHUD_Speed].pivotY, reflect);
    mpHUDFont->text(at.x, at.y, units);
    char text[8];
    sprintf(text, D_004A2138, static_cast<int>(speed + 0.5f));
    // A wider number gets a smaller grow.
    if (strlen(text) >= 3) {
        float grow = cfm_sav::FE_HUD_Speed_kSpeedScaleFontThreeDigit;
        scale.x *= grow;
        scale.y *= grow;
    } else {
        float grow = cfm_sav::FE_HUD_Speed_kSpeedScaleFontOneTwoDigit;
        scale.x *= grow;
        scale.y *= grow;
    }
    mpHUDFont->setScale(scale);
    at.x += size.x * 0.5f;
    at.y -= mpHUDFont->getMaxCharHeight() * scale.y * 0.5f + cfm_sav::FE_HUD_Speed_kSpeedDigitsOffsetY;
    mpHUDFont->centertext(at.x, at.y, text);
    mpHUDFont->setScale(t2Vector(1.0f, 1.0f));
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderBigRadio__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefb);
#ifdef SKIP_ASM
// The big radio text colours: lines past the song lines, the first line and the other song lines (runtime-initialised
// tARGB globals in .bss, descriptive names).
extern const tARGB kBigRadioTextGeneralColour;
extern const tARGB kBigRadioTextHeaderColour;
extern const tARGB kBigRadioTextSongColour;

// Draws the big radio box at HUD element 60: the background (the left, middle and right pieces of mpGenTexElem[20]
// to [22]), sliding in while mBigRadioBkgdAnimFrame is under 1, then the text lines, the first one in the HUD
// font, aligned by the element's pivotX.
void cOVStateHUD1P::renderBigRadio(const tHUDDef* defs, bool sideways)
{
    t2Vector one;
    tARGB colour;
    t2Vector pos;
    t2Vector scale;
    t2Vector size;
    t2Vector box;
    float invScale = 1.0f / cGraphicsMan::TheGraphicsMan->GetTVDisplayFormat().mfTVYScale;
    const tHUDDef* def = &defs[60];
    one.x = 1.0f;
    one.y = 1.0f;
    def->getPos(pos);
    def->getScale(scale);
    scale.y *= invScale;
    int alignX = def->pivotX;
    int layer = def->layer;
    size = mBigRadioBkgdSize;
    size.y *= invScale;
    calcElemPos(box, pos, size, one, alignX, def->pivotY, 0);
    if (mBigRadioBkgdAnimFrame < 1.0f) {
        float k = 1.0f - mBigRadioBkgdAnimFrame;
        k = k * k;
        if (sideways) {
            box.x -= k * (box.x + 30.0f + size.x);
        } else {
            box.y += k * (510.0f - box.y);
        }
    }
    defs[60].getColour(colour);

    {
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].a = 0x80;
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
        verts[i].one = 1.0f;
    }
    float widths[3] = {42.0f, size.x - 56.0f, 14.0f};
    float bottom = box.y + size.y;
    t2Vector corner = box;
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer);
    for (int i = 0; i < 3; i++) {
        const float& width = widths[i];
        cTextureElement* texture = mpGenTexElem[20 + i];
        float x1 = corner.x + width;
        verts[0].p = t4Vector(corner.x, corner.y, 0.0f, 1.0f);
        verts[1].p = t4Vector(x1, corner.y, 0.0f, 1.0f);
        verts[2].p = t4Vector(corner.x, bottom, 0.0f, 1.0f);
        verts[3].p = t4Vector(x1, bottom, 0.0f, 1.0f);
        verts[0].u = texture->mLeft;
        verts[0].v = texture->mTop;
        verts[1].u = texture->mRight;
        verts[1].v = texture->mTop;
        verts[2].u = texture->mLeft;
        verts[2].v = texture->mBottom;
        verts[3].u = texture->mRight;
        verts[3].v = texture->mBottom;
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
        corner.x = x1;
    }
    }

    t2Vector noShadow(0.0f, 0.0f);
    mpHUDFont->setScale(scale);
    mpFEFont->setScale(scale * cfm_sav::FE_HUD_BigRadio_kBigRadioInfoTextScaleMult);
    mpHUDFont->setShadowOffset(noShadow);
    mpFEFont->setShadowOffset(noShadow);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(layer + 2);
    box.y += cfm_sav::FE_HUD_BigRadio_kBigRadioBkgdMarginHeight;
    for (int i = 0; i < mBigRadioTextLinesNum; i++) {
        cFont* font = mpFEFont;
        if (i > mBigRadioTextLineSongIndexMax) {
            colour = kBigRadioTextGeneralColour;
        } else if (i == 0) {
            font = mpHUDFont;
            colour = kBigRadioTextHeaderColour;
        } else {
            colour = kBigRadioTextSongColour;
        }
        colour.A *= mBigRadioTextAnimFrame;
        font->setColor(colour);
        if (alignX < 0) {
            font->text(box.x + 20.0f, box.y, mBigRadioText[i].text);
        } else if (alignX > 0) {
            font->text(box.x - 20.0f - mBigRadioText[i].width, box.y, mBigRadioText[i].text);
        } else {
            font->text(box.x + (size.x - mBigRadioText[i].width) * 0.5f, box.y, mBigRadioText[i].text);
        }
        box.y += mBigRadioText[i].height * invScale;
    }
    t2Vector shadow(2.0f, 2.0f);
    mpHUDFont->setShadowOffset(shadow);
    mpFEFont->setShadowOffset(shadow);
}
#endif

INCLUDE_ASM("inline/ovstatehud_21CBA0", renderNISSkipMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDeff);
#ifdef SKIP_ASM
// Draws the NIS skip prompt line (mSkipMessage) at element kHUD_NISSkipMessage, fading in up to frame 0.5 and out
// after it. While a video plays on a non-widescreen display, the line is squashed to 0.75 high and moved up 60.
// PSP name and signature.
void cOVStateHUD1P::renderNISSkipMessage(const tHUDDef* pHUDDef, float animFrame)
{
    t2Vector pos;
    t2Vector scale;
    tBEOptionDB options;
    tARGB colour;
    t2Vector shadow;
    const tHUDDef* def = &pHUDDef[kHUD_NISSkipMessage];
    def->getPos(pos);
    def->getScale(scale);
    cBE::getBE()->getInterface(kInt_Option); // looked up but unused: the options are read from the static copy
    options = cBEOptionInterface::mOption;
    if (ScriptEngine->mIsPlaying && options.iUseWidescreen != 2) {
        scale.y *= 0.75f;
        pos.y -= 60.0f;
    }
    pHUDDef[kHUD_NISSkipMessage].getColour(colour);
    if (animFrame <= 0.5f) {
        colour.A *= animFrame * 2.0f;
    } else {
        colour.A *= (1.0f - animFrame) * 2.0f;
    }
    shadow.x = 2.0f;
    shadow.y = 2.0f;
    mSkipMessage.pFont->setShadowOffset(shadow);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(pHUDDef[kHUD_NISSkipMessage].layer);
    drawTextPictLine(&mSkipMessage, pos, scale, colour, pHUDDef[kHUD_NISSkipMessage].pivotX,
                     pHUDDef[kHUD_NISSkipMessage].pivotY);
}
#endif
