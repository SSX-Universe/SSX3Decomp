#include "common.h"
#include "fe/festateprofile.h"

INCLUDE_ASM("fe/festateprofile", __19cFEStateProfileLoadP9cUIEngineiUc);

INCLUDE_ASM("fe/festateprofile", cFEStateProfileLoad_onCreateScreen);

INCLUDE_ASM("fe/festateprofile", func_0018EE98);

INCLUDE_ASM("fe/festateprofile", func_0018EEB8);

INCLUDE_ASM("fe/festateprofile", func_0018EF70);

INCLUDE_ASM("fe/festateprofile", func_0018F0B8);

INCLUDE_ASM("fe/festateprofile", func_0018F168);

INCLUDE_ASM("fe/festateprofile", displayStatus__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::displayStatus()
{
    if (mScreenStatus == 3) {
        displayOn();
    } else {
        displayOff();
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", displayOn__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", displayOff__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", func_0018FAF0);

INCLUDE_ASM("fe/festateprofile", func_0018FC70);

INCLUDE_ASM("fe/festateprofile", func_0018FC98);

INCLUDE_ASM("fe/festateprofile", func_0018FD90);

INCLUDE_ASM("fe/festateprofile", initGeneral__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", cFEStateProfileLoad_initCreateScreen);

INCLUDE_ASM("fe/festateprofile", initLoadScreen__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", initSaveScreen__19cFEStateProfileLoad);

