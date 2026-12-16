#include "common.h"
#include "render/ps2graphicsman.h"
#include "libgraph.h"
#include "world/chunkresolve.h"
#include <stdlib.h>
#include "render/graphicsman.h"
#include "visualfx/fogparticleman.h"
#include "render/ps2scratchpad.h"
#include "confman/cmrender.h"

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
    if (p.x < graphicsMan->ScreenMin.x) {
        code |= 2;
    }
    if (graphicsMan->ScreenMax.x < p.x) {
        code |= 1;
    }
    if (p.y < graphicsMan->ScreenMin.y) {
        code |= 8;
    }
    if (graphicsMan->ScreenMax.y < p.y) {
        code |= 4;
    }
    if (p.w < 0.0f) {
        code ^= 0x2F;
    } else {
        if (graphicsMan->ScreenMin.z < p.z) {
            code |= 0x20;
        }
        if (p.z < graphicsMan->ScreenMax.z) {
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
    cPS2GraphicsMan* graphicsMan = static_cast<cPS2GraphicsMan*>(GrMan);
    if (graphicsMan->Unknown6B90 == 0) {
        graphicsMan->ComputeNetMatrix();
    }
    for (int i = 0; i < count; i++) {
        const tParticleInstanceRecord* volume = volumes[i];
        t4Vector viewCentre = graphicsMan->ScreenNetMatrix * t4Vector((volume->m_fvMin + volume->m_fvMax) * 0.5f, 1.0f);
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
        t4Matrix modelView = *reinterpret_cast<const t4Matrix*>(volume->m_fmTransform) * graphicsMan->ScreenNetMatrix;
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
                        } else if (fd < cfm_sav::Render_Fog_kFogFadeOutDistBegin) {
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
                            t4Vector offset(graphicsMan->ScreenMatrix.Unknown00[0][0] * size,
                                            graphicsMan->ScreenMatrix.Unknown00[1][1] * size, 0.0f, 0.0f);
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

INCLUDE_ASM("visualfx/fog", platformrender__18cPS2FogParticleMan);
#ifdef SKIP_ASM

// A float's bits, for a GS register word.
static inline int floatBits(float f)
{
    return *reinterpret_cast<int*>(&f);
}

// Draws the sorted fog sprites (PSP name, slot 3): one GS packet per batch of sprites that fits the scratchpad
// buffer, each sprite a textured SPRITE pair (ST, RGBAQ and XYZ2 per corner), queued with the current draw state.
void cPS2FogParticleMan::platformrender()
{
    int left = miNumSphere;
    int start = 0;
    // The size is read as a signed 28-bit field.
    int max = ((SPRMan->DefaultSize << 4 >> 4) - 4) * 2 / 5 - 1;
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    if (left <= 0) {
        return;
    }
    float one = 1.0f;
    do {
        int n = max;
        unsigned long* buffer = graphics->VifPtr;
        if (left < n) {
            n = left;
        }
        unsigned long* packet =
            reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(buffer), -1, 0));
        int odd;
        int qwc;
        float st0[2];
        float st1[2];
        st0[0] = 0.0f;
        st0[1] = 0.0f;
        st1[0] = one;
        st1[1] = one;
        if ((n & 1) == 0) {
            odd = 0;
            qwc = (n * 5 >> 1) + 3;
        } else {
            odd = 1;
            qwc = (n * 5 >> 1) + 4;
        }
        packet[0] = (qwc + 1) | DMA_TAG_CNT;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>(qwc | VIF_DIRECT) << 32;
        packet[4] = (0x14000000UL << 32) | 0x8001;
        packet[5] = 0;
        packet[6] = 86;
        packet[7] = 0;
        packet[8] = SCE_GIF_SET_TAG(n, 1, 0, 0, SCE_GIF_REGLIST, 5);
        packet[9] = 0x52512;
        int rest = left - n;
        packet += 10;
        for (int i = start; i < start + n; i++) {
            tFogParticle* sprite = &Unknown010[mSortKey[i].mIdx];
            float q = sprite->TopLeft.w;
            packet[0] = floatBits(st0[0] * q) | (static_cast<unsigned long>(floatBits(st0[1] * q)) << 32);
            packet[1] = (int)sprite->Colour[1] | (static_cast<unsigned long>((int)sprite->Colour[2]) << 8) |
                        (static_cast<unsigned long>((int)sprite->Colour[3]) << 16) |
                        (static_cast<unsigned long>((int)sprite->Colour[0]) << 24) |
                        (static_cast<unsigned long>(floatBits(q)) << 32);
            packet[2] = (int)sprite->TopLeft.x | (static_cast<unsigned long>((int)sprite->TopLeft.y) << 16) |
                        (static_cast<unsigned long>((int)(sprite->TopLeft.z * q)) << 32);
            packet[3] = floatBits(st1[0] * q) | (static_cast<unsigned long>(floatBits(st1[1] * q)) << 32);
            packet[4] = (int)sprite->BottomRight.x | (static_cast<unsigned long>((int)sprite->BottomRight.y) << 16) |
                        (static_cast<unsigned long>((int)(sprite->BottomRight.z * q)) << 32);
            packet += 5;
        }
        if (odd) {
            *packet++ = 0;
        }
        unsigned long* end =
            reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(packet), 4));
        // AddDMAToWorld, with VifPtr set past the end directly.
        cPS2DeferManager* deferMan = graphics->mpDeferMan;
        sDrawState* drawState = graphics->m_pCurrentDrawState;
        if (deferMan->mNumSubmitDMA < 0xA28) {
            drawState->Unknown8 = (drawState->Unknown8 & ~0x1F) | (deferMan->mActivePortIndex & 0x1F);
            int unknown = deferMan->Unknown69CC0;
            tDeferPacket* queued = reinterpret_cast<tDeferPacket*>(
                (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
            queued->DrawState = *drawState;
            queued->Start = buffer;
            queued->End = end;
            queued->Unknown1C = unknown;
            queued->Flag = false;
        }
        graphics->VifPtr = end + 2;
        left = rest;
        start += n;
    } while (left > 0);
}
#endif
