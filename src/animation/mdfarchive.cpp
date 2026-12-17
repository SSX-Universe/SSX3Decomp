#include "common.h"
#include "animation/mdfarchive.h"
#include "bx/memman.h"
#include "refpack.h"
#include "realmem.h"
#include "filesys.h"
#include <string.h>
#include <stdio.h>

INCLUDE_ASM("animation/mdfarchive", __11cMdfArchive);
#ifdef SKIP_ASM
cMdfArchive::cMdfArchive()
{
    Archive = 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", _$_11cMdfArchive);
#ifdef SKIP_ASM
cMdfArchive::~cMdfArchive()
{
    purge();
}
#endif

INCLUDE_ASM("animation/mdfarchive", purge__11cMdfArchive);
#ifdef SKIP_ASM
void cMdfArchive::purge()
{
    if (Archive) {
        delete[] static_cast<char*>(Archive);
    }
    Archive = 0;
    ArchiveHeader = 0;
    ModelHeaders = 0;
    Data = 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", attachArchive__11cMdfArchivePv);
#ifdef SKIP_ASM
void cMdfArchive::attachArchive(void* ArchivePointer)
{
    Archive = ArchivePointer;
    linkArchive(static_cast<tMdfArchive*>(ArchivePointer));
}
#endif

INCLUDE_ASM("animation/mdfarchive", attachConstArchive__11cMdfArchivePCv);
#ifdef SKIP_ASM
// Links an archive the caller keeps owning: purge() will not free it.
void cMdfArchive::attachConstArchive(const void* archive)
{
    Archive = 0;
    linkArchive(static_cast<const tMdfArchive*>(archive));
}
#endif

INCLUDE_ASM("animation/mdfarchive", loadArchive__11cMdfArchivePCci);
#ifdef SKIP_ASM
void cMdfArchive::loadArchive(const char* name, int memFlags)
{
    char* archive = FILE_loadpack(name, memFlags);
    Archive = archive;
    linkArchive(reinterpret_cast<const tMdfArchive*>(archive));
}
#endif

INCLUDE_ASM("animation/mdfarchive", linkArchive__11cMdfArchivePC11tMdfArchive);
#ifdef SKIP_ASM
void cMdfArchive::linkArchive(const tMdfArchive* archive)
{
    ArchiveHeader = archive;
    ModelHeaders = reinterpret_cast<const tMdfModelHeader*>(reinterpret_cast<const char*>(archive) + archive->mHeaderOffset);
    Data = reinterpret_cast<const char*>(archive) + archive->mBodyOffset;
}
#endif

INCLUDE_ASM("animation/mdfarchive", getNumModelParts__C11cMdfArchive);
#ifdef SKIP_ASM
int cMdfArchive::getNumModelParts() const
{
    if (ArchiveHeader) {
        return ArchiveHeader->mNumModels;
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", findModelPart__C11cMdfArchivePCc);
#ifdef SKIP_ASM
bool cMdfArchive::findModelPart(const char* name) const
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        if (strcasecmp(name, ModelHeaders[i].mName) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("animation/mdfarchive", getModelPartPtr__C11cMdfArchivePCc);
#ifdef SKIP_ASM
// The model's header in the archive itself (case ignored), or 0.
const tMdfModelHeader* cMdfArchive::getModelPartPtr(const char* name) const
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        if (strcasecmp(name, ModelHeaders[i].mName) == 0) {
            return &ModelHeaders[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", getModelPart__C11cMdfArchivePCc);
#ifdef SKIP_ASM
// A new copy of the model with the given name (case ignored), or 0.
tMdfModelHeader* cMdfArchive::getModelPart(const char* modelName) const
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        if (strcasecmp(modelName, ModelHeaders[i].mName) == 0) {
            return getModelPartByIndex(i);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/mdfarchive", getModelPartPtrByIndex__C11cMdfArchivei);
#ifdef SKIP_ASM
const tMdfModelHeader* cMdfArchive::getModelPartPtrByIndex(int index) const
{
    return &ModelHeaders[index];
}
#endif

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

