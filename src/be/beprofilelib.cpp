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
void cBEProfileLib::copy(const cBEProfileLib* source)
{
    for (int i = 0; i < 10; i++) {
        cBEProfileLib* record = &this[i];
        short* map = record->Unknown288;
        MEM_copy(record, &source[i], sizeof(cBEProfileLib));
        record->Unknown288 = map;
        for (int j = 0; j < D_004A11E8; j++) {
            map[j] = -1;
        }
        const tBEProfileSlot* slots = this[i].Unknown290;
        for (int slot = 0; slot < 525; slot++) {
            short id = slots[slot].Unknown0;
            if (id >= 0) {
                map[id] = slot;
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beprofilelib", backupCharProfile__13cBEProfileLibi);
#ifdef SKIP_ASM
extern signed char D_004A125C; // which character it is

void cBEProfileLib::backupCharProfile(int character)
{
    D_004A125C = character;
    MEM_copy(&BackupCharProfile, this + character, 0xF88);
}
#endif

INCLUDE_ASM("be/beprofilelib", restoreCharProfile__13cBEProfileLib);
#ifdef SKIP_ASM
extern signed char D_004A125C; // which character it is

void cBEProfileLib::restoreCharProfile()
{
    MEM_copy(this + D_004A125C, &BackupCharProfile, 0xF88);
}
#endif
