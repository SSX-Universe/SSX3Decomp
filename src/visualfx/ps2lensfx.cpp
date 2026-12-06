#include "common.h"
#include "visualfx/lensfx.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/ps2lensfx", construct__10cLensFxMan);
#ifdef SKIP_ASM
cLensFxMan* cLensFxMan::construct()
{
    return new ("LensFX", 0, 0) cPS2LensFxMan;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", __13cPS2LensFxMan);
#ifdef SKIP_ASM
cPS2LensFxMan::cPS2LensFxMan()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", _$_13cPS2LensFxMan);
#ifdef SKIP_ASM
cPS2LensFxMan::~cPS2LensFxMan()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", sampleZBuffer__13cPS2LensFxManR10cLightHaloRf);
