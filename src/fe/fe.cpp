#include "common.h"
#include "fe/fe.h"
#include "eamath.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "visualfx/fxloader.h"
#include "render/graphicsman.h"

INCLUDE_ASM("fe/fe", __3cFE);
#ifdef SKIP_ASM
cFE::cFE()
{
    mpUIEngine = new ("UIEngine", 0, 0) cUIEngine;
    mCamera.init(EA::Math::kPi / 4.0f, 5.0f, 5000.0f, 0);
    mFXLoader = new ("FXLoader FE", 0, 0) cFXLoader(true);
}
#endif

INCLUDE_ASM("fe/fe", _$_3cFE);
#ifdef SKIP_ASM
cFE::~cFE()
{
    delete mpUIEngine;
    cGraphicsMan::TheGraphicsMan->PurgeTextures();
    delete mFXLoader;
}
#endif

INCLUDE_RODATA("fe/fe", D_004601F0);

INCLUDE_RODATA("fe/fe", D_00460200);

INCLUDE_RODATA("fe/fe", D_00460210);

INCLUDE_RODATA("fe/fe", D_00460228);

INCLUDE_RODATA("fe/fe", D_00460240);

INCLUDE_RODATA("fe/fe", D_00460258);

INCLUDE_RODATA("fe/fe", D_00460270);

INCLUDE_RODATA("fe/fe", D_00460288);

INCLUDE_RODATA("fe/fe", D_004602A0);

INCLUDE_RODATA("fe/fe", D_004602B8);

INCLUDE_RODATA("fe/fe", D_004602D0);

INCLUDE_RODATA("fe/fe", D_004602E8);

INCLUDE_RODATA("fe/fe", D_00460300);

INCLUDE_RODATA("fe/fe", D_00460318);

INCLUDE_RODATA("fe/fe", D_00460330);

INCLUDE_RODATA("fe/fe", D_00460348);

INCLUDE_RODATA("fe/fe", D_00460360);

INCLUDE_RODATA("fe/fe", D_00460378);

INCLUDE_RODATA("fe/fe", D_00460390);

INCLUDE_RODATA("fe/fe", D_004603A8);

INCLUDE_RODATA("fe/fe", D_004603C0);

INCLUDE_RODATA("fe/fe", D_004603D8);

