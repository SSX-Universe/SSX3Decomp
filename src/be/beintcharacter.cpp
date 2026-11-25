#include "common.h"
#include "bx/memman.h"
#include "be/belibrary.h"
#include "be/beintcharacter.h"

INCLUDE_ASM("be/beintcharacter", getThis__21cBECharacterInterface);
#ifdef SKIP_ASM
// Same behaviour, 92-93%: retail stores the inlined constructor's fields before `instance`, this build
// stores `instance` first (see docs/problematic_functions.md, the getThis singletons).
cBECharacterInterface* cBECharacterInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BECharInt", 0, 0) cBECharacterInterface;
    }
    return instance;
}
#endif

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

