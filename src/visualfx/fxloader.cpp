#include "common.h"
#include "visualfx/fxloader.h"
#include "render/graphicsman.h"
#include "shape.h"
#include "filesys.h"
#include "realmem.h"

// An effect texture: its name in the shape files and how it's loaded (no source name). Size 0xC.
struct tUnknownEffectShape {
    /* 0x0 */ char Name[8];
    /* 0x8 */ eGMTexLockType LockType;
};

// The effect shapes the loader looks up by name (July 17 fxloader.cpp assert: strlen(gFXShape[i].Name) == 4).
extern tUnknownEffectShape gFXShape[];

INCLUDE_ASM("visualfx/fxloader", __9cFXLoaderb);
#ifdef SKIP_ASM
// Loads the effect textures from the particle shapes and, unless particlesOnly, the effect shapes.
cFXLoader::cFXLoader(bool particlesOnly)
{
    char* files[2];
    int textureId;
    SHAPE* shape;
    int numFiles = particlesOnly ? 1 : 2;
    for (int i = 0; i < numFiles; i++) {
        switch (i) {
        case 0:
            files[i] = FILE_load("data/textures/particle.ssh", 0x100);
            break;
        case 1:
            files[i] = FILE_load("data/textures/effects.ssh", 0x100);
            break;
        }
    }
    cGraphicsMan* graphicsMan = D_004A5B80;
    for (int effect = 0; effect < 81; effect++) {
        shape = 0;
        for (int i = 0; i < numFiles; i++) {
            shape = SHAPE_locatez(files[i], gFXShape[effect].Name);
            if (shape) {
                break;
            }
        }
        textureId = -1;
        if (shape) {
            textureId = D_004A5B80->AddTexture(shape, gFXShape[effect].Name, gFXShape[effect].LockType, true, -1);
        }
        graphicsMan->setEffectTexMap(effect, textureId);
    }
    for (int i = 0; i < numFiles; i++) {
        MEM_free(files[i]);
    }
    for (int i = 0; i < 10; i++) {
        graphicsMan->mCharSpecTexID[i] = graphicsMan->getEffectTexMap(71 + i);
    }
}
#endif

INCLUDE_ASM("visualfx/fxloader", _$_9cFXLoader);
#ifdef SKIP_ASM
// Removes the effect textures that were loaded.
cFXLoader::~cFXLoader()
{
    cGraphicsMan* graphicsMan = D_004A5B80;
    for (int i = 0; i < 81; i++) {
        if (graphicsMan->getEffectTexMap(i) != -1) {
            graphicsMan->RemoveTexture(graphicsMan->getEffectTexMap(i));
            graphicsMan->setEffectTexMap(i, -1);
        }
    }
}
#endif

INCLUDE_RODATA("visualfx/fxloader", D_00487918);

INCLUDE_RODATA("visualfx/fxloader", D_00487938);

