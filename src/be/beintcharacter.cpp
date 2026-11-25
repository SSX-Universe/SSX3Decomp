#include "common.h"
#include "be/belibrary.h"
#include "be/beintcharacter.h"

INCLUDE_ASM("be/beintcharacter", getThis__21cBECharacterInterface);

INCLUDE_ASM("be/beintcharacter", func_0014EE28);

INCLUDE_ASM("be/beintcharacter", getShortName__21cBECharacterInterfacei);

INCLUDE_ASM("be/beintcharacter", func_0014EEC8);

INCLUDE_ASM("be/beintcharacter", func_0014EF00);

INCLUDE_ASM("be/beintcharacter", getWeight__21cBECharacterInterfacei);
#ifdef SKIP_ASM
int cBECharacterInterface::getWeight(int rider)
{
    return cBELibrary::characterDB[cBELibrary::getCharacterID(rider)].iWeight;
}
#endif

INCLUDE_ASM("be/beintcharacter", func_0014EF70);

INCLUDE_ASM("be/beintcharacter", getScale__C21cBECharacterInterfacei);

