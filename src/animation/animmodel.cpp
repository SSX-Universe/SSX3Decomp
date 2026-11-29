#include "common.h"
#include "animation/animmodel.h"
#include "bx/memman.h"
#include "realmem.h"
#include <string.h>

INCLUDE_ASM("animation/animmodel", init__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::init(int maxModelParts, int maxModelVariants)
{
    MaxModelParts = maxModelParts;
    MaxModelVariants = maxModelVariants;
    ModelRefs = new ("ModelRefs", 0, 0) tModelPartRef[MaxModelParts];
    MEM_fill(ModelRefs, 0, MaxModelParts * sizeof(tModelPartRef));
    NumModelParts = 0;
    NumTextureFiles = 0;
}
#endif

INCLUDE_ASM("animation/animmodel", addModelPartLOD__10cAnimModeliP15tMdfModelHeaderi);

INCLUDE_ASM("animation/animmodel", addTextureFile__10cAnimModelPCv);
#ifdef SKIP_ASM
void cAnimModel::addTextureFile(const void* pFile)
{
    TextureFiles[NumTextureFiles++] = pFile;
}
#endif

INCLUDE_ASM("animation/animmodel", func_0030DB90);

INCLUDE_ASM("animation/animmodel", setScale__10cAnimModelff);
#ifdef SKIP_ASM
void cAnimModel::setScale(float lengthScale, float widthScale)
{
    t4Vector scale;
    scale.x = lengthScale;
    scale.y = widthScale;
    scale.z = widthScale;
    scale.w = 1.0f;
    ScaleVect = scale;
}
#endif

INCLUDE_ASM("animation/animmodel", compile__10cAnimModelb);

INCLUDE_ASM("animation/animmodel", func_0030E9E0);

INCLUDE_ASM("animation/animmodel", func_0030EA80__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::func_0030EA80(int partID, int lod)
{
    int index;
    if (partID > MaxPartID || PartModelOffset == 0 || (index = PartModelOffset[partID]) < 0) {
        return;
    }
    tModelPartRef* ref = &ModelRefs[index];
    AllEnabledPartsMask &= ~ref->PartMask;
    if (lod < 0) {
        for (int i = 0; i < 4; i++) {
            ref->ModelLOD[i].IsEnabled = 0;
        }
        return;
    }
    ref->ModelLOD[lod].IsEnabled = 0;
    for (int i = 0; i < 4; i++) {
        if (ref->ModelLOD[i].IsEnabled) {
            AllEnabledPartsMask |= ref->PartMask;
            break;
        }
    }
}
#endif

INCLUDE_ASM("animation/animmodel", func_0030EB60);

INCLUDE_ASM("animation/animmodel", isPartEnabled__C10cAnimModelii);
#ifdef SKIP_ASM
// Whether the part is drawn at the given level of detail; parts that don't exist are never enabled.
bool cAnimModel::isPartEnabled(int partID, int lod) const
{
    int index;
    if (partID > MaxPartID || PartModelOffset == 0 || (index = PartModelOffset[partID]) < 0) {
        return false;
    }
    return ModelRefs[index].ModelLOD[lod].IsEnabled;
}
#endif

INCLUDE_ASM("animation/animmodel", func_0030EC18);

INCLUDE_ASM("animation/animmodel", addAnimMinPart__10cAnimModeli);
#ifdef SKIP_ASM
void cAnimModel::addAnimMinPart(int partID)
{
    tModelPartRef* ref = &ModelRefs[PartModelOffset[partID]];
    AnimMinPartsMask |= ref->PartMask;
}
#endif

INCLUDE_ASM("animation/animmodel", func_0030ECD8);

INCLUDE_ASM("animation/animmodel", blend__10cAnimModeliPC15tAnimBlendFrameb);

INCLUDE_ASM("animation/animmodel", func_00310120__10cAnimModeliP5tPose);

INCLUDE_ASM("animation/animmodel", transform__10cAnimModeliPC5tPose);

INCLUDE_ASM("animation/animmodel", buildSkelMatrices__10cAnimModel);
#ifdef SKIP_ASM
void cAnimModel::buildSkelMatrices()
{
    for (int bone = 0; bone < TotalBones; bone++) {
        func_00310120(bone, &SkelPoses[bone]);
    }
}
#endif

INCLUDE_ASM("animation/animmodel", func_00310458);

INCLUDE_ASM("animation/animmodel", applyOffset__10cAnimModelRC8t4Vector);
#ifdef SKIP_ASM
void cAnimModel::applyOffset(const t4Vector& offset)
{
    for (int i = 0; i < NumModelParts; i++) {
        for (int j = 0; j < ModelRefs[i].NumBones; j++) {
            int bone = j + ModelRefs[i].PartBoneOffset;
            SkelPoses[bone].P += offset;
            SkelMatrices[bone].setOffset(SkelMatrices[bone].getOffset() + offset);
            SkelMatricesScaled[bone].setOffset(SkelMatricesScaled[bone].getOffset() + offset);
        }
    }
}
#endif

INCLUDE_ASM("animation/animmodel", render__10cAnimModelibT2);

INCLUDE_ASM("animation/animmodel", func_00310948);

INCLUDE_ASM("animation/animmodel", getBoneSkelIndex__10cAnimModeliPCc);
#ifdef SKIP_ASM
// The skeleton index of the part's bone with this name, or -1.
int cAnimModel::getBoneSkelIndex(int partID, const char* boneName)
{
    tModelPartRef& part = ModelRefs[PartModelOffset[partID]];
    const tMdfBone* bones = part.Bones;
    for (int i = 0; i < part.NumBones; i++) {
        if (strcmp(bones[i].mName, boneName) == 0) {
            return part.PartBoneOffset + i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/animmodel", getGraftMask__10cAnimModeliPCc);
#ifdef SKIP_ASM
// A bit for each bone of the part named in the comma-separated list. A name that starts "morph" instead sets
// the part's morph bit, above the skeleton's bones, if the part has one.
unsigned long cAnimModel::getGraftMask(int partID, const char* names)
{
    if (partID > MaxPartID || PartModelOffset == 0 || PartModelOffset[partID] < 0) {
        return 0;
    }
    const char* token = names;
    tModelPartRef* part = &ModelRefs[PartModelOffset[partID]];
    unsigned long mask = 0;
    while (*token) {
        const char* end = token;
        while (*end && *end != ',') {
            end++;
        }
        int length = end - token;
        if (part->Unknown0C >= 0 && strncmp(token, "morph", length) == 0) {
            mask |= 1UL << (part->Unknown0C + TotalBones);
        } else {
            const tMdfBone* bones = part->Bones;
            for (int i = 0; i < part->NumBones; i++) {
                if (strncmp(bones[i].mName, token, length) == 0 && bones[i].mName[length] == 0) {
                    mask |= 1UL << (part->PartBoneOffset + i);
                    break;
                }
            }
        }
        token = end + (*end == ',');
    }
    return mask;
}
#endif

INCLUDE_RODATA("animation/animmodel", D_00489C70);

INCLUDE_RODATA("animation/animmodel", D_00489C80);

INCLUDE_RODATA("animation/animmodel", D_00489C90);

INCLUDE_RODATA("animation/animmodel", D_00489CA0);

INCLUDE_RODATA("animation/animmodel", D_00489CB0);

INCLUDE_RODATA("animation/animmodel", D_00489CC0);

INCLUDE_RODATA("animation/animmodel", D_00489CD0);

INCLUDE_RODATA("animation/animmodel", D_00489CE0);

INCLUDE_RODATA("animation/animmodel", D_00489CF0);

INCLUDE_RODATA("animation/animmodel", D_00489D08);

INCLUDE_RODATA("animation/animmodel", D_00489D18);

INCLUDE_RODATA("animation/animmodel", D_00489D30);

INCLUDE_RODATA("animation/animmodel", D_00489D40);

INCLUDE_ASM("animation/animmodel", writeToReplayFrame__10cAnimModelP14cBxReplayFrame);

INCLUDE_ASM("animation/animmodel", readFromReplayFrame__10cAnimModelP14cBxReplayFrame);
