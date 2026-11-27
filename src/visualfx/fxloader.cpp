#include "common.h"
#include "visualfx/fxloader.h"
#include "render/graphicsman.h"

INCLUDE_ASM("visualfx/fxloader", __9cFXLoaderb);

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

