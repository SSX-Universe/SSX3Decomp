#ifndef RENDER_IRRADIANCE_H
#define RENDER_IRRADIANCE_H

#include "common.h"
#include "vector.h"

struct tLightRecord;

// One lighting set. Size 0xA0 on the PS2: ten four-float rows (the PS2 functions work on all ten, VU0 a row
// at a time). The PSP build's 0x44-byte layout (a name, an ambient colour and two lights) doesn't apply.
class cIrradiance {
public:
    void Clear(); // PSP name: zeroes every row
    // Unnamed; see docs/unnamed_symbols.md.
    void func_00389290(const float* values); // fills the rows from a table, 3 floats apart
    // Adds a light of colour from (x, y, z), weighted by scale, to every row (spherical harmonics).
    void func_00389308(float scale, float x, float y, float z, const t3Vector& colour);
    void func_00389520(const t4Vector& dir, const t3Vector& colour); // func_00389308 at full strength
    void func_00389558(const t3Vector& colour); // adds to the first row
    void func_00389590(const cIrradiance& other, const t4Vector& colour, float scale);
    void func_00389620(const cIrradiance& other, float scale); // adds other's fourth components
    void func_00389660(const t4Vector& colour);
    void func_003896C0(const t4Vector& colour, float scale);
    void func_0038A6A8(const t4Vector& position, const tLightRecord* light); // adds one light (not decompiled yet)
    void func_00389C38(const t4Vector* pos);
    // Unnamed: rotates the rows' spherical harmonics by rotation (not decompiled yet; func_00389CB8 passes 3, 3).
    void func_00389840(const t3Matrix& rotation, int unknown1, int unknown2);
    void func_00389CB8(const t4Vector* pos, float scale); // adds a sun term towards pos
    cIrradiance& operator*(float scale); // PSP name: scales every row in place

    static const t4Vector kv4White; // PSP name

    // The rows as vectors (the storage is plain floats: a local cIrradiance runs no constructor loop).
    t4Vector& Row(int i) { return *reinterpret_cast<t4Vector*>(Data[i]); }
    const t4Vector& Row(int i) const { return *reinterpret_cast<const t4Vector*>(Data[i]); }

    /* 0x00 */ float Data[10][4] __attribute__((aligned(16)));
};

cIrradiance operator+(const cIrradiance& a, const cIrradiance& b); // PSP name
cIrradiance operator*(const cIrradiance& irradiance, float scale); // PSP name

// The loaded lighting sets, looked up by name. Size 0x10 (PSP names).
class cIrradianceDataBase {
public:
    void Load();
    void Purge(); // PSP name
    int GetIDByName(const char* name);
    cIrradiance& Get(int id);
    cIrradiance& func_0038AC20(const char* name); // Get(GetIDByName(name))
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
