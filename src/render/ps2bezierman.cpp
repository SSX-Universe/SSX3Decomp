#include "common.h"
#include "render/ps2bezierman.h"
#include "render/ps2graphicsman.h"
#include "render/rendertoggles.h"
#include "world/worldcache.h"

INCLUDE_ASM("render/ps2bezierman", Init__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", Purge__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Purge()
{
    func_0038D660();
    if (Unknown440) {
        delete[] Unknown440;
    }
    if (Unknown444) {
        delete[] Unknown444;
    }
    if (Unknown448) {
        delete[] Unknown448;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", Reset__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Reset()
{
    mCache.func_003739D0();
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatches()
{
    Unknown458 = 0;
    Unknown3C9C = 0;
    Unknown4A60 = 0;
    Unknown4D84 = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", AddPatch__13cPS2BezierManP12tPatchRecordPCUcPCibP10tLightMats);
#ifdef SKIP_ASM
// Puts the patch on the list for its lod level when all four lod bytes agree, else on the mixed list. A full
// list drops the patch.
void cPS2BezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                             tLightMats* lights)
{
    if (lod[0] == lod[2] && lod[1] == lod[3] && lod[0] == lod[1]) {
        switch (lod[0]) {
        case 4:
            if (Unknown458 < 900) {
                tUnknownPatchEntry* entry = &Unknown45C[Unknown458++];
                entry->Flag = flag;
                entry->Patch = patch;
                entry->Type = 0;
                entry->Unknown0C = patch->Unknown1A6;
            }
            break;
        case 6:
            if (Unknown3C9C < 220) {
                tUnknownPatchEntry* entry = &Unknown3CA0[Unknown3C9C++];
                entry->Flag = flag;
                entry->Type = 1;
                entry->Patch = patch;
                entry->Unknown0C = patch->Unknown1A8;
            }
            break;
        case 8:
            if (Unknown4A60 < 50) {
                tUnknownPatchEntry* entry = &Unknown4A64[Unknown4A60++];
                entry->Flag = flag;
                entry->Type = 2;
                entry->Patch = patch;
                entry->Unknown0C = patch->Unknown1AA;
            }
            break;
        }
    } else if (Unknown4D84 < 75) {
        tUnknownMixedPatchEntry* entry = &Unknown4D88[Unknown4D84++];
        entry->Flag = flag;
        entry->Patch = patch;
        entry->Type = (lod[0] == 8 || lod[1] == 8 || lod[2] == 8 || lod[3] == 8) ? 2 : 0;
        entry->Unknown0C = patch->Unknown1AA;
        for (int i = 0; i < 4; i++) {
            entry->Lod[i] = lod[i];
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", AddPatch__13cPS2BezierManP12tPatchRecordPCUcPCib);
#ifdef SKIP_ASM
void cPS2BezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag)
{
    if (!cRenderToggles::m_DisablePatches) {
        AddPatch(patch, lod, indices, flag, 0);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038B370);

INCLUDE_ASM("render/ps2bezierman", func_0038C590);

INCLUDE_ASM("render/ps2bezierman", func_0038C788);

INCLUDE_ASM("render/ps2bezierman", func_0038CA08__13cPS2BezierManP12tPatchRecord);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::func_0038CA08(tPatchRecord* patch)
{
    return static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)
        ->func_0037DF88(t4Vector(patch->m_fvMin, 1.0f), t4Vector(patch->m_fvMax, 1.0f));
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038CA70);

INCLUDE_ASM("render/ps2bezierman", func_0038CE20);

INCLUDE_ASM("render/ps2bezierman", func_0038D168);

INCLUDE_ASM("render/ps2bezierman", func_0038D448);

INCLUDE_ASM("render/ps2bezierman", func_0038D638__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_0038D638()
{
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038D660__Fv);
#ifdef SKIP_ASM
void func_0038D660() {}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038D668);

INCLUDE_ASM("render/ps2bezierman", func_0038D690);

INCLUDE_ASM("render/ps2bezierman", func_0038D968);

