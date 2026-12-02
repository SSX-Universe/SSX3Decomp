#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstateeventresults.h"
#endif
#include "ui/uiicon.h"
#include <stdarg.h>
#include "bx/hashname.h"
#include "fe/ovstatehud.h"
#include "fe/ovstatehiscorelist.h"
#include "render/font.h"

INCLUDE_ASM("fe/ovstatehud", __13cOVStateHUD1P);
#ifdef SKIP_ASM
cOVStateHUD1P::cOVStateHUD1P() : cUIState(0)
{
    Unknown478 = 1.0f;
    Unknown47C = 1.0f;
    Unknown480 = 0.0f;
    Unknown484 = 0.0f;
    Unknown488 = 1.0f;
    Unknown48C = 1.0f;
    mRenderFlags = -1;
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

INCLUDE_ASM("fe/ovstatehud", func_0021D1A0);

INCLUDE_ASM("fe/ovstatehud", renderWipeoutMeter__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPCQ213cOVStateHUD1P10tBarConfigfibR8t2Vectorf);

INCLUDE_ASM("fe/ovstatehud", func_0021E1B0);

INCLUDE_ASM("fe/ovstatehud", calcElemPosX__13cOVStateHUD1Pfffiib);
#ifdef SKIP_ASM
float cOVStateHUD1P::calcElemPosX(float x, float width, float scale, int align, int flags, bool unused)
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

INCLUDE_ASM("fe/ovstatehud", func_0021E7E0);

INCLUDE_ASM("fe/ovstatehud", func_0021EA00);

INCLUDE_ASM("fe/ovstatehud", func_0021ED48);

INCLUDE_ASM("fe/ovstatehud", func_0021F338);

INCLUDE_ASM("fe/ovstatehud", renderFinishMessage__13cOVStateHUD1PPCQ213cOVStateHUD1P7tHUDDefPQ213cOVStateHUD1P13tHUDRiderInfoib);

