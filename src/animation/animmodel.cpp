#include "common.h"
#include "animation/animmodel.h"
#include "animation/mdfarchive.h"
#include "ai/rideranim.h"
#include "render/graphicsman.h"
#include "bx/replayframe.h"
#include "bx/memman.h"
#include "realmem.h"
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3DF0[] = "morph";
#endif

INCLUDE_ASM("animation/animmodel", __10cAnimModel);
#ifdef SKIP_ASM
cAnimModel::cAnimModel()
{
    ScaleVect = t4Vector(1.0f, 1.0f, 1.0f, 1.0f);
    InvDefaultMatrices = 0;
    SkelMatrices = 0;
    SkelMatricesScaled = 0;
    SkelPoses = 0;
    ModelRefs = 0;
    PartModelOffset = 0;
    MorphChannels = 0;
    NumModelParts = 0;
    NumTextureRefs = 0;
    TextureRefs = 0;
    BoneOffset = 0;
    BoneQuaternion = 0;
    BoneChannelOffset = 0;
    for (int i = 3; i >= 0; i--) {
        MatrixTable[i].Table = 0;
    }
}
#endif

INCLUDE_ASM("animation/animmodel", _$_10cAnimModel);
#ifdef SKIP_ASM
cAnimModel::~cAnimModel()
{
    cGraphicsMan* graphics = D_004A5B80;
    int i;
    int part;
    int variant;
    delete[] InvDefaultMatrices;
    if (ModelRefs != 0) {
        for (int lod = 0; lod < 4; lod++) {
            delete[] reinterpret_cast<char*>(MatrixTable[lod].Table);
            for (part = 0; part < NumModelParts; part++) {
                for (variant = 0; variant < MaxModelVariants; variant++) {
                    delete[] ModelRefs[part].ModelLOD[lod].Variants[variant].BlendTable.Table;
                    graphics->PurgeCharModel(ModelRefs[part].ModelLOD[lod].Variants[variant].Header);
                    delete[] ModelRefs[part].ModelLOD[lod].Variants[variant].Header;
                }
                delete[] ModelRefs[part].ModelLOD[lod].Variants;
            }
        }
    }
    if (TextureRefs != 0) {
        for (i = 0; i < NumTextureRefs; i++) {
            if (TextureRefs[i].TextureID >= 0) {
                graphics->RemoveTexture(TextureRefs[i].TextureID);
            }
        }
    }
    delete[] SkelMatrices;
    delete[] SkelMatricesScaled;
    delete[] SkelPoses;
    delete[] ModelRefs;
    delete[] PartModelOffset;
    delete[] MorphChannels;
    delete[] TextureRefs;
    delete[] BoneOffset;
    delete[] static_cast<char*>(BoneQuaternion);
    delete[] BoneChannelOffset;
}
#endif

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
#ifdef SKIP_ASM
// Adds a part's model as one variant of one level of detail, making the part first if it's new.
void cAnimModel::addModelPartLOD(int lod, tMdfModelHeader* header, int variant)
{
    char* data = reinterpret_cast<char*>(header + 1);
    for (int i = 0; i < NumModelParts; i++) {
        if (ModelRefs[i].PartID == header->mPartId) {
            ModelRefs[i].ModelLOD[lod].IsEnabled = 1;
            ModelRefs[i].ModelLOD[lod].Variants[variant].Header = header;
            ModelRefs[i].ModelLOD[lod].Variants[variant].Data = data;
            return;
        }
    }
    for (int j = 0; j < 4; j++) {
        ModelRefs[NumModelParts].ModelLOD[j].Variants =
            new ("ModelVariant", 0, 0) tModelPartVariant[MaxModelVariants];
        MEM_fill(ModelRefs[NumModelParts].ModelLOD[j].Variants, 0, MaxModelVariants * sizeof(tModelPartVariant));
    }
    ModelRefs[NumModelParts].PartID = header->mPartId;
    ModelRefs[NumModelParts].ModelLOD[lod].IsEnabled = 1;
    ModelRefs[NumModelParts].ModelLOD[lod].Variants[variant].Header = header;
    ModelRefs[NumModelParts].ModelLOD[lod].Variants[variant].Data = data;
    ModelRefs[NumModelParts].Bones = reinterpret_cast<tMdfBone*>(data + header->mOffsetBones);
    ModelRefs[NumModelParts].Unknown40 = data + header->mOffsetVerts;
    ModelRefs[NumModelParts].HotSpots = reinterpret_cast<tUnknownHotSpot*>(data + header->mOffsetHotSpots);
    ModelRefs[NumModelParts].NumBones = header->mNumBones;
    ModelRefs[NumModelParts].NumHotSpots = header->Unknown4E;
    ModelRefs[NumModelParts].NumMorphTargs = header->Unknown50;
    ModelRefs[NumModelParts].Variant = variant;
    NumModelParts++;
}
#endif

INCLUDE_ASM("animation/animmodel", addTextureFile__10cAnimModelPCv);
#ifdef SKIP_ASM
void cAnimModel::addTextureFile(const void* pFile)
{
    TextureFiles[NumTextureFiles++] = pFile;
}
#endif

INCLUDE_ASM("animation/animmodel", func_0030DB90__FPCvT0);
#ifdef SKIP_ASM
// Orders two records by their first word (a sort callback).
int func_0030DB90(const void* a, const void* b)
{
    return *static_cast<const int*>(a) - *static_cast<const int*>(b);
}
#endif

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

INCLUDE_ASM("animation/animmodel", func_0030E9E0__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::func_0030E9E0(int partID, int lod)
{
    int index;
    if (partID > MaxPartID || PartModelOffset == 0 || (index = PartModelOffset[partID]) < 0) {
        return;
    }
    tModelPartRef* ref = &ModelRefs[index];
    AllEnabledPartsMask |= ref->PartMask;
    if (lod < 0) {
        for (int i = 0; i < 4; i++) {
            ref->ModelLOD[i].IsEnabled = 1;
        }
        return;
    }
    ref->ModelLOD[lod].IsEnabled = 1;
}
#endif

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

INCLUDE_ASM("animation/animmodel", func_0030EB60__10cAnimModel);
#ifdef SKIP_ASM
void cAnimModel::func_0030EB60()
{
    for (int i = 0; i < NumModelParts; i++) {
        for (int j = 0; j < 4; j++) {
            ModelRefs[i].ModelLOD[j].IsEnabled = 0;
        }
    }
    AllEnabledPartsMask = 0;
}
#endif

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

INCLUDE_ASM("animation/animmodel", setModelPartVariant__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::setModelPartVariant(int partID, int variant)
{
    int index;
    if (partID > MaxPartID || PartModelOffset == 0 || (index = PartModelOffset[partID]) < 0) {
        return;
    }
    tModelPartRef* ref = &ModelRefs[index];
    ref->Variant = variant;
    AllEnabledPartsMask |= ref->PartMask;
    for (int i = 0; i < 4; i++) {
        ref->ModelLOD[i].IsEnabled = 1;
    }
}
#endif

INCLUDE_ASM("animation/animmodel", addAnimMinPart__10cAnimModeli);
#ifdef SKIP_ASM
void cAnimModel::addAnimMinPart(int partID)
{
    tModelPartRef* ref = &ModelRefs[PartModelOffset[partID]];
    AnimMinPartsMask |= ref->PartMask;
}
#endif

INCLUDE_ASM("animation/animmodel", getFrameRoot__10cAnimModelRC15tAnimBlendFramei);

INCLUDE_ASM("animation/animmodel", blend__10cAnimModeliPC15tAnimBlendFrameb);

INCLUDE_ASM("animation/animmodel", transform__10cAnimModeliPC5tPose);
#ifdef SKIP_ASM
// Retail scales straight into SkelMatricesScaled[bone] with no temporary, which only the out-parameter
// scale() gives (a returned t4Matrix is always copied: 59.82%, or 80.32% with a placement new).
void cAnimModel::transform(int bone, const tPose* pose)
{
    pose->matrix(SkelMatrices[bone]);
    SkelMatrices[bone].scale(ScaleVect, SkelMatricesScaled[bone]);
}
#endif

INCLUDE_ASM("animation/animmodel", transform__10cAnimModelPC5tPose);
#ifdef SKIP_ASM
// Builds every part's bone poses from its parent's: a part's root bones take the next of the given poses.
void cAnimModel::transform(const tPose* poses)
{
    for (int part = 0; part < NumModelParts; part++) {
        tMdfBone* bones = ModelRefs[part].Bones;
        for (int i = 0; i < ModelRefs[part].NumBones; i++) {
            int bone = i + ModelRefs[part].PartBoneOffset;
            tMdfBone* boneInfo = &bones[i];
            const tPose* parent;
            short parentId = boneInfo->mParentId;
            if (parentId < 0) {
                parent = poses++;
            } else {
                parent = &SkelPoses[parentId];
            }
            tPose local;
            local.P = getBoneOffset(bone);
            local.Q = static_cast<t4Vector*>(BoneQuaternion)[bone];
            SkelPoses[bone] = *parent * local;
        }
    }
}
#endif

INCLUDE_ASM("animation/animmodel", buildSkelMatrices__10cAnimModel);
#ifdef SKIP_ASM
void cAnimModel::buildSkelMatrices()
{
    for (int bone = 0; bone < TotalBones; bone++) {
        transform(bone, &SkelPoses[bone]);
    }
}
#endif

INCLUDE_ASM("animation/animmodel", transformHotSpot__10cAnimModelii);
#ifdef SKIP_ASM
t4Vector cAnimModel::transformHotSpot(int partID, int hotSpot)
{
    for (int i = 0; i < NumModelParts; i++) {
        if (ModelRefs[i].PartID == partID) {
            return SkelMatricesScaled[ModelRefs[i].HotSpots[hotSpot].mBone + ModelRefs[i].PartBoneOffset] *
                   t4Vector(ModelRefs[i].HotSpots[hotSpot].mPos, 1.0f);
        }
    }
    return t4Vector::Origin;
}
#endif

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
#ifdef SKIP_ASM
// Draws every enabled part at one level of detail. Part 2 takes unknown2, the others unknown3.
void cAnimModel::render(int lod, bool unknown2, bool unknown3)
{
    cGraphicsMan* graphics = D_004A5B80;
    static t4Matrix sMatrices[64];
    for (int bone = 0; bone < TotalBones; bone++) {
        t4Matrix* scaled = SkelMatricesScaled;
        sMatrices[bone] = InvDefaultMatrices[bone] * scaled[bone];
    }
    if (AllowVariance) {
        for (int i = 0; i < NumModelParts; i++) {
            if (ModelRefs[i].ModelLOD[lod].IsEnabled) {
                tModelPartVariant* variant = &ModelRefs[i].ModelLOD[lod].Variants[ModelRefs[i].Variant];
                if (variant->Header) {
                    graphics->GenerateBlendedMatrices(sMatrices, 0, variant->BlendTable.Table,
                                                      variant->BlendTable.NumEntries, 0);
                    graphics->DrawCharModel(variant->Header, variant->Data, ScaleVect.y,
                                            ModelRefs[i].PartID == 2 ? unknown2 : unknown3, 0);
                }
            }
        }
    } else {
        graphics->GenerateBlendedMatrices(sMatrices, 0, MatrixTable[lod].Table, MatrixTable[lod].NumEntries, 0);
        for (int i = 0; i < NumModelParts; i++) {
            if (ModelRefs[i].ModelLOD[lod].IsEnabled) {
                tModelPartVariant* variant = ModelRefs[i].ModelLOD[lod].Variants;
                if (variant->Header) {
                    graphics->DrawCharModel(variant->Header, variant->Data, ScaleVect.y,
                                            ModelRefs[i].PartID == 2 ? unknown2 : unknown3, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/animmodel", rendershadow__10cAnimModeliRC5tARGBT2);
#ifdef SKIP_ASM
// render's shadow twin: unscaled skeleton matrices and the shadow draw. Parts 1 and 2 take shade12, the others
// shade (the shadow colours; cRider::RenderShadow passes them).
void cAnimModel::rendershadow(int lod, const tARGB& shade12, const tARGB& shade)
{
    static t4Matrix sMatrices[64];
    cGraphicsMan* graphics = D_004A5B80;
    for (int bone = 0; bone < TotalBones; bone++) {
        t4Matrix* skel = SkelMatrices;
        sMatrices[bone] = InvDefaultMatrices[bone] * skel[bone];
    }
    if (AllowVariance) {
        for (int i = 0; i < NumModelParts; i++) {
            if (ModelRefs[i].ModelLOD[lod].IsEnabled) {
                tModelPartVariant* variant = &ModelRefs[i].ModelLOD[lod].Variants[ModelRefs[i].Variant];
                if (variant->Header) {
                    graphics->GenerateBlendedMatrices(sMatrices, 0, variant->BlendTable.Table,
                                                      variant->BlendTable.NumEntries, 0);
                    bool useShade12 = ModelRefs[i].PartID == 1 || ModelRefs[i].PartID == 2;
                    graphics->DrawCharShadowModel(variant->Header, variant->Data, useShade12 ? shade12 : shade);
                }
            }
        }
    } else {
        graphics->GenerateBlendedMatrices(sMatrices, 0, MatrixTable[lod].Table, MatrixTable[lod].NumEntries, 0);
        for (int i = 0; i < NumModelParts; i++) {
            if (ModelRefs[i].ModelLOD[lod].IsEnabled) {
                tModelPartVariant* variant = ModelRefs[i].ModelLOD[lod].Variants;
                if (variant->Header) {
                    bool useShade12 = ModelRefs[i].PartID == 1 || ModelRefs[i].PartID == 2;
                    graphics->DrawCharShadowModel(variant->Header, variant->Data, useShade12 ? shade12 : shade);
                }
            }
        }
    }
}
#endif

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
        if (part->PartMorphIndex >= 0 && strncmp(token, "morph", length) == 0) {
            mask |= 1UL << (part->PartMorphIndex + TotalBones);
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
#ifdef SKIP_ASM
void cAnimModel::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(SkelPoses), TotalBones * sizeof(tPose));
}
#endif

INCLUDE_ASM("animation/animmodel", readFromReplayFrame__10cAnimModelP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimModel::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(SkelPoses), TotalBones * sizeof(tPose));
}
#endif
