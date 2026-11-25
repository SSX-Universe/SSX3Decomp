#include "common.h"
#include "be/beintstat.h"
#include "bx/memman.h"

INCLUDE_ASM("be/beintstat", getThis__16cBEStatInterface);
#ifdef SKIP_ASM
// The statistics interface singleton, created on first use.
cBEStatInterface* cBEStatInterface::getThis()
{
    if (instance == 0) {
        // The tag is shared with cBECharacterInterface in the retail game.
        cBEStatInterface* stats = new ("BECharInt", 0, 0) cBEStatInterface;
        instance = stats;
        stats->bIsActive = false;
        stats->discard();
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintstat", func_00147FD8);

INCLUDE_ASM("be/beintstat", func_00148098);

INCLUDE_ASM("be/beintstat", func_00148158);

INCLUDE_ASM("be/beintstat", func_001482D0);

INCLUDE_ASM("be/beintstat", func_00148328);

INCLUDE_ASM("be/beintstat", func_001483A0);

INCLUDE_ASM("be/beintstat", func_00148410);

INCLUDE_ASM("be/beintstat", func_00148470);

INCLUDE_ASM("be/beintstat", func_001484E0);

INCLUDE_ASM("be/beintstat", func_00148540);

INCLUDE_ASM("be/beintstat", func_001485B0);

INCLUDE_ASM("be/beintstat", func_00148610);

INCLUDE_ASM("be/beintstat", func_00148680);

INCLUDE_ASM("be/beintstat", func_001486E0);

INCLUDE_ASM("be/beintstat", func_00148750);

INCLUDE_ASM("be/beintstat", func_001487B0);

INCLUDE_ASM("be/beintstat", func_00148820);

INCLUDE_ASM("be/beintstat", func_00148880);

INCLUDE_ASM("be/beintstat", func_001488F0);

INCLUDE_ASM("be/beintstat", func_00148950);

INCLUDE_ASM("be/beintstat", setStatLevel__16cBEStatInterfaceii);

INCLUDE_ASM("be/beintstat", func_00148B50);

INCLUDE_ASM("be/beintstat", func_00148B78);

INCLUDE_ASM("be/beintstat", func_00148BA0);

INCLUDE_ASM("be/beintstat", func_00148BC8);

INCLUDE_ASM("be/beintstat", func_00148BF0);

INCLUDE_ASM("be/beintstat", func_00148C18);

INCLUDE_ASM("be/beintstat", func_00148C40);

INCLUDE_ASM("be/beintstat", func_00148C68);

INCLUDE_ASM("be/beintstat", func_00148C90);

INCLUDE_ASM("be/beintstat", func_00148CB8);

INCLUDE_ASM("be/beintstat", func_00148CE0);

INCLUDE_ASM("be/beintstat", func_00148D08);

INCLUDE_ASM("be/beintstat", func_00148D30);

INCLUDE_ASM("be/beintstat", func_00148D58);

INCLUDE_ASM("be/beintstat", func_00148D80);

INCLUDE_ASM("be/beintstat", func_00148E68);

INCLUDE_ASM("be/beintstat", cBEStatInterface_getCollisionAttrib);

