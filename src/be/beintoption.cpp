#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("be/beintoption", cBEOptionInterface_getThis);

INCLUDE_ASM("be/beintoption", func_0014F2A8);

INCLUDE_ASM("be/beintoption", func_0014F360);

INCLUDE_ASM("be/beintoption", revert__18cBEOptionInterface);
#ifdef SKIP_ASM
// Puts every option back to its default.
void cBEOptionInterface::revert()
{
    defaultCtrl();
    defaultHUD();
    defaultGame();
    defaultSound();
}
#endif

INCLUDE_ASM("be/beintoption", defaultSound__18cBEOptionInterface);

INCLUDE_ASM("be/beintoption", defaultGame__18cBEOptionInterface);

INCLUDE_ASM("be/beintoption", defaultHUD__18cBEOptionInterface);

INCLUDE_ASM("be/beintoption", defaultCtrl__18cBEOptionInterface);

INCLUDE_ASM("be/beintoption", cBEOptionInterface_getDefaultQuickKeyMessageHashValue);

INCLUDE_ASM("be/beintoption", func_0014F6A8);

INCLUDE_ASM("be/beintoption", func_0014F6E8);

INCLUDE_ASM("be/beintoption", func_0014F758);

INCLUDE_ASM("be/beintoption", func_0014F7A8);

INCLUDE_ASM("be/beintoption", func_0014F7E8);

INCLUDE_ASM("be/beintoption", func_0014F810);

INCLUDE_ASM("be/beintoption", func_0014F870);

INCLUDE_RODATA("be/beintoption", D_0045A6B0);

INCLUDE_RODATA("be/beintoption", D_0045A6C0);

