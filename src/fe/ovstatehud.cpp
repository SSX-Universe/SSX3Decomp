#include "common.h"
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

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A22E8[] = "*";
#endif

INCLUDE_ASM("fe/ovstatehud", __13cOVStateHUD1P);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P() : cUIState(0)
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", _$_13cOVStateHUD1P);
#ifdef SKIP_ASM
cOVStateHUD1P::~cOVStateHUD1P()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __Q27cUIIcon9tAttrIcon);
#ifdef SKIP_ASM
cUIIcon::tAttrIcon::tAttrIcon()
{
    mIconTiled = false;
    mIconFlip = false;
    mIconRotate = 0;
}
#endif

INCLUDE_ASM("fe/ovstatehud", _$_23cOVState_HEAT_STANDINGS);
#ifdef SKIP_ASM
cOVState_HEAT_STANDINGS::~cOVState_HEAT_STANDINGS()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __23cOVState_HEAT_STANDINGSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_HEAT_STANDINGS::cOVState_HEAT_STANDINGS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", _$_24cOVState_FINAL_STANDINGS);
#ifdef SKIP_ASM
cOVState_FINAL_STANDINGS::~cOVState_FINAL_STANDINGS()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __24cOVState_FINAL_STANDINGSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cOVState_FINAL_STANDINGS::cOVState_FINAL_STANDINGS(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", _$_21cUnknownOVState473ED8);
#ifdef SKIP_ASM
cUnknownOVState473ED8::~cUnknownOVState473ED8()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __21cUnknownOVState473ED8P9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cUnknownOVState473ED8::cUnknownOVState473ED8(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", _$_21cUnknownOVState473E00);
#ifdef SKIP_ASM
cUnknownOVState473E00::~cUnknownOVState473E00()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __21cUnknownOVState473E00P9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cUnknownOVState473E00::cUnknownOVState473E00(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", _$_21cUnknownOVState473D28);
#ifdef SKIP_ASM
cUnknownOVState473D28::~cUnknownOVState473D28()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __21cUnknownOVState473D28P9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cUnknownOVState473D28::cUnknownOVState473D28(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", _$_21cUnknownOVState473C50);
#ifdef SKIP_ASM
cUnknownOVState473C50::~cUnknownOVState473C50()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __21cUnknownOVState473C50P9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cUnknownOVState473C50::cUnknownOVState473C50(cUIEngine*, tOVStateEnum) (inline in the header).
#endif

INCLUDE_ASM("fe/ovstatehud", __19cOVStateHiScoreList);
#ifdef SKIP_ASM
cOVStateHiScoreList::cOVStateHiScoreList() : cOVState(0, kOVSTATE_NULL)
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", __19cOVStateHiScoreListP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVStateHiScoreList::cOVStateHiScoreList(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", _$_19cOVStateHiScoreList);
#ifdef SKIP_ASM
cOVStateHiScoreList::~cOVStateHiScoreList()
{
}
#endif

INCLUDE_ASM("fe/ovstatehud", textf__5cFontffPCce);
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
static inline void setQuadPos(tUnknownMenuVertex* vertices, float x0, float y0, float x1, float y1)
{
    vertices[0].Position.x = x0;
    vertices[0].Position.y = y0;
    vertices[1].Position.x = x1;
    vertices[1].Position.y = y0;
    vertices[2].Position.x = x0;
    vertices[2].Position.y = y1;
    vertices[3].Position.x = x1;
    vertices[3].Position.y = y1;
}

INCLUDE_ASM("fe/ovstatehud", func_0021D1A0__13cOVStateHUD1PfffPCQ213cOVStateHUD1P7tHUDDefciPCQ213cOVStateHUD1P10tBarConfigRC5tARGBiP5tRect);
#ifdef SKIP_ASM
void cOVStateHUD1P::func_0021D1A0(float fill, float sx, float sy, const tHUDDef* defs, char element, int set,
                                  const tBarConfig* bar, const tARGB& colour, int flags, tRect* rect)
{
    t2Vector hudPos;
    t2Vector at;
    t2Vector size;
    t2Vector scale;
    t2Vector one;
    cTextureElement** textures = Unknown4FC[set];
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
    tUnknownMenuVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].A = static_cast<int>(colour.A * 128.0f);
        vertices[i].R = static_cast<int>(colour.R * 128.0f);
        vertices[i].G = static_cast<int>(colour.G * 128.0f);
        vertices[i].B = static_cast<int>(colour.B * 128.0f);
        vertices[i].Uv.z = 1.0f;
        setZW(vertices[i].Position, 0.0f, 1.0f);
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
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = texture->mTop;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = texture->mTop;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            setQuadPos(vertices, at.x, at.y - height, at.x + size.x, at.y);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
            at.y -= height;
        }
        {
            cTextureElement* texture = textures[1];
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            float height = scale.y * 23.0f;
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = texture->mTop;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = texture->mTop;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            for (int i = 0; i < bar->numMidSegments; i++) {
                setQuadPos(vertices, at.x, at.y - height, at.x + size.x, at.y);
                cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
                at.y -= height;
            }
        }
        {
            cTextureElement* texture = textures[0];
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = texture->mTop;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = texture->mTop;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            setQuadPos(vertices, at.x, at.y - scale.y * 31.0f, at.x + size.x, at.y);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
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
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = v;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = v;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
            bottom = y;
            if (clipped) {
                return;
            }
        }
        {
            cTextureElement* texture = textures[1];
            float height = scale.y * 23.0f;
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = texture->mTop;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = texture->mTop;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            for (int i = 0; i < bar->numMidSegments; i++) {
                float y = bottom - height;
                bool last = y <= top;
                if (last) {
                    float v = texture->mTop + (texture->mBottom - texture->mTop) * (top - y) / height;
                    vertices[0].Uv.y = v;
                    vertices[1].Uv.y = v;
                    y = top;
                }
                setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
                cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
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
    vertices[0].Uv.x = texture->mLeft;
    vertices[0].Uv.y = v;
    vertices[1].Uv.x = texture->mRight;
    vertices[1].Uv.y = v;
    vertices[2].Uv.x = texture->mLeft;
    vertices[2].Uv.y = texture->mBottom;
    vertices[3].Uv.x = texture->mRight;
    vertices[3].Uv.y = texture->mBottom;
            setQuadPos(vertices, at.x, y, at.x + size.x, bottom);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderWipeoutMeter__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPCQ213cOVStateHUD1P10tBarConfigfibR8t2Vectorf);
#ifdef SKIP_ASM
// The wipeout bar fill colour (a runtime-initialised tARGB global in .bss, not yet named).
extern const tARGB D_004C8668;

void cOVStateHUD1P::renderWipeoutMeter(const tHUDDef* defs, const tBarConfig* bar, float fill, int idx, bool help,
                                       t2Vector& scaleMul, float alpha)
{
    int mapping = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                      ->getControllerMapping(mRiderInfo[idx].rider);
    t2Vector hudPos;
    t2Vector scale;
    if (help) {
        tARGB colour;
        defs[kHUD_WipeOutRecoverMeterHelp].getPos(hudPos);
        defs[kHUD_WipeOutRecoverMeterHelp].getScale(scale);
        defs[kHUD_WipeOutRecoverMeterHelp].getColour(colour);
        if (mapping == 0) {
            drawTextPictLine(&mTextRecoverHelp, hudPos, scale, colour, defs[kHUD_WipeOutRecoverMeterHelp].pivotX,
                             defs[kHUD_WipeOutRecoverMeterHelp].pivotY);
        } else {
            drawTextPictLine(&mTextRecoverHelpAlt, hudPos, scale, colour, defs[kHUD_WipeOutRecoverMeterHelp].pivotX,
                             defs[kHUD_WipeOutRecoverMeterHelp].pivotY);
        }
    }
    t2Vector size;
    t2Vector at;
    t2Vector tmp;
    defs[kHUD_WipeOutRecoverMeter].getPos(hudPos);
    defs[kHUD_WipeOutRecoverMeter].getSize(size, 0);
    defs[kHUD_WipeOutRecoverMeter].getScale(scale);
    scale.x *= scaleMul.x;
    scale.y *= scaleMul.y;
    size.x *= scale.x;
    size.y *= scale.y;
    tmp.x = 1.0f;
    tmp.y = 1.0f;
    calcElemPos(at, hudPos, size, tmp, defs[kHUD_WipeOutRecoverMeter].pivotX, defs[kHUD_WipeOutRecoverMeter].pivotY,
                idx);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_WipeOutRecoverMeter].layer);
    tUnknownMenuVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].A = static_cast<int>(alpha * 128.0f);
        vertices[i].R = 0x80;
        vertices[i].G = 0x80;
        vertices[i].B = 0x80;
        vertices[i].Uv.z = 1.0f;
    }
    {
        cTextureElement* texture = mpGenTexElem[mapping == 0 ? 18 : 19];
        tmp.x = scale.x * 20.0f;
        tmp.y = scale.y * 20.0f;
        t2Vector iconPos;
        iconPos.x = at.x;
        iconPos.y = at.y + (size.y - tmp.y) * 0.5f;
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].Uv.x = texture->mLeft;
        vertices[0].Uv.y = texture->mTop;
        vertices[1].Uv.x = texture->mRight;
        vertices[1].Uv.y = texture->mTop;
        vertices[2].Uv.x = texture->mLeft;
        vertices[2].Uv.y = texture->mBottom;
        vertices[3].Uv.x = texture->mRight;
        vertices[3].Uv.y = texture->mBottom;
        vertices[0].Position = t4Vector(iconPos.x, iconPos.y, 0.0f, 1.0f);
        vertices[1].Position = t4Vector(iconPos.x + tmp.x, iconPos.y, 0.0f, 1.0f);
        vertices[2].Position = t4Vector(iconPos.x, iconPos.y + tmp.y, 0.0f, 1.0f);
        vertices[3].Position = t4Vector(iconPos.x + tmp.x, iconPos.y + tmp.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
    }
    float gap = tmp.x + scale.x * 3.0f;
    at.x += gap;
    size.x -= gap;
    tmp = at;
    float capWidth = scale.x * (bar->partScale * 9.0f);
    {
        cTextureElement* texture = mpGenTexElem[16];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].Uv.x = texture->mLeft;
        vertices[0].Uv.y = texture->mTop;
        vertices[1].Uv.x = texture->mRight;
        vertices[1].Uv.y = texture->mTop;
        vertices[2].Uv.x = texture->mLeft;
        vertices[2].Uv.y = texture->mBottom;
        vertices[3].Uv.x = texture->mRight;
        vertices[3].Uv.y = texture->mBottom;
        vertices[0].Position = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].Position = t4Vector(at.x + capWidth, at.y, 0.0f, 1.0f);
        vertices[2].Position = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].Position = t4Vector(at.x + capWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
        at.x += capWidth;
    }
    if (bar->numMidSegments > 0) {
        cTextureElement* texture = mpGenTexElem[17];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        float midWidth = size.x - (capWidth + capWidth);
        vertices[0].Uv.x = texture->mLeft;
        vertices[0].Uv.y = texture->mTop;
        vertices[1].Uv.x = texture->mRight;
        vertices[1].Uv.y = texture->mTop;
        vertices[2].Uv.x = texture->mLeft;
        vertices[2].Uv.y = texture->mBottom;
        vertices[3].Uv.x = texture->mRight;
        vertices[3].Uv.y = texture->mBottom;
        vertices[0].Position = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].Position = t4Vector(at.x + midWidth, at.y, 0.0f, 1.0f);
        vertices[2].Position = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].Position = t4Vector(at.x + midWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
        at.x += midWidth;
    }
    {
        cTextureElement* texture = mpGenTexElem[16];
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        vertices[0].Uv.x = texture->mRight;
        vertices[0].Uv.y = texture->mTop;
        vertices[1].Uv.x = texture->mLeft;
        vertices[1].Uv.y = texture->mTop;
        vertices[2].Uv.x = texture->mRight;
        vertices[2].Uv.y = texture->mBottom;
        vertices[3].Uv.x = texture->mLeft;
        vertices[3].Uv.y = texture->mBottom;
        vertices[0].Position = t4Vector(at.x, at.y, 0.0f, 1.0f);
        vertices[1].Position = t4Vector(at.x + capWidth, at.y, 0.0f, 1.0f);
        vertices[2].Position = t4Vector(at.x, at.y + size.y, 0.0f, 1.0f);
        vertices[3].Position = t4Vector(at.x + capWidth, at.y + size.y, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
        at.x += capWidth;
    }
    if (fill <= 0.0f) {
        return;
    }
    static t2Vector inset(3.0f, 3.0f);
    t2Vector border;
    border.x = inset.x * scale.x;
    border.y = inset.y * scale.y;
    t2Vector fillSize;
    fillSize.x = (size.x - (border.x + border.x)) * fill;
    fillSize.y = size.y - (border.y + border.y);
    tARGB colour = D_004C8668;
    colour.A *= alpha;
    tmp.x += border.x;
    tmp.y += border.y;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_WipeOutRecoverMeter].layer + 1);
    t2Vector one;
    one.x = 1.0f;
    one.y = 1.0f;
    renderQuad(tmp, fillSize, one, colour);
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderRank__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoi);
#ifdef SKIP_ASM
// The place elements: [0]-[5] the digits, [6] the suffix, [7] the slash and [8] the rider count (unnamed table in
// .data; see docs/unnamed_symbols.md).
extern const cOVStateHUD1P::tHUDDef D_00477F30[9];

// Element 24 places the digit-and-suffix box. While rankAnimFrame >= 0 first place pulses in size and the other
// places fade in; while rankGlowFrame >= 0 the glow is drawn round the digit and the suffix one layer lower.
void cOVStateHUD1P::renderRank(const tHUDDef* defs, tHUDRiderInfo* info, int flags)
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
    t2Vector glowPos;
    t2Vector glowSize;
    t2Vector glowSize2;
    scale.x = 1.0f;
    scale.y = 1.0f;
    float grow = 1.0f;
    cRider* rider = SSXApp->Game->AI->Riders[info->rider];
    D_00477F30[rider->RaceRanking].getColour(colour);
    float frame = info->rankAnimFrame;
    if (frame >= 0.0f) {
        if (rider->RaceRanking == 0) {
            grow = cSinCosTable::gSinCosTable[static_cast<int>(frame * 12.566371f * (256.0f / EA::Math::kPi)) & 0x1FF] *
                   0.19963631f *
                       (1.0f - frame * frame) +
                   grow;
        } else {
            colour.A *= frame * 0.5f + 0.5f;
        }
    }
    defs[kHUD_Rank].getScale(elemScale);
    defs[kHUD_Rank].getPos(pos);
    D_00477F30[6].getSize(suffixSize, 0);
    suffixSize.x *= elemScale.x;
    suffixSize.y *= elemScale.y;
    D_00477F30[rider->RaceRanking].getSize(digitSize, mpNumWhite[rider->RaceRanking]);
    digitSize.x *= elemScale.x;
    digitSize.y *= elemScale.y;
    boxSize.x = digitSize.x + suffixSize.x;
    boxSize.y = digitSize.y;
    calcElemPos(at, pos, boxSize, scale, defs[kHUD_Rank].pivotX, defs[kHUD_Rank].pivotY, flags);
    at.x += digitSize.x;
    at.y += suffixSize.y;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_Rank].layer);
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
    calcElemPos(at, pos, boxSize, scale, defs[kHUD_Rank].pivotX, defs[kHUD_Rank].pivotY, flags);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_Rank].layer);
    renderBitmap(mpNumWhite[rider->RaceRanking], at, digitSize, scale, colour);
    signed char ordinal = rider->RaceRanking < 4 ? rider->RaceRanking : 3;
    suffixAt = at;
    suffixAt.x += digitSize.x;
    renderBitmap(mpNumOrdinal[ordinal], suffixAt, suffixSize, scale, colour);
    if (info->rankGlowFrame >= 0.0f) {
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_Rank].layer - 1);
        glowPos = at;
        glowSize = digitSize;
        renderGlow(colour, glowPos, glowSize, info->rankGlowFrame, 1.8101751f, 1.8101751f, 0.5f, 1.0f);
        glowPos = suffixAt;
        glowSize2 = suffixSize;
        renderGlow(colour, glowPos, glowSize2, info->rankGlowFrame, 1.8101751f, 1.8101751f, 0.5f, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", calcElemPosX__13cOVStateHUD1Pfffii);
#ifdef SKIP_ASM
float cOVStateHUD1P::calcElemPosX(float x, float width, float scale, int align, int flags)
{
    int side = align;
    if (flags & 1) {
        side = -align;
        if (flags & 2) {
            side = align;
        }
        x = 640.0f - x;
    }
    if (side == 0) {
        x -= scale * width * 0.5f;
    } else if (side > 0) {
        x -= scale * width;
    }
    return x;
}
#endif

INCLUDE_ASM("fe/ovstatehud", calcElemPosY__13cOVStateHUD1Pfffi);
#ifdef SKIP_ASM
float cOVStateHUD1P::calcElemPosY(float y, float height, float scale, int align)
{
    if (align == 0) {
        y -= scale * height * 0.5f;
    } else if (align > 0) {
        y -= scale * height;
    }
    return y;
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderGlow__13cOVStateHUD1PRC5tARGBR8t2VectorT2fffff);
#ifdef SKIP_ASM
// inline: renderUberChar, later in the file, has an inlined copy; renderRank, earlier, calls it.
inline void cOVStateHUD1P::renderGlow(const tARGB& colour, t2Vector& pos, t2Vector& size, float phase, float sx, float sy,
                                  float alphaMin, float alphaMax)
{
    tARGB col = colour;
    tARGB* c = &col;
    float range = alphaMax - alphaMin;
    c->A = c->A * (alphaMin + (phase > 1.0f ? range * (2.0f - phase) : range * phase));
    float dw = size.x * (sx - 1.0f);
    float dh = size.y * (sy - 1.0f);
    pos.x -= dw * 0.5f;
    pos.y -= dh * 0.5f;
    size.x += dw;
    size.y += dh;
    int id = mGlow.mSourceShape;
    sDrawState* ds = cGraphicsMan::TheGraphicsMan->m_pCurrentDrawState;
    ds->m_textureState.m_texid[0] = id;
    if (size.x > 72.0f) {
        float mid = (mGlow.mLeft + mGlow.mRight) * 0.5f;
        renderGlowStrip(*c, pos, 36.0f, size.y, mGlow.mLeft, mGlow.mTop, mid, mGlow.mBottom);
        pos.x += 36.0f;
        renderGlowStrip(*c, pos, size.x - 72.0f, size.y, mid, mGlow.mTop, mid, mGlow.mBottom);
        pos.x += size.x - 72.0f;
        renderGlowStrip(*c, pos, 36.0f, size.y, mid, mGlow.mTop, mGlow.mRight, mGlow.mBottom);
    } else {
        renderGlowStrip(*c, pos, size.x, size.y, mGlow.mLeft, mGlow.mTop, mGlow.mRight, mGlow.mBottom);
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderGlowStrip__13cOVStateHUD1PRC5tARGBR8t2Vectorffffff);
#ifdef SKIP_ASM
void cOVStateHUD1P::renderGlowStrip(const tARGB& colour, t2Vector& pos, float width, float height, float u0, float v0,
                                  float u1, float v1)
{
    if (height > 72.0f) {
        tUnknownMenuVertex verts[8];
        for (int i = 0; i < 8; i++) {
            verts[i].A = static_cast<int>(colour.A * 128.0f);
            verts[i].R = static_cast<int>(colour.R * 128.0f);
            verts[i].G = static_cast<int>(colour.G * 128.0f);
            verts[i].B = static_cast<int>(colour.B * 128.0f);
            verts[i].Uv.z = 1.0f;
            if (i & 1) {
                verts[i].Uv.x = u1;
            } else {
                verts[i].Uv.x = u0;
            }
        }
        float mid = (v0 + v1) * 0.5f;
        verts[0].Uv.y = v0;
        verts[1].Uv.y = v0;
        verts[2].Uv.y = mid;
        verts[3].Uv.y = mid;
        verts[4].Uv.y = mid;
        verts[5].Uv.y = mid;
        verts[6].Uv.y = v1;
        verts[7].Uv.y = v1;
        verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
        verts[1].Position = t4Vector(pos.x + width, pos.y, 0.0f, 1.0f);
        verts[2].Position = t4Vector(pos.x, pos.y + 36.0f, 0.0f, 1.0f);
        verts[3].Position = t4Vector(pos.x + width, pos.y + 36.0f, 0.0f, 1.0f);
        verts[4].Position = t4Vector(pos.x, pos.y + height - 36.0f, 0.0f, 1.0f);
        verts[5].Position = t4Vector(pos.x + width, pos.y + height - 36.0f, 0.0f, 1.0f);
        verts[6].Position = t4Vector(pos.x, pos.y + height, 0.0f, 1.0f);
        verts[7].Position = t4Vector(pos.x + width, pos.y + height, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(8, verts, 0);
    } else {
        tUnknownMenuVertex verts[4];
        for (int i = 0; i < 4; i++) {
            verts[i].A = static_cast<int>(colour.A * 128.0f);
            verts[i].R = static_cast<int>(colour.R * 128.0f);
            verts[i].G = static_cast<int>(colour.G * 128.0f);
            verts[i].B = static_cast<int>(colour.B * 128.0f);
            verts[i].Uv.z = 1.0f;
            if (i & 1) {
                verts[i].Uv.x = u1;
            } else {
                verts[i].Uv.x = u0;
            }
        }
        verts[0].Uv.y = v0;
        verts[1].Uv.y = v0;
        verts[2].Uv.y = v1;
        verts[3].Uv.y = v1;
        verts[0].Position = t4Vector(pos.x, pos.y, 0.0f, 1.0f);
        verts[1].Position = t4Vector(pos.x + width, pos.y, 0.0f, 1.0f);
        verts[2].Position = t4Vector(pos.x, pos.y + height, 0.0f, 1.0f);
        verts[3].Position = t4Vector(pos.x + width, pos.y + height, 0.0f, 1.0f);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    }
}
#endif

// 93.39%, see docs/problematic_functions.md.
INCLUDE_ASM("fe/ovstatehud", renderUberChar__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoiiR8t2VectorRC8t2Vectorii);
#ifdef SKIP_ASM
// "UBERSUPER" (unnamed .sdata pointer; see docs/unnamed_symbols.md).
extern const char* D_004A21C8;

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
    t2Vector glowPos;
    t2Vector glowSize;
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
    text[0] = D_004A21C8[idx];
    defs[element].getPos(pos);
    defs[element].getSize(size, 0);
    calcElemPos(at, pos, size, scale, defs[element].pivotX, defs[element].pivotY, mode);
    scale.x = scale.x * (1.0f / 18.0f) * size.x;
    scale.y = scale.y * (1.0f / 18.0f) * size.y;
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
            glowPos = at;
            glowSize = size;
            renderGlow(info->uberGlowColour, glowPos, glowSize, info->uberGlowFrame, 3.4f, 3.4f, 0.26035488f,
                          0.49998537f);
        }
    }
}
#endif

// The icon colours by count (1 to 5); runtime-initialised tARGB globals in .bss, not yet named.
extern const tARGB D_004C8568;
extern const tARGB D_004C8588;
extern const tARGB D_004C85A8;
extern const tARGB D_004C85C8;
extern const tARGB D_004C85E8;

INCLUDE_ASM("fe/ovstatehud", func_0021F338__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefiiPC8t2VectorT4f);
#ifdef SKIP_ASM
void cOVStateHUD1P::func_0021F338(const tHUDDef* defs, int count, int flags, const t2Vector* pos,
                                  const t2Vector* scaleMul, float alpha)
{
    if (count > 0) {
        tARGB colours[5] = {D_004C8568, D_004C8588, D_004C85A8, D_004C85C8, D_004C85E8};
        t2Vector hudPos;
        t2Vector at;
        t2Vector texSize;
        t2Vector scale;
        t2Vector size;
        defs[kHUD_TrickLevel].getPos(hudPos);
        defs[kHUD_TrickLevel].getSize(texSize, mpGenTexElem[3]);
        defs[kHUD_TrickLevel].getScale(scale);
        if (scaleMul != 0) {
            scale.x *= scaleMul->x;
            scale.y *= scaleMul->y;
        }
        if (pos == 0) {
            size.x = texSize.x * count + (count - 1) * 2.0f;
            size.y = texSize.y;
            calcElemPos(at, hudPos, size, scale, defs[kHUD_TrickLevel].pivotX, defs[kHUD_TrickLevel].pivotY, flags);
        } else {
            at = *pos;
            at.x -= (texSize.x * count + (count - 1) * 2.0f) * scale.x * 0.5f;
            at.y -= texSize.y * scale.y * 0.5f;
        }
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(defs[kHUD_TrickLevel].layer);
        float step = (texSize.x + 2.0f) * scale.x;
        tARGB colour = colours[count - 1];
        colour.A *= alpha;
        for (int i = 0; i < count; i++) {
            renderBitmap(mpGenTexElem[3], at, texSize, scale, colour);
            at.x += step;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatehud", renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib);
#ifdef SKIP_ASM
// The finish text colour (a runtime-initialised tARGB global in .bss, not yet named).
extern const tARGB D_004C8808;

// The "fini" banner with the rider's final time (hh:mm:ss in the timed modes) or score centred under it, or the
// "timeup" banner alone.
void cOVStateHUD1P::renderFinishMessage(const tHUDDef* defs, tHUDRiderInfo* info, int flags, bool timeUp)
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
    cRider* rider = SSXApp->Game->AI->Riders[info->rider];
    cTextureElement* texture = mpGenTexElem[8];
    if (timeUp) {
        texture = mpGenTexElem[2];
        element = kHUD_TimeExpired;
    }
    const tHUDDef* def = &defs[element];
    scale.x = 1.0f;
    scale.y = 1.0f;
    def->getPos(hudPos);
    def->getSize(size, texture);
    def->getScale(elemScale);
    size.x *= elemScale.x;
    size.y *= elemScale.y;
    calcElemPos(at, hudPos, size, scale, def->pivotX, def->pivotY, flags);
    def->getColour(colour);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(def->layer);
    renderBitmap(texture, at, size, scale, colour);
    if (!timeUp) {
        cBE::getBE()->getInterface(kInt_Newrace);
        int mode = cBENewRaceInterface::newRace.cGameMode;
        int index = rider->getAIIndex();
        int value = cGameModeMan::uiFinalScores[index];
        if (mode == 0 || mode == 5) {
            int seconds = static_cast<int>(value * (1.0f / 60.0f));
            int rest = seconds % 3600;
            sprintf(text, "%02d:%02d:%02d", seconds / 3600, rest / 60, rest % 60);
        } else {
            sprintf(text, "%d", value + info->pointOffset);
        }
        at.x += size.x * 0.5f;
        at.y += size.y;
        elemScale.x *= 1.9075785f;
        elemScale.y *= 1.9075785f;
        mpHUDFont->setScale(elemScale);
        textColour = D_004C8808;
        mpHUDFont->Color = textColour;
        mpHUDFont->centertext(at.x, at.y, text);
        mpHUDFont->setScale(scale);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatehud", D_00477F30);

INCLUDE_RODATA("fe/ovstatehud", D_00478008);

INCLUDE_RODATA("fe/ovstatehud", D_0047802C);

