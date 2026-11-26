#include "common.h"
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

INCLUDE_ASM("render/irradiance", Load__19cIrradianceDataBase);

INCLUDE_RODATA("render/irradiance", D_00492E68);

INCLUDE_RODATA("render/irradiance", D_00492E80);

INCLUDE_RODATA("render/irradiance", D_00492E90);

