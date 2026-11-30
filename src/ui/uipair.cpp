#include "common.h"
#include "ui/uipair.h"

INCLUDE_ASM("ui/uipair", func_0039BAB0);

INCLUDE_ASM("ui/uipair", func_0039BAD0);

INCLUDE_ASM("ui/uipair", func_0039BB50);

INCLUDE_ASM("ui/uipair", setFocus__7cUIPairb);

INCLUDE_ASM("ui/uipair", func_0039BD38);

INCLUDE_ASM("ui/uipair", func_0039BD68);

INCLUDE_ASM("ui/uipair", func_0039BE10);

INCLUDE_ASM("ui/uipair", func_0039BE70);

INCLUDE_ASM("ui/uipair", onInput__7cUIPairPC8cUIInput);

INCLUDE_ASM("ui/uipair", func_0039C130);

INCLUDE_ASM("ui/uipair", update__7cUIPairUs);
#ifdef SKIP_ASM
void cUIPair::update(unsigned short FrameNum)
{
    cUIThing::update(FrameNum);
    if (mpEntry)
        mpEntry->update(FrameNum);
    if (mpWidget)
        mpWidget->update(FrameNum);
}
#endif
