#ifndef RENDER_PS2LIGHTMAN_H
#define RENDER_PS2LIGHTMAN_H

#pragma interface

#include "common.h"
#include "render/lightman.h"
#include "bx/memman.h"

class cLightInst;

// The PS2 light manager (the PSP build's cPSPLightMan). Only the members used by decompiled code are declared.
class cPS2LightMan : public cLightMan {
public:
    virtual void SetAmbient(const tARGB& colour); // empty in retail
    virtual void LoadLight(int light, int channel); // empty in retail
    virtual void SetChannel(int light, int channel); // empty in retail
    virtual void ClearChannel(int channel); // empty in retail
    cPS2LightMan() {}
    virtual cLightInst* GetLightObj(int index);
    virtual void CreateAmbient(int index, const tARGB& colour, float intensity);
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, float intensity);
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position, float radius, int flags);
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                            float innerAngle, float outerAngle, int flags, float radius);
    virtual void Purge();
    virtual void Init(int numLights);
    virtual void CreateLights(tLightRecord* lights, int count, int first);
    void ResetDynamicLights();
    int GetDynamicLight();

    /* 0x00 */ // vtable pointer
    /* 0x04 */ cLightInst* m_pLights;
    /* 0x08 */ int m_iStartDynLight;
    /* 0x0C */ int m_iDynLight;
    /* 0x10 */ int m_iMaxLights;
};

// Inline bodies (their out-of-line copies are in inline/ps2lightman_394C68).
inline void cPS2LightMan::SetAmbient(const tARGB& colour)
{
}

inline void cPS2LightMan::LoadLight(int light, int channel)
{
}

inline void cPS2LightMan::SetChannel(int light, int channel)
{
}

inline void cPS2LightMan::ClearChannel(int channel)
{
}

// Inline bodies; their out-of-line copies are in inline/ps2lightman_394C68.cpp.

inline cLightInst* cPS2LightMan::GetLightObj(int index)
{
    return &m_pLights[index];
}

inline void cPS2LightMan::Init(int numLights)
{
    m_iStartDynLight = numLights;
    m_iDynLight = 0;
    m_iMaxLights = numLights + 50;
    m_pLights = new ("LightInst", 0, 0) cLightInst[numLights + 50];
}

inline void cPS2LightMan::Purge()
{
    delete[] m_pLights;
}

inline void cPS2LightMan::ResetDynamicLights()
{
    m_iDynLight = 0;
}

// Hands out the next dynamic light slot.
inline int cPS2LightMan::GetDynamicLight()
{
    return m_iStartDynLight + m_iDynLight++;
}

#endif /* RENDER_PS2LIGHTMAN_H */
