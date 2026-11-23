#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("ui/uithing", __8cUIThingP9cUIScreenP8cUIThing);

INCLUDE_ASM("ui/uithing", _$_8cUIThing);

INCLUDE_ASM("ui/uithing", playAnimation__8cUIThingP12cUIAnimationUcUsb);

INCLUDE_ASM("ui/uithing", deleteAnimation__8cUIThing);

INCLUDE_ASM("ui/uithing", func_0039FD80);

INCLUDE_ASM("ui/uithing", func_0039FDD8);

INCLUDE_ASM("ui/uithing", setUIData__8cUIThingP13tUIBaseObject);

INCLUDE_ASM("ui/uithing", applyPivot__8cUIThingP8t3VectorRC8t3Vector);

INCLUDE_ASM("ui/uithing", func_0039FF50);

INCLUDE_ASM("ui/uithing", getObjectByHashName__8cUIThingUi);
#ifdef SKIP_ASM
cUIThing* cUIThing::getObjectByHashName(unsigned int hashName)
{
    if (mHashName == hashName)
    {
        return this;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uithing", cUIThing_getKeyframerEvent);

INCLUDE_ASM("ui/uithing", func_0039FFA0);

INCLUDE_ASM("ui/uithing", update__8cUIThingUs);

INCLUDE_ASM("ui/uithing", setChannelData__8cUIThingUsf);

INCLUDE_ASM("ui/uithing", setChannelDataKCP__8cUIThingUiPs);

INCLUDE_ASM("ui/uithing", func_003A0290);

