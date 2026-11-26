#include "common.h"
#include <string.h>
#include "render/irradiance.h"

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

INCLUDE_RODATA("render/irradiance", D_00492E68);

INCLUDE_RODATA("render/irradiance", D_00492E80);

INCLUDE_RODATA("render/irradiance", D_00492E90);

