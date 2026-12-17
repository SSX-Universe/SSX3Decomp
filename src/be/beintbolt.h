#ifndef BE_BEINTBOLT_H
#define BE_BEINTBOLT_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbbolt.h"

// Back-end interface to the bolt-ons. The class name comes from the July 17 prototype's "BEBoltInt"
// allocation tag and source/be/beintbolt.cpp assert strings. Only what decompiled code uses is declared.
class cBEBoltInterface : public cBEInterface {
public:
    cBEBoltInterface() : cBEInterface(kNoInit) {}
    // Creates the interface on first use (tag "BEBoltInt"); the instance is cBEBoltInterface::instance.
    static cBEBoltInterface* getThis();
    static cBEInterface* instance;
    int getNumSelectableBolts(int charID); // how many of the character's bolts have Unknown01 clear
    int getSelectableBolts(int charID, tCharBolt* list);
    const char* getIconFile(int charID); // the character's icon file
    void loadBoltDB(); // descriptive name
    void equipFlaggedBolts(); // cGame::load calls it on the interface
    static cBEBoltDB* getBoltDB(); // descriptive name
    static void setPartSlot(int charID, int boltID, int value); // descriptive name
    static void setVariant(int charID, int boltID, int value); // descriptive name
    static void setItemLimitWeight(int charID, int boltID, int value); // descriptive name
    // Members that work on a career's bolt-on slots (first declared on a placeholder class, tBEInterface9).
    cBEProfileLib* getCareer(int profile, int character); // the career record
    int getEquippedBoltTotal(int profile, int character);
    int buyBolt(int profile, int category, int item, int unknown); // an item's price
    // Writes the bolt-on's model file name to path (256 bytes).
    bool getBoltModelName(int profile, int character, struct tCharBolt* bolt, char* path);
    // Unnamed (see docs/unnamed_symbols.md): a rider's profile index and character.
    static int getCharacterID(int rider); // descriptive name
    static int getProfileIndex(int rider); // descriptive name
    int getEquippedModelNames(int profile, int character, char* paths); // returns how many 256-byte paths it wrote
    int getEquippedModelNames(int rider, char* paths);
    bool getBoltModelName(int rider, struct tCharBolt* bolt, char* path);
    void markEquippedSlots(int profile, int category);
    int getProfileIndex(int rider, int* character); // returns the rider's profile index
    // Puts back a saved copy of a career's slots.
    void setSlots(int profile, int character, const tBEProfileSlot* slots); // descriptive name
    void initSlots(int profile, int character);
    cBEProfileLib* getCareer(int rider); // descriptive name
    tBEProfileSlot* getSlotAt(int profile, int character, int index); // descriptive name
    tBEProfileSlot* getSlotAt(int rider, int index); // descriptive name
    tBEProfileSlot* getSlots(int profile, int character, int* count); // all slots
    tBEProfileSlot* getSlots(int rider, int* count); // descriptive name
    void restoreEquippedSlots();
    bool toggleEquipped(int profile, int character, int boltID); // toggles the bolt-on
    int hasSlotFlags(int profile, int character, int id, int mask);
    int hasSlotFlags(int rider, int id, int mask);
    int getSlotsWithFlags(int profile, int character, int mask, tBEProfileSlot* list);
    int getNumSlotsWithFlags(int profile, int character, int mask);
    int getEquippedTextureNames(int profile, int character, char* paths);
    bool setEquipped(int profile, int category, int item, bool equip); // descriptive name
};

#endif /* BE_BEINTBOLT_H */
