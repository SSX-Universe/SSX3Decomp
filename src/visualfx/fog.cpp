#include "common.h"
#include "render/ps2graphicsman.h"
#include "world/chunkresolve.h"
#include <stdlib.h>
#include "render/graphicsman.h"
#include "visualfx/fogparticleman.h"

INCLUDE_ASM("visualfx/fog", __15cFogParticleMan);
#ifdef SKIP_ASM
cFogParticleMan::cFogParticleMan()
{
    miNumSphere = 0;
}
#endif

INCLUDE_ASM("visualfx/fog", render__15cFogParticleMan);
#ifdef SKIP_ASM
// Draws this frame's fog spheres back to front with the fog texture, then empties the list.
void cFogParticleMan::render()
{
    if (miNumSphere != 0) {
        qsort(mSortKey, miNumSphere, sizeof(tFogSortKey), _FogSortFuc);
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        int texture = cGraphicsMan::TheGraphicsMan->getEffectTexMap(4);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(7);
        cGraphicsMan::TheGraphicsMan->SetAlphaSort(2, 0x3FF);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture, 0);
        cGraphicsMan::TheGraphicsMan->SetTextureClamp(3);
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 1);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
        cGraphicsMan::TheGraphicsMan->SetDepthMask(1);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(0, 3, 0);
        platformrender();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        miNumSphere = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/fog", _FogSortFuc__15cFogParticleManPCvT1);
#ifdef SKIP_ASM
int cFogParticleMan::_FogSortFuc(const void* a, const void* b)
{
    const tFogSortKey* ka = static_cast<const tFogSortKey*>(a);
    const tFogSortKey* kb = static_cast<const tFogSortKey*>(b);
    if (ka->miZ < kb->miZ) {
        return 1;
    }
    if (kb->miZ < ka->miZ) {
        return -1;
    }
    return 0;
}
#endif

INCLUDE_ASM("visualfx/fog", addFogInstance__18cPS2FogParticleManPPC23tParticleInstanceRecordi11GMClipCodes);
#ifdef SKIP_ASM
// The clip outcode of a projected point (cPS2GraphicsMan::GetOutCode's tests without its transform).
static inline int fogOutCode(const cPS2GraphicsMan* graphicsMan, const t4Vector& p)
{
    int code = 0;
    if (p.x < graphicsMan->Unknown6B70.x) {
        code |= 2;
    }
    if (graphicsMan->Unknown6B80.x < p.x) {
        code |= 1;
    }
    if (p.y < graphicsMan->Unknown6B70.y) {
        code |= 8;
    }
    if (graphicsMan->Unknown6B80.y < p.y) {
        code |= 4;
    }
    if (p.w < 0.0f) {
        code ^= 0x2F;
    } else {
        if (graphicsMan->Unknown6B70.z < p.z) {
            code |= 0x20;
        }
        if (p.z < graphicsMan->Unknown6B80.z) {
            code |= 0x10;
        }
    }
    return code;
}

// Adds a sprite for each fog sphere of each volume (ported from DevvyDont's cPS2FogParticleMan_addFogInstance).
// Volumes 25000 or more away are skipped and fade out from 18000; spheres fade in from 500 to 2500. With
// clipCodes set, a sprite with both corners outside the same clip edge is dropped. Only the first mesh of the
// hierarchy is read, once per mesh, and miNumSphere is never checked against the 256 sprites.
void cPS2FogParticleMan::addFogInstance(const tParticleInstanceRecord** volumes, int count, GMClipCodes clipCodes)
{
    cPS2GraphicsMan* graphicsMan = static_cast<cPS2GraphicsMan*>(D_004A5B80);
    if (graphicsMan->Unknown6B90 == 0) {
        graphicsMan->UpdateViewMatrices();
    }
    for (int i = 0; i < count; i++) {
        const tParticleInstanceRecord* volume = volumes[i];
        t4Vector viewCentre = graphicsMan->Unknown6B30 * t4Vector((volume->m_fvMin + volume->m_fvMax) * 0.5f, 1.0f);
        float centreDepth = (int)viewCentre.w;
        if (centreDepth >= 25000.0f) {
            continue;
        }
        float fade;
        if (centreDepth < 18000.0f) {
            fade = 1.0f;
        } else {
            fade = (25000.0f - centreDepth) * 0.000142857141f;
        }
        t4Matrix modelView = *reinterpret_cast<const t4Matrix*>(volume->m_fmTransform) * graphicsMan->Unknown6B30;
        tParticleModelRecord* model = volume->m_pModel;
        tParticleMeshHeirarchyRecord* heirarchy = model->m_ParticleMeshHeirarchy.m_pMeshHeirarchy;
        for (int j = 0; j < model->m_iNumParticleMeshes; j++) {
            tParticleMeshRecord* mesh = heirarchy->m_ParticleMesh.m_pParticleMesh;
            if (mesh != 0 && mesh->m_iNumParticleVolumes != 0) {
                tParticleVolumeRecord* sphere = mesh->m_ParticleVolumes.m_pVolume;
                for (int k = 0; k < mesh->m_iNumParticleVolumes; k++, sphere++) {
                    t4Vector viewPos = modelView * t4Vector(sphere->m_fvPos.x, sphere->m_fvPos.y, sphere->m_fvPos.z, 1.0f);
                    int depth = (int)viewPos.w;
                    if (depth > 0) {
                        float fd = depth;
                        float nearFade;
                        if (fd <= 500.0f) {
                            nearFade = 0.0f;
                        } else if (fd < 2499.66748046875f) {
                            nearFade = (fd - 500.0f) * 0.00050008314f;
                        } else {
                            nearFade = 1.0f;
                        }
                        float alpha = fade * nearFade;
                        if (alpha != 0.0f) {
                            viewPos.w = 1.0f / viewPos.w;
                            unsigned short id = miNumSphere;
                            mSortKey[id].mIdx = id;
                            mSortKey[id].miZ = depth;
                            viewPos.x *= viewPos.w;
                            viewPos.y *= viewPos.w;
                            float size = sphere->m_fRadius * viewPos.w;
                            t4Vector offset(graphicsMan->Unknown6AF0.Unknown00[0][0] * size,
                                            graphicsMan->Unknown6AF0.Unknown00[1][1] * size, 0.0f, 0.0f);
                            Unknown010[miNumSphere].TopLeft = viewPos - offset;
                            Unknown010[miNumSphere].BottomRight = viewPos + offset;
                            if (clipCodes != GM_CLIPCODE_INSIDE) {
                                if (fogOutCode(graphicsMan, Unknown010[miNumSphere].TopLeft) &
                                    fogOutCode(graphicsMan, Unknown010[miNumSphere].BottomRight)) {
                                    continue;
                                }
                            }
                            Unknown010[miNumSphere].Colour[0] = alpha * 128.0f;
                            Unknown010[miNumSphere].Colour[1] = sphere->m_fvRGB.x * 128.0f;
                            Unknown010[miNumSphere].Colour[2] = sphere->m_fvRGB.y * 128.0f;
                            Unknown010[miNumSphere].Colour[3] = sphere->m_fvRGB.z * 128.0f;
                            miNumSphere++;
                        }
                    }
                }
            }
        }
    }
}
#endif
