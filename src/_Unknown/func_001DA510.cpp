#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/func_001DA510", func_001DA510__20cFEStateNetHelpPopupiUii);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::func_001DA510(int index, unsigned int stringID, int object)
{
    muiOptions[index] = stringID;
    meObject[index] = object;
}
#endif
