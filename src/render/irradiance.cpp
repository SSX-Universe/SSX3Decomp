#include "common.h"
#include <string.h>
#include "render/irradiance.h"
#include "filesys.h"
#include "bx/memman.h"

INCLUDE_ASM("render/irradiance", Get__19cIrradianceDataBasei);
#ifdef SKIP_ASM
cIrradiance& cIrradianceDataBase::Get(int id)
{
    if (id >= mNumItem) {
        id = mNumItem - 1;
    }
    return mIrradianceArray[id];
}
#endif

INCLUDE_ASM("render/irradiance", func_0038AC20);

INCLUDE_ASM("render/irradiance", GetIDByName__19cIrradianceDataBasePCc);
#ifdef SKIP_ASM
// Names are 8 bytes each; an unknown name gives the first set.
int cIrradianceDataBase::GetIDByName(const char* name)
{
    for (int i = 0; i < mNumItem; i++) {
        if (strcmp(name, &mIrradianceNames[i * 8]) == 0) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("render/irradiance", Load__19cIrradianceDataBase);
#ifdef SKIP_ASM
// The file holds the count, then the names (8 bytes each), then the lighting sets.
void cIrradianceDataBase::Load()
{
    mData = FILE_load("data/worlds/irr.dat", 0x100);
    char* data = mData + sizeof(int);
    mNumItem = *reinterpret_cast<int*>(mData);
    int namesSize = mNumItem * 8;
    int arraySize = mNumItem * sizeof(cIrradiance);
    mIrradianceNames = new ("IrradianceNames", 0, 0) char[namesSize];
    char* sets = data + namesSize;
    mIrradianceArray = reinterpret_cast<cIrradiance*>(new ("IrradianceArray", 0x2000000, 0) char[arraySize]);
    memcpy(mIrradianceNames, data, namesSize);
    memcpy(mIrradianceArray, sets, arraySize);
    delete[] mData;
}
#endif

INCLUDE_RODATA("render/irradiance", D_00492E68);

INCLUDE_RODATA("render/irradiance", D_00492E80);

INCLUDE_RODATA("render/irradiance", D_00492E90);

