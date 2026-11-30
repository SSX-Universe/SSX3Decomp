#include "common.h"
#include "be/belibrary.h"
#include "be/beintbolt.h"
#include "fe/festatecharequip.h"

INCLUDE_ASM("be/beintbolt", func_0014AC30__20tUnknownBEInterface9i);
#ifdef SKIP_ASM
int tUnknownBEInterface9::func_0014AC30(int rider)
{
    return cBELibrary::getCharacterID(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AC50__20tUnknownBEInterface9i);
#ifdef SKIP_ASM
int tUnknownBEInterface9::func_0014AC50(int rider)
{
    return cBELibrary::getProfileIndex(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AC70);

INCLUDE_ASM("be/beintbolt", func_0014ACB0);

INCLUDE_ASM("be/beintbolt", func_0014ACF8);

INCLUDE_ASM("be/beintbolt", func_0014AD28__20tUnknownBEInterface9ii);

INCLUDE_ASM("be/beintbolt", func_0014AD50);

INCLUDE_ASM("be/beintbolt", func_0014ADA8);

INCLUDE_ASM("be/beintbolt", func_0014ADD8);

INCLUDE_ASM("be/beintbolt", func_0014AE28);

INCLUDE_ASM("be/beintbolt", func_0014AE60);

INCLUDE_ASM("be/beintbolt", func_0014AEA8__20tUnknownBEInterface9ii);

INCLUDE_ASM("be/beintbolt", func_0014AF10);

INCLUDE_ASM("be/beintbolt", func_0014AFB0__20tUnknownBEInterface9iiii);

INCLUDE_ASM("be/beintbolt", func_0014B0F0);

INCLUDE_ASM("be/beintbolt", func_0014B170);

INCLUDE_ASM("be/beintbolt", func_0014B1B0);

INCLUDE_ASM("be/beintbolt", func_0014B218);

INCLUDE_ASM("be/beintbolt", func_0014B290);

INCLUDE_ASM("be/beintbolt", func_0014B2F8__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B2F8(int charID)
{
    int num = D_004A6750.func_0014D988(charID);
    tUnknownCharBolt* bolt = D_004A6750.func_0014D998(charID);
    int count = 0;
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->Unknown01 == 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B378__16cBEBoltInterfaceiP16tUnknownCharBolt);
#ifdef SKIP_ASM
// Copies the character's bolts with Unknown01 clear into list and returns how many.
int cBEBoltInterface::func_0014B378(int charID, tUnknownCharBolt* list)
{
    int num = D_004A6750.func_0014D988(charID);
    tUnknownCharBolt* bolt = D_004A6750.func_0014D998(charID);
    int count = 0;
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->Unknown01 == 0) {
            *list++ = *bolt;
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B478__20tUnknownBEInterface9ii);

INCLUDE_ASM("be/beintbolt", func_0014B560__20tUnknownBEInterface9iiii);

INCLUDE_ASM("be/beintbolt", func_0014B700__16cBEBoltInterfacei);
#ifdef SKIP_ASM
const char* cBEBoltInterface::func_0014B700(int charID)
{
    switch (charID) {
    case 0:
        return "data/char/mobytxp.big|moby_icons.ssh";
    case 1:
        return "data/char/kaoritxp.big|kaori_icons.ssh";
    case 2:
        return "data/char/allegtxp.big|arielle_icons.ssh";
    case 3:
        return "data/char/mactxp.big|mac_icons.ssh";
    case 4:
        return "data/char/zoetxp.big|zoe_icons.ssh";
    case 5:
        return "data/char/grifftxp.big|grommet_icons.ssh";
    case 6:
        return "data/char/elisetxp.big|elise_icons.ssh";
    case 7:
        return "data/char/natetxp.big|rocco_icons.ssh";
    case 8:
        return "data/char/psymotxp.big|psymon_icons.ssh";
    case 9:
        return "data/char/viggotxp.big|deiter_icons.ssh";
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B7A8__20tUnknownBEInterface9iiPc);

INCLUDE_ASM("be/beintbolt", func_0014B920__20tUnknownBEInterface9iPc);
#ifdef SKIP_ASM
int tUnknownBEInterface9::func_0014B920(int rider, char* paths)
{
    return func_0014B7A8(func_0014AC50(rider), func_0014AC30(rider), paths);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B988__20tUnknownBEInterface9iiP16tUnknownCharBoltPc);

INCLUDE_ASM("be/beintbolt", func_0014BBA0__20tUnknownBEInterface9iP16tUnknownCharBoltPc);
#ifdef SKIP_ASM
bool tUnknownBEInterface9::func_0014BBA0(int rider, tUnknownCharBolt* bolt, char* path)
{
    return func_0014B988(func_0014AC50(rider), func_0014AC30(rider), bolt, path);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BC18);

INCLUDE_ASM("be/beintbolt", func_0014BD78__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BD78()
{
    D_004A6750.func_0014C6A0();
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BD98__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BD98()
{
    D_004A6750.func_0014D068();
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BDB8__16cBEBoltInterface);
#ifdef SKIP_ASM
cUnknownBoltDB* cBEBoltInterface::func_0014BDB8()
{
    return &D_004A6750;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BDC8__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BDC8(int charID, int boltID, int value)
{
    D_004A6750.func_0014C548(charID, boltID, value);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BE00__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BE00(int charID, int boltID, int value)
{
    D_004A6750.func_0014C590(charID, boltID, value);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BE38__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BE38(int charID, int boltID, int value)
{
    D_004A6750.func_0014C5D8(charID, boltID, value);
}
#endif
