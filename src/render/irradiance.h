#ifndef RENDER_IRRADIANCE_H
#define RENDER_IRRADIANCE_H

#include "common.h"

// One lighting set: a name, an ambient colour and two lights. Size 0xA0 on the PS2 (0x44 in the PSP build).
class cIrradiance {
public:
    /* 0x00 */ char name[16];
    /* 0x10 */ int ambientColor;
    /* 0x14 */ char Unknown14[0x8C];
};

// The loaded lighting sets, looked up by name. Size 0x10 (PSP names).
class cIrradianceDataBase {
public:
    void Load();
    int GetIDByName(const char* name);
    cIrradiance& Get(int id);
    cIrradiance& Get() { return Get(mDefaultId); }
    static cIrradianceDataBase& GetTheDataBase() { return TheDataBase; }
    void SetDefaultIDByName(const char* name) { mDefaultId = GetIDByName(name); }

    /* 0x0 */ char* mData;
    /* 0x4 */ int mNumItem;
    /* 0x8 */ cIrradiance* mIrradianceArray;
    /* 0xC */ char* mIrradianceNames;

    static int mDefaultId;
    static cIrradianceDataBase TheDataBase;
};

#endif /* RENDER_IRRADIANCE_H */
