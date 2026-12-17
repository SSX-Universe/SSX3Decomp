#include "common.h"
#include "be/belibrary.h"
#include "realmem.h"

INCLUDE_ASM("be/beprofilelib", initAll__13cBEProfileLibi);
#ifdef SKIP_ASM
void cBEProfileLib::initAll(int unknown)
{
    for (int i = 0; i < 10; i++) {
        this[i].init(i, unknown);
    }
}
#endif

INCLUDE_ASM("be/beprofilelib", initAllAggression__13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::initAllAggression()
{
    for (int i = 0; i < 10; i++) {
        this[i].initAggression(i);
    }
}
#endif

INCLUDE_ASM("be/beprofilelib", copy__13cBEProfileLibPC13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::copy(const cBEProfileLib* pSrcProfileLib)
{
    for (int i = 0; i < 10; i++) {
        cBEProfileLib* record = &this[i];
        short* map = record->mpBoltsMap;
        MEM_copy(record, &pSrcProfileLib[i], sizeof(cBEProfileLib));
        record->mpBoltsMap = map;
        for (int j = 0; j < gTotalNumBolts; j++) {
            map[j] = -1;
        }
        const tBEProfileSlot* slots = this[i].mSlots;
        for (int slot = 0; slot < 525; slot++) {
            short id = slots[slot].BoltID;
            if (id >= 0) {
                map[id] = slot;
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beprofilelib", backupCharProfile__13cBEProfileLibi);
#ifdef SKIP_ASM
extern signed char gBackupCharacter; // which character it is

void cBEProfileLib::backupCharProfile(int character)
{
    gBackupCharacter = character;
    MEM_copy(&BackupCharProfile, this + character, sizeof(BackupCharProfile));
}
#endif

INCLUDE_ASM("be/beprofilelib", restoreCharProfile__13cBEProfileLib);
#ifdef SKIP_ASM
extern signed char gBackupCharacter; // which character it is

void cBEProfileLib::restoreCharProfile()
{
    MEM_copy(this + gBackupCharacter, &BackupCharProfile, 0xF88);
}
#endif
