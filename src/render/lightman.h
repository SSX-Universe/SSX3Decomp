#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "argb.h"

struct tLightRecord;

// One light slot (PSP name). On PS2 its Create functions are empty; the light manager keeps an array of them.
class cLightInst {
public:
    void CreateAmbient(const tARGB& colour, float intensity);
    void CreateDirectional(const tARGB& colour, const t3Vector& direction, float intensity);
    void CreatePoint(const tARGB& colour, const t3Vector& position, float radius, int flags);
    void CreateSpot(const tARGB& colour, const t3Vector& position, const t3Vector& direction, float innerAngle,
                    float outerAngle, int flags, float radius);

    /* 0x0 */ int Unknown0;
};

// The light manager's interface. The vtable pointer is its only member on PS2; the virtual functions are in
// retail vtable order (D_00493650 for cPS2LightMan). Parameter names are descriptive, the types are from the
// PSP build.
class cLightMan {
public:
    cLightMan();
    virtual ~cLightMan();
    virtual cLightInst* GetLightObj(int index) = 0;
    virtual void Init(int numLights) = 0;
    virtual void Purge() = 0;
    virtual void CreateLights(tLightRecord* lights, int first, int count) = 0;
    virtual void ResetDynamicLights() = 0;
    virtual int GetDynamicLight() = 0;
    virtual void SetAmbient(const tARGB& colour) = 0;
    virtual void CreateAmbient(int index, const tARGB& colour, float intensity);
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, float intensity) = 0;
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position, float radius, int flags) = 0;
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                            float innerAngle, float outerAngle, int flags, float radius) = 0;
    virtual void LoadLight(int light, int channel);
    virtual void SetChannel(int light, int channel);
    virtual void ClearChannel(int channel);

    static cLightMan* construct();
    static cLightMan* getTheLightMan();

    static cLightMan* TheLightMan; // set by the constructor
};

// Inline bodies (their out-of-line copies are in inline/lightman_394C40).
inline cLightMan* cLightMan::getTheLightMan()
{
    return TheLightMan;
}

inline void cLightMan::CreateAmbient(int index, const tARGB& colour, float intensity)
{
}

inline void cLightMan::LoadLight(int light, int channel)
{
}

inline void cLightMan::SetChannel(int light, int channel)
{
}

inline void cLightMan::ClearChannel(int channel)
{
}

#endif /* RENDER_LIGHTMAN_H */
