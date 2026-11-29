#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/func_001DA530", func_001DA530__20cFEStateNetHelpPopupiUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::func_001DA530(int index, unsigned int stringID)
{
    muiDescription[index] = stringID;
}
#endif
