#include "common.h"
#include "be/bedbprofile.h"

INCLUDE_ASM("be/bedbprofile", func_001513B8);

INCLUDE_ASM("be/bedbprofile", func_001515B8__13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::func_001515B8()
{
    int count = Unknown28C;
    for (int i = 0; i < count; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        if (slot->Unknown2 & 4) {
            slot->Unknown2 |= 0x10;
        } else {
            slot->Unknown2 &= ~0x10;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151600__13cBEProfileLibii);

INCLUDE_ASM("be/bedbprofile", func_001519E0__13cBEProfileLibi);

INCLUDE_ASM("be/bedbprofile", func_00151A88);

INCLUDE_ASM("be/bedbprofile", func_00151BD0__13cBEProfileLib);
#ifdef SKIP_ASM
void cBEProfileLib::func_00151BD0()
{
    for (int i = 0; i < Unknown28C; i++) {
        tBEProfileSlot* slot = &Unknown290[i];
        if (slot->Unknown2 & 0x20) {
            slot->Unknown2 |= 0x16;
        } else {
            slot->Unknown2 &= ~0x10;
            slot->Unknown2 &= ~4;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C20__13cBEProfileLibi);
#ifdef SKIP_ASM
int cBEProfileLib::func_00151C20(int slot)
{
    if (slot >= Unknown28C) {
        return -1;
    } else {
        return (slot + Unknown290)->Unknown0;
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C48__13cBEProfileLibib);
#ifdef SKIP_ASM
void cBEProfileLib::func_00151C48(int id, bool value)
{
    int slot = Unknown288[id];
    tBEProfileSlot* entry = slot >= 0 ? &Unknown290[slot] : 0;
    if (value) {
        entry->Unknown2 |= 2;
    } else {
        entry->Unknown2 &= ~2;
    }
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00151C90);

INCLUDE_ASM("be/bedbprofile", func_00151EF0);

INCLUDE_ASM("be/bedbprofile", func_001520E8);

INCLUDE_ASM("be/bedbprofile", func_001521F0);

INCLUDE_ASM("be/bedbprofile", func_00152340__13cBEProfileLibi);
#ifdef SKIP_ASM
int cBEProfileLib::func_00152340(int id)
{
    return (getSlot(id)->Unknown2 & 0x10) > 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", func_00152368__13cBEProfileLibii);
#ifdef SKIP_ASM
int cBEProfileLib::func_00152368(int id, int mask)
{
    return (~static_cast<unsigned short>(getSlot(id)->Unknown2) & mask) == 0;
}
#endif

INCLUDE_ASM("be/bedbprofile", getScoreStats__16cBECharProfileDB13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
tBETrackScore* cBECharProfileDB::getScoreStats(eBELocationID location, eBEGameEvent event)
{
    int type = cBELibrary::getScoreType(location, event);
    return type != 26 ? &mScoreStats[type] : 0;
}
#endif

