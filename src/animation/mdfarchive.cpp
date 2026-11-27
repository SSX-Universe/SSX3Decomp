#include "common.h"
#include "animation/mdfarchive.h"
#include "bx/memman.h"
#include "refpack.h"
#include "realmem.h"
#include <string.h>
#include <stdio.h>

INCLUDE_ASM("animation/mdfarchive", func_00314AC0);

INCLUDE_ASM("animation/mdfarchive", func_00314AE0);

INCLUDE_ASM("animation/mdfarchive", func_00314B70);

INCLUDE_ASM("animation/mdfarchive", getModelPart__C11cMdfArchivePCc);
#ifdef SKIP_ASM
// A new copy of the model with the given name (case ignored), or 0.
tMdfModelHeader* cMdfArchive::getModelPart(const char* name) const
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        if (strcasecmp(name, ModelHeaders[i].mName) == 0) {
            return getModelPartByIndex(i);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", func_00314C98);

INCLUDE_ASM("animation/mdfarchive", getModelPartByIndex__C11cMdfArchivei);
#ifdef SKIP_ASM
// Returns a new copy of a model: its header followed by its unpacked data.
tMdfModelHeader* cMdfArchive::getModelPartByIndex(int index) const
{
    char tmpstr[64];
    sprintf(tmpstr, "MdfModel %s", ModelHeaders[index].mName);
    tMdfModelHeader* header = reinterpret_cast<tMdfModelHeader*>(
        new (tmpstr, 0x3000000, 0) char[ModelHeaders[index].mDataSize + sizeof(tMdfModelHeader)]);
    MEM_copy(header, &ModelHeaders[index], sizeof(tMdfModelHeader));
    if (ModelHeaders[index].mDataSize != 0) {
        unpack(Data + ModelHeaders[index].mDataOffset, header + 1);
    }
    return header;
}
#endif

INCLUDE_RODATA("animation/mdfarchive", D_0048A5D0);

