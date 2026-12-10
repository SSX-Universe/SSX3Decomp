#include "common.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "be/beintbolt.h"
#include "fe/festatecharequip.h"
#include "be/be.h"
#include "be/beintecon.h"
#include "realmem.h"
#include "string.h"

#ifdef SKIP_ASM
// A saved copy of a profile's slots; they start out empty (no source name).
struct tUnknownSlotBackup : public tBEProfileSlot {
    tUnknownSlotBackup()
    {
        Unknown0 = -1;
        Unknown2 = 0;
    }
};
#endif

INCLUDE_ASM("be/beintbolt", getThis__16cBEBoltInterface);
#ifdef SKIP_ASM
cBEBoltInterface* cBEBoltInterface::getThis()
{
    if (D_004A11C8 == 0) {
        D_004A11C8 = new ("BEBoltInt", 0, 0) cBEBoltInterface;
        D_004A11C8->bIsActive = false;
    }
    return static_cast<cBEBoltInterface*>(D_004A11C8);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AC30__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014AC30(int rider)
{
    return cBELibrary::getCharacterID(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AC50__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014AC50(int rider)
{
    return cBELibrary::getProfileIndex(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AC70__16cBEBoltInterfaceiPi);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014AC70(int rider, int* character)
{
    *character = cBELibrary::getCharacterID(rider);
    return cBELibrary::getProfileIndex(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014ACB0__16cBEBoltInterfaceiiPC14tBEProfileSlot);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014ACB0(int profile, int character, const tBEProfileSlot* slots)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    MEM_copy(career.Unknown290, slots, sizeof(career.Unknown290));
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014ACF8__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014ACF8(int profile, int character)
{
    func_0014AD28(profile, character)->func_00151A88(character);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AD28__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
cBEProfileLib* cBEBoltInterface::func_0014AD28(int profile, int character)
{
    return &cBELibrary::getCareer(profile, character);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AD50__16cBEBoltInterfacei);
#ifdef SKIP_ASM
cBEProfileLib* cBEBoltInterface::func_0014AD50(int rider)
{
    return func_0014AD28(func_0014AC50(rider), func_0014AC30(rider));
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014ADA8__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::func_0014ADA8(int profile, int character, int index)
{
    return cBELibrary::profileLib[profile][character].getSlotAt(index);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014ADD8__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::func_0014ADD8(int rider, int index)
{
    int character = 0;
    int profile = func_0014AC70(rider, &character);
    return func_0014ADA8(profile, character, index);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AE28__16cBEBoltInterfaceiiPi);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::func_0014AE28(int profile, int character, int* count)
{
    *count = cBELibrary::profileLib[profile][character].getNumSlots();
    return cBELibrary::profileLib[profile][character].getSlots();
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AE60__16cBEBoltInterfaceiPi);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::func_0014AE60(int rider, int* count)
{
    int character;
    int profile = func_0014AC70(rider, &character);
    return func_0014AE28(profile, character, count);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AEA8__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
// Remembers which slots are equipped (flag 4).
void cBEBoltInterface::func_0014AEA8(int profile, int character)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    tBEProfileSlot* slot = career.Unknown290;
    int num = career.Unknown28C;
    for (int i = 0; i < num; i++, slot++) {
        if (slot->Unknown2 & 0x10) {
            slot->Unknown2 |= 4;
        } else {
            slot->Unknown2 &= ~4;
        }
    }
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AF10__16cBEBoltInterface);
#ifdef SKIP_ASM
// Equips again, in every career, what flag 4 remembers.
void cBEBoltInterface::func_0014AF10()
{
    for (int profile = 0; profile < 3; profile++) {
        for (int character = 0; character < 10; character++) {
            cBEProfileLib& career = cBELibrary::getCareer(profile, character);
            tBEProfileSlot* slot = career.Unknown290;
            int num = career.Unknown28C;
            for (int i = 0; i < num; i++, slot++) {
                if (slot->Unknown2 & 4) {
                    slot->Unknown2 |= 0x10;
                } else {
                    slot->Unknown2 &= ~0x10;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014AFB0__16cBEBoltInterfaceiiib);
#ifdef SKIP_ASM
// Equips or removes a bolt-on; puts the slots back and returns false when the result isn't allowed.
bool cBEBoltInterface::func_0014AFB0(int profile, int character, int boltID, bool equip)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    tUnknownSlotBackup saved[525];
    MEM_copy(saved, career.Unknown290, sizeof(career.Unknown290));
    if (career.func_00151C90(boltID, equip)) {
        tBEProfileSlot* slot = career.findSlot(boltID);
        if (equip) {
            slot->Unknown2 |= 0x10;
        } else {
            slot->Unknown2 &= ~0x10;
        }
        if (career.func_001521F0()) {
            int found = 0;
            if (career.func_001520E8(&found)) {
                if (!found || career.func_001521F0()) {
                    return true;
                }
            }
        }
    }
    MEM_copy(career.Unknown290, saved, sizeof(career.Unknown290));
    return false;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B0F0__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
bool cBEBoltInterface::func_0014B0F0(int profile, int character, int boltID)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    int flags = career.findSlot(boltID)->Unknown2 & 0x10;
    return func_0014AFB0(profile, character, boltID, flags == 0);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B170__16cBEBoltInterfaceiiii);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B170(int profile, int character, int id, int mask)
{
    return cBELibrary::getCareer(profile, character).func_00152368(id, mask);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B1B0__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B1B0(int rider, int id, int mask)
{
    int character = 0;
    int profile = func_0014AC70(rider, &character);
    return cBELibrary::getCareer(profile, character).func_00152368(id, mask);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B218__16cBEBoltInterfaceiiiP14tBEProfileSlot);
#ifdef SKIP_ASM
// Copies the slots with all of mask's flags into list and returns how many.
int cBEBoltInterface::func_0014B218(int profile, int character, int mask, tBEProfileSlot* list)
{
    int num = cBELibrary::profileLib[profile][character].getNumSlots();
    tBEProfileSlot* slot = cBELibrary::profileLib[profile][character].getSlots();
    int count = 0;
    for (int i = 0; i < num; i++, slot++) {
        if ((static_cast<unsigned short>(slot->Unknown2) & mask) == mask) {
            *list++ = *slot;
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B290__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B290(int profile, int character, int mask)
{
    int num = cBELibrary::profileLib[profile][character].getNumSlots();
    tBEProfileSlot* slot = cBELibrary::profileLib[profile][character].getSlots();
    int count = 0;
    for (int i = 0; i < num; i++, slot++) {
        if ((static_cast<unsigned short>(slot->Unknown2) & mask) == mask) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B2F8__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B2F8(int charID)
{
    int num = gBoltDB.func_0014D988(charID);
    tUnknownCharBolt* bolt = gBoltDB.func_0014D998(charID);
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
    int num = gBoltDB.func_0014D988(charID);
    tUnknownCharBolt* bolt = gBoltDB.func_0014D998(charID);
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

INCLUDE_ASM("be/beintbolt", func_0014B478__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
// The sum of Unknown0C over the character's equipped bolt-ons.
int cBEBoltInterface::func_0014B478(int profile, int character)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    int num = gBoltDB.func_0014D988(character);
    int total = 0;
    tUnknownCharBolt* bolt = gBoltDB.func_0014D998(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (career.findSlot(bolt->BoltID)->Unknown2 & 0x10) {
            total += bolt->Unknown0C;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B560__16cBEBoltInterfaceiiii);
#ifdef SKIP_ASM
// 98.8%, see docs/problematic_functions.md.
// Marks a bolt-on (and those it comes with) owned; takes its price when pay is set. Returns the money left.
int cBEBoltInterface::func_0014B560(int profile, int character, int boltID, int pay)
{
    cBEEconInterface* econ =
        static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    career.func_00151C48(boltID, true);
    cUnknownBoltDB* db;
    tUnknownCharBolt* bolt = cBEBoltInterface::func_0014BDB8()->func_0014D998(character);
    int num = cBEBoltInterface::func_0014BDB8()->func_0014D988(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->getUnknown0E() == -boltID) {
            career.func_00151C48(bolt->BoltID, true);
        }
    }
    db = cBEBoltInterface::func_0014BDB8();
    tUnknownCharBolt* paid = db->getBolt(character, boltID);
    if (pay) {
        return econ->reduceMoney(profile, static_cast<eBECharacters>(character), paid->getUnknown0E());
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_RODATA("be/beintbolt", D_0045A418);

INCLUDE_RODATA("be/beintbolt", D_0045A440);

INCLUDE_RODATA("be/beintbolt", D_0045A468);

INCLUDE_RODATA("be/beintbolt", D_0045A498);

INCLUDE_RODATA("be/beintbolt", D_0045A4C0);

INCLUDE_RODATA("be/beintbolt", D_0045A4E8);

INCLUDE_RODATA("be/beintbolt", D_0045A518);

INCLUDE_RODATA("be/beintbolt", D_0045A540);

INCLUDE_RODATA("be/beintbolt", D_0045A568);

INCLUDE_RODATA("be/beintbolt", D_0045A590);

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

INCLUDE_ASM("be/beintbolt", func_0014B7A8__16cBEBoltInterfaceiiPc);
#ifdef SKIP_ASM
// Writes the model file names of the equipped bolt-ons, without repeats.
int cBEBoltInterface::func_0014B7A8(int profile, int character, char* paths)
{
    int count = 0;
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    cBEProfileLib* career = func_0014AD28(profile, character);
    tUnknownCharBolt* bolt = db->func_0014D998(character);
    int num = db->func_0014D988(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->Unknown2C && (career->findSlot(bolt->BoltID)->Unknown2 & 0x10)) {
            char* path = &paths[count * 256];
            if (func_0014B988(profile, character, bolt, path)) {
                int j;
                for (j = count - 1; j >= 0; j--) {
                    if (strcmp(path, &paths[j * 256]) == 0) {
                        count--;
                        break;
                    }
                }
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B920__16cBEBoltInterfaceiPc);
#ifdef SKIP_ASM
int cBEBoltInterface::func_0014B920(int rider, char* paths)
{
    return func_0014B7A8(func_0014AC50(rider), func_0014AC30(rider), paths);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014B988__16cBEBoltInterfaceiiP16tUnknownCharBoltPc);
#ifdef SKIP_ASM
// A '$' in a model file name is a character that another equipped bolt-on of the same type fills in.
bool cBEBoltInterface::func_0014B988(int profile, int character, tUnknownCharBolt* bolt, char* path)
{
    signed char type = bolt->Unknown02[1];
    if (type == -1 || !bolt->Unknown2C) {
        path[0] = 0;
        return false;
    }
    cUnknownBoltDB* db = &gBoltDB;
    cBEProfileLib* career = static_cast<cBEBoltInterface*>(
                                cBE::getBE()->getInterface(static_cast<eBE_Interface>(9)))
                                ->func_0014AD28(profile, character);
    strcpy(path, bolt->Unknown2C);
    char* mark = strchr(path, '$');
    if (mark) {
        int num = db->func_0014D988(character);
        tUnknownCharBolt* other = db->func_0014D998(character);
        for (int i = 0; i < num; i++, other++) {
            if (other->Unknown02[1] != type) {
                continue;
            }
            const char* name = other->Unknown2C;
            if (name && other->BoltID != bolt->BoltID && (career->findSlot(other->BoltID)->Unknown2 & 0x10)) {
                char* c = mark;
                for (int offset = c - path; *c && *c != '.'; offset++, c++) {
                    if (name[offset] != '$' && *c == '$') {
                        *c = name[offset];
                    }
                }
                while (*mark && *mark != '$' && *mark != '.') {
                    mark++;
                }
                if (*mark != '$') {
                    return true;
                }
            }
        }
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BBA0__16cBEBoltInterfaceiP16tUnknownCharBoltPc);
#ifdef SKIP_ASM
bool cBEBoltInterface::func_0014BBA0(int rider, tUnknownCharBolt* bolt, char* path)
{
    return func_0014B988(func_0014AC50(rider), func_0014AC30(rider), bolt, path);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BC18__16cBEBoltInterfaceiiPc);
#ifdef SKIP_ASM
// Writes the Unknown28 file names of the equipped bolt-ons, without repeats.
int cBEBoltInterface::func_0014BC18(int profile, int character, char* paths)
{
    int count = 0;
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    cBEProfileLib* career = func_0014AD28(profile, character);
    int num = db->func_0014D988(character);
    tUnknownCharBolt* bolt = db->func_0014D998(character);
    for (int i = 0; i < num; i++, bolt++) {
        const char* name = bolt->Unknown28;
        if (name && (career->findSlot(bolt->BoltID)->Unknown2 & 0x10)) {
            int j;
            for (j = count - 1; j >= 0; j--) {
                if (strcmp(name, &paths[j * 256]) == 0) {
                    break;
                }
            }
            if (j < 0) {
                strcpy(&paths[count * 256], name);
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BD78__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BD78()
{
    gBoltDB.func_0014C6A0();
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BD98__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BD98()
{
    gBoltDB.func_0014D068();
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BDB8__16cBEBoltInterface);
#ifdef SKIP_ASM
cUnknownBoltDB* cBEBoltInterface::func_0014BDB8()
{
    return &gBoltDB;
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BDC8__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BDC8(int charID, int boltID, int value)
{
    gBoltDB.func_0014C548(charID, boltID, value);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BE00__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BE00(int charID, int boltID, int value)
{
    gBoltDB.func_0014C590(charID, boltID, value);
}
#endif

INCLUDE_ASM("be/beintbolt", func_0014BE38__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
void cBEBoltInterface::func_0014BE38(int charID, int boltID, int value)
{
    gBoltDB.func_0014C5D8(charID, boltID, value);
}
#endif
