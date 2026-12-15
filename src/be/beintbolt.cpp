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
struct tBEProfileSlotBackup : public tBEProfileSlot {
    tBEProfileSlotBackup()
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
    if (cBEBoltInterface::instance == 0) {
        cBEBoltInterface::instance = new ("BEBoltInt", 0, 0) cBEBoltInterface;
        cBEBoltInterface::instance->bIsActive = false;
    }
    return static_cast<cBEBoltInterface*>(cBEBoltInterface::instance);
}
#endif

INCLUDE_ASM("be/beintbolt", getCharacterID__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::getCharacterID(int rider)
{
    return cBELibrary::getCharacterID(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", getProfileIndex__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::getProfileIndex(int rider)
{
    return cBELibrary::getProfileIndex(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", getProfileIndex__16cBEBoltInterfaceiPi);
#ifdef SKIP_ASM
int cBEBoltInterface::getProfileIndex(int rider, int* character)
{
    *character = cBELibrary::getCharacterID(rider);
    return cBELibrary::getProfileIndex(rider);
}
#endif

INCLUDE_ASM("be/beintbolt", setSlots__16cBEBoltInterfaceiiPC14tBEProfileSlot);
#ifdef SKIP_ASM
void cBEBoltInterface::setSlots(int profile, int character, const tBEProfileSlot* slots)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    MEM_copy(career.Unknown290, slots, sizeof(career.Unknown290));
}
#endif

INCLUDE_ASM("be/beintbolt", initSlots__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
void cBEBoltInterface::initSlots(int profile, int character)
{
    getCareer(profile, character)->initSlots(character);
}
#endif

INCLUDE_ASM("be/beintbolt", getCareer__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
cBEProfileLib* cBEBoltInterface::getCareer(int profile, int character)
{
    return &cBELibrary::getCareer(profile, character);
}
#endif

INCLUDE_ASM("be/beintbolt", getCareer__16cBEBoltInterfacei);
#ifdef SKIP_ASM
cBEProfileLib* cBEBoltInterface::getCareer(int rider)
{
    return getCareer(getProfileIndex(rider), getCharacterID(rider));
}
#endif

INCLUDE_ASM("be/beintbolt", getSlotAt__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::getSlotAt(int profile, int character, int index)
{
    return cBELibrary::profileLib[profile].charProfile[character].getSlotAt(index);
}
#endif

INCLUDE_ASM("be/beintbolt", getSlotAt__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::getSlotAt(int rider, int index)
{
    int character = 0;
    int profile = getProfileIndex(rider, &character);
    return getSlotAt(profile, character, index);
}
#endif

INCLUDE_ASM("be/beintbolt", getSlots__16cBEBoltInterfaceiiPi);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::getSlots(int profile, int character, int* count)
{
    *count = cBELibrary::profileLib[profile].charProfile[character].getNumSlots();
    return cBELibrary::profileLib[profile].charProfile[character].getSlots();
}
#endif

INCLUDE_ASM("be/beintbolt", getSlots__16cBEBoltInterfaceiPi);
#ifdef SKIP_ASM
tBEProfileSlot* cBEBoltInterface::getSlots(int rider, int* count)
{
    int character;
    int profile = getProfileIndex(rider, &character);
    return getSlots(profile, character, count);
}
#endif

INCLUDE_ASM("be/beintbolt", markEquippedSlots__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
// Remembers which slots are equipped (flag 4).
void cBEBoltInterface::markEquippedSlots(int profile, int character)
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

INCLUDE_ASM("be/beintbolt", restoreEquippedSlots__16cBEBoltInterface);
#ifdef SKIP_ASM
// Equips again, in every career, what flag 4 remembers.
void cBEBoltInterface::restoreEquippedSlots()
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

INCLUDE_ASM("be/beintbolt", setEquipped__16cBEBoltInterfaceiiib);
#ifdef SKIP_ASM
// Equips or removes a bolt-on; puts the slots back and returns false when the result isn't allowed.
bool cBEBoltInterface::setEquipped(int profile, int character, int boltID, bool equip)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    tBEProfileSlotBackup saved[525];
    MEM_copy(saved, career.Unknown290, sizeof(career.Unknown290));
    if (career.setBoltEquipped(boltID, equip)) {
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

INCLUDE_ASM("be/beintbolt", toggleEquipped__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
bool cBEBoltInterface::toggleEquipped(int profile, int character, int boltID)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    int flags = career.findSlot(boltID)->Unknown2 & 0x10;
    return setEquipped(profile, character, boltID, flags == 0);
}
#endif

INCLUDE_ASM("be/beintbolt", hasSlotFlags__16cBEBoltInterfaceiiii);
#ifdef SKIP_ASM
int cBEBoltInterface::hasSlotFlags(int profile, int character, int id, int mask)
{
    return cBELibrary::getCareer(profile, character).hasSlotFlags(id, mask);
}
#endif

INCLUDE_ASM("be/beintbolt", hasSlotFlags__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
int cBEBoltInterface::hasSlotFlags(int rider, int id, int mask)
{
    int character = 0;
    int profile = getProfileIndex(rider, &character);
    return cBELibrary::getCareer(profile, character).hasSlotFlags(id, mask);
}
#endif

INCLUDE_ASM("be/beintbolt", getSlotsWithFlags__16cBEBoltInterfaceiiiP14tBEProfileSlot);
#ifdef SKIP_ASM
// Copies the slots with all of mask's flags into list and returns how many.
int cBEBoltInterface::getSlotsWithFlags(int profile, int character, int mask, tBEProfileSlot* list)
{
    int num = cBELibrary::profileLib[profile].charProfile[character].getNumSlots();
    tBEProfileSlot* slot = cBELibrary::profileLib[profile].charProfile[character].getSlots();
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

INCLUDE_ASM("be/beintbolt", getNumSlotsWithFlags__16cBEBoltInterfaceiii);
#ifdef SKIP_ASM
int cBEBoltInterface::getNumSlotsWithFlags(int profile, int character, int mask)
{
    int num = cBELibrary::profileLib[profile].charProfile[character].getNumSlots();
    tBEProfileSlot* slot = cBELibrary::profileLib[profile].charProfile[character].getSlots();
    int count = 0;
    for (int i = 0; i < num; i++, slot++) {
        if ((static_cast<unsigned short>(slot->Unknown2) & mask) == mask) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", getNumSelectableBolts__16cBEBoltInterfacei);
#ifdef SKIP_ASM
int cBEBoltInterface::getNumSelectableBolts(int charID)
{
    int num = gBoltDB.getNumCharBolts(charID);
    tCharBolt* bolt = gBoltDB.getCharBolts(charID);
    int count = 0;
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->Unknown01 == 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintbolt", getSelectableBolts__16cBEBoltInterfaceiP9tCharBolt);
#ifdef SKIP_ASM
// Copies the character's bolts with Unknown01 clear into list and returns how many.
int cBEBoltInterface::getSelectableBolts(int charID, tCharBolt* list)
{
    int num = gBoltDB.getNumCharBolts(charID);
    tCharBolt* bolt = gBoltDB.getCharBolts(charID);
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

INCLUDE_ASM("be/beintbolt", getEquippedBoltTotal__16cBEBoltInterfaceii);
#ifdef SKIP_ASM
// The sum of Unknown0C over the character's equipped bolt-ons.
int cBEBoltInterface::getEquippedBoltTotal(int profile, int character)
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    int num = gBoltDB.getNumCharBolts(character);
    int total = 0;
    tCharBolt* bolt = gBoltDB.getCharBolts(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (career.findSlot(bolt->BoltID)->Unknown2 & 0x10) {
            total += bolt->Unknown0C;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintbolt", buyBolt__16cBEBoltInterfaceiiii);
#ifdef SKIP_ASM
// Marks a bolt-on (and those it comes with) owned; takes its price when pay is set. Returns the money left.
int cBEBoltInterface::buyBolt(int profile, int character, int boltID, int pay)
{
    cBEEconInterface* econ =
        static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    career.setBoltOwned(boltID, true);
    cBEBoltDB* db;
    tCharBolt* bolt = cBEBoltInterface::getBoltDB()->getCharBolts(character);
    int num = cBEBoltInterface::getBoltDB()->getNumCharBolts(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->getUnknown0E() == -boltID) {
            career.setBoltOwned(bolt->BoltID, true);
        }
    }
    db = cBEBoltInterface::getBoltDB();
    bolt = db->getBoltAt(db->getBoltIndex(character, boltID));
    if (pay) {
        return econ->reduceMoney(profile, static_cast<eBECharacters>(character), bolt->getUnknown0E());
    } else {
        return econ->getMoney(profile, static_cast<eBECharacters>(character));
    }
}
#endif

INCLUDE_RODATA("be/beintbolt", D_0045A408);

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

INCLUDE_ASM("be/beintbolt", getIconFile__16cBEBoltInterfacei);
#ifdef SKIP_ASM
const char* cBEBoltInterface::getIconFile(int charID)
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

INCLUDE_ASM("be/beintbolt", getEquippedModelNames__16cBEBoltInterfaceiiPc);
#ifdef SKIP_ASM
// Writes the model file names of the equipped bolt-ons, without repeats.
int cBEBoltInterface::getEquippedModelNames(int profile, int character, char* paths)
{
    int count = 0;
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    cBEProfileLib* career = getCareer(profile, character);
    tCharBolt* bolt = db->getCharBolts(character);
    int num = db->getNumCharBolts(character);
    for (int i = 0; i < num; i++, bolt++) {
        if (bolt->Unknown2C && (career->findSlot(bolt->BoltID)->Unknown2 & 0x10)) {
            char* path = &paths[count * 256];
            if (getBoltModelName(profile, character, bolt, path)) {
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

INCLUDE_ASM("be/beintbolt", getEquippedModelNames__16cBEBoltInterfaceiPc);
#ifdef SKIP_ASM
int cBEBoltInterface::getEquippedModelNames(int rider, char* paths)
{
    return getEquippedModelNames(getProfileIndex(rider), getCharacterID(rider), paths);
}
#endif

INCLUDE_ASM("be/beintbolt", getBoltModelName__16cBEBoltInterfaceiiP9tCharBoltPc);
#ifdef SKIP_ASM
// A '$' in a model file name is a character that another equipped bolt-on of the same type fills in.
bool cBEBoltInterface::getBoltModelName(int profile, int character, tCharBolt* bolt, char* path)
{
    signed char type = bolt->Unknown02[1];
    if (type == -1 || !bolt->Unknown2C) {
        path[0] = 0;
        return false;
    }
    cBEBoltDB* db = &gBoltDB;
    cBEProfileLib* career = static_cast<cBEBoltInterface*>(
                                cBE::getBE()->getInterface(kInt_Unknown9))
                                ->getCareer(profile, character);
    strcpy(path, bolt->Unknown2C);
    char* mark = strchr(path, '$');
    if (mark) {
        int num = db->getNumCharBolts(character);
        tCharBolt* other = db->getCharBolts(character);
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

INCLUDE_ASM("be/beintbolt", getBoltModelName__16cBEBoltInterfaceiP9tCharBoltPc);
#ifdef SKIP_ASM
bool cBEBoltInterface::getBoltModelName(int rider, tCharBolt* bolt, char* path)
{
    return getBoltModelName(getProfileIndex(rider), getCharacterID(rider), bolt, path);
}
#endif

INCLUDE_ASM("be/beintbolt", getEquippedTextureNames__16cBEBoltInterfaceiiPc);
#ifdef SKIP_ASM
// Writes the Unknown28 file names of the equipped bolt-ons, without repeats.
int cBEBoltInterface::getEquippedTextureNames(int profile, int character, char* paths)
{
    int count = 0;
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    cBEProfileLib* career = getCareer(profile, character);
    int num = db->getNumCharBolts(character);
    tCharBolt* bolt = db->getCharBolts(character);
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

INCLUDE_ASM("be/beintbolt", loadBoltDB__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::loadBoltDB()
{
    gBoltDB.load();
}
#endif

INCLUDE_ASM("be/beintbolt", equipFlaggedBolts__16cBEBoltInterface);
#ifdef SKIP_ASM
void cBEBoltInterface::equipFlaggedBolts()
{
    gBoltDB.equipFlaggedBolts();
}
#endif

INCLUDE_ASM("be/beintbolt", getBoltDB__16cBEBoltInterface);
#ifdef SKIP_ASM
cBEBoltDB* cBEBoltInterface::getBoltDB()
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

INCLUDE_RODATA("be/beintbolt", D_0045A5E8);

