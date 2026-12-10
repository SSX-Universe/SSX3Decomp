#include "common.h"

INCLUDE_ASM("_Unknown/func_002DC7B0", platformrender__18cPS2FogParticleMan);
#ifdef SKIP_ASM
#include "visualfx/fogparticleman.h"
#include "render/graphicsman.h"
#include "render/ps2graphicsman.h"
#include "render/ps2scratchpad.h"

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
    int max = ((D_004A4474->DefaultSize << 4 >> 4) - 4) * 2 / 5 - 1;
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(D_004A5B80);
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
            reinterpret_cast<unsigned long*>(D_004A4474->func_0038F460(reinterpret_cast<char*>(buffer), -1, 0));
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
        packet[0] = (qwc + 1) | 0x10000000;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>(qwc | 0x50000000) << 32;
        packet[4] = (0x14000000UL << 32) | 0x8001;
        packet[5] = 0;
        packet[6] = 86;
        packet[7] = 0;
        packet[8] = (n | 0x8000) | (43008UL << 47);
        packet[9] = 0x52512;
        int rest = left - n;
        packet += 10;
        for (int i = start; i < start + n; i++) {
            tUnknownFogParticle* sprite = &Unknown010[mSortKey[i].mIdx];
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
            reinterpret_cast<unsigned long*>(D_004A4474->func_0038F668(reinterpret_cast<char*>(packet), 4));
        // AddDMAToWorld, with VifPtr set past the end directly.
        cPS2DeferManager* deferMan = graphics->mpDeferMan;
        sDrawState* drawState = graphics->m_pCurrentDrawState;
        if (deferMan->mNumSubmitDMA < 0xA28) {
            drawState->Unknown8 = (drawState->Unknown8 & ~0x1F) | (deferMan->mActivePortIndex & 0x1F);
            int unknown = deferMan->Unknown69CC0;
            tUnknownDeferPacket* queued = reinterpret_cast<tUnknownDeferPacket*>(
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
