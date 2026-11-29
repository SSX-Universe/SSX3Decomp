#include "common.h"
#include "ui/uithing.h"
#include "fe/ovstatepause.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/DisableTextWidget", DisableTextWidget__FP8cUIThing);
#ifdef SKIP_ASM
// Greys out a widget: it stops taking focus and is drawn at no more than half alpha.
void DisableTextWidget(cUIThing* widget)
{
    widget->setStatic(true);

    tARGB colour = widget->mColour; // the PSP calls cUIThing::getColour
    if (colour.A > 0.5f) {
        colour.A = 0.5f;
        widget->setColour(colour);
    }
}
#endif
