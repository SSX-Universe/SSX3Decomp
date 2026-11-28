#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_onInput", onInput__8cUIThingPC8cUIInput);
#ifdef SKIP_ASM
bool cUIThing::onInput(const cUIInput* input)
{
    return false;
}
#endif
