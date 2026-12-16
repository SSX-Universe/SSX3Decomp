#include "common.h"
#include "animation/animmodel.h"
#include "animation/mdfarchive.h"
#include "animation/animdatabase.h"
#include "animation/animsequencer.h"
#include "ai/rideranim.h"
#include "render/graphicsman.h"
#include "bx/replayframe.h"
#include "bx/memman.h"
#include "realmem.h"
#include <string.h>
#include <stdlib.h>
#include "shape.h"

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
    cGraphicsMan* graphics = GrMan;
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
    ModelRefs[NumModelParts].HotSpots = reinterpret_cast<tMdfHotSpot*>(data + header->mOffsetHotSpots);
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

INCLUDE_ASM("animation/animmodel", compareInts__FPCvT0);
#ifdef SKIP_ASM
// Orders two records by their first word (a sort callback).
int compareInts(const void* a, const void* b)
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
#ifdef SKIP_ASM
// Finishes the model once its parts are added: trims ModelRefs to the parts in use and sorts them by part ID, lays
// the parts' bones and morph targets out one after another, allocates the skeleton arrays, resolves each level of
// detail's blended matrices (one table per variant when allowVariance is set, else one per level of detail),
// builds the inverse rest matrices and takes a copy of the graphics manager's texture references. From the PSP
// cAnimModel::compile(bool); retail does the pose and matrix math inline on VU0.
// 99.62% with register and spill differences. See docs/problematic_functions.md.
void cAnimModel::compile(bool allowVariance)
{
    char name[16];
    tMdfBlendedMatrix table[1024];
    int numMatrices;

    AllowVariance = allowVariance;
    if (NumModelParts < MaxModelParts) {
        tModelPartRef* old = ModelRefs;
        ModelRefs = new ("ModelRefs", 0, 0) tModelPartRef[NumModelParts];
        for (int i = 0; i < NumModelParts; i++) {
            ModelRefs[i] = old[i];
        }
        MaxModelParts = NumModelParts;
        if (old) {
            delete[] old;
        }
    }

    int numBones = 0;
    qsort(ModelRefs, NumModelParts, sizeof(tModelPartRef), compareInts);
    int numMorphs = 0;
    MaxPartID = ModelRefs[NumModelParts - 1].PartID;
    int* partBoneOffset = new ("PartBoneOffset", 0x100, 0) int[MaxPartID + 1];
    MEM_fill(partBoneOffset, 0xFFFFFFFF, (MaxPartID + 1) * sizeof(int));
    PartModelOffset = new ("PartModelOffset", 0, 0) int[MaxPartID + 1];
    MEM_fill(PartModelOffset, 0xFFFFFFFF, (MaxPartID + 1) * sizeof(int));

    int morphIndex = 0;
    for (int i = 0; i < NumModelParts; i++) {
        int count = ModelRefs[i].NumBones;
        ModelRefs[i].PartMask = ((~0UL << (64 - count - numBones)) >> (64 - count)) << numBones;
        ModelRefs[i].PartBoneOffset = numBones;
        ModelRefs[i].PartMorphOffset = numMorphs;
        partBoneOffset[ModelRefs[i].PartID] = numBones;
        numBones += count;
        PartModelOffset[ModelRefs[i].PartID] = i;
        numMorphs += ModelRefs[i].NumMorphTargs;
        if (ModelRefs[i].NumMorphTargs > 0) {
            ModelRefs[i].PartMorphIndex = morphIndex++;
        } else {
            ModelRefs[i].PartMorphIndex = -1;
        }
    }

    AllEnabledPartsMask = 0;
    for (int i = 0; i < NumModelParts; i++) {
        if (ModelRefs[i].NumMorphTargs) {
            ModelRefs[i].PartMask |= 1UL << (numBones + ModelRefs[i].PartMorphIndex);
        }
        AllEnabledPartsMask |= ModelRefs[i].PartMask;
    }
    AnimMinPartsMask = 0;

    TotalBones = numBones;
    SkelMatrices = new ("SkelMatrices", 0, 0) t4Matrix[numBones];
    SkelMatricesScaled = new ("SkelMatrices", 0, 0) t4Matrix[numBones];
    SkelPoses = new ("SkelPoses", 0, 0) tPose[numBones];
    for (int bone = 0; bone < numBones; bone++) {
        SkelMatrices[bone] = t4Matrix::Identity;
        SkelMatricesScaled[bone] = t4Matrix::Identity;
        SkelPoses[bone] = tPose::Identity;
    }
    BoneOffset = new ("BoneOffset", 0, 0) t4Vector[numBones];
    BoneQuaternion = new ("BoneQuaternion", 0, 0) tQuaternion[numBones];
    BoneChannelOffset = new ("BoneChannelOffset", 0, 0) int[numBones];

    int channel = 0;
    for (int i = 0; i < NumModelParts; i++) {
        int count = ModelRefs[i].NumBones;
        tMdfBone* bones = ModelRefs[i].Bones;
        for (int j = 0; j < count; j++) {
            BoneChannelOffset[ModelRefs[i].PartBoneOffset + j] = channel;
            unsigned short mask = bones[j].mChanMask;
            if (mask & 1) {
                channel += 3;
            }
            if (mask & 2) {
                channel += 3;
            }
        }
    }
    if (numMorphs) {
        MorphChannels = new ("MorphChannels", 0, 0) float[numMorphs];
    }

    cGraphicsMan* graphics = GrMan;
    if (NumTextureFiles > 0) {
        graphics->InitTextureFiles(NumTextureFiles, reinterpret_cast<const char**>(TextureFiles));
        if (AllowVariance) {
            for (int i = 0; i < NumTextureFiles; i++) {
                int count = INLINESHAPE_count(TextureFiles[i]);
                for (int j = 0; j < count; j++) {
                    SHAPE_name(TextureFiles[i], j, name);
                    graphics->GetTextureID(name);
                }
            }
        }
    }

    numMatrices = 0;
    for (int lod = 0; lod < 4; lod++) {
        graphics->ResetBlendedMatrixHistory();
        for (int i = 0; i < NumModelParts; i++) {
            if (AllowVariance) {
                for (int v = 0; v < MaxModelVariants; v++) {
                    tMdfModelHeader* header = ModelRefs[i].ModelLOD[lod].Variants[v].Header;
                    char* data = ModelRefs[i].ModelLOD[lod].Variants[v].Data;
                    if (header) {
                        float* weights =
                            ModelRefs[i].PartMorphIndex >= 0 ? &MorphChannels[ModelRefs[i].PartMorphOffset] : 0;
                        tModelPartVariant* variant = &ModelRefs[i].ModelLOD[lod].Variants[v];
                        graphics->ResolveCharModel(header, data, partBoneOffset, numMatrices, table, weights);
                        variant->BlendTable.NumEntries = numMatrices;
                        if (numMatrices) {
                            variant->BlendTable.Table =
                                new ("BlendedMatrixTable", 0x20000000, 0) tMdfBlendedMatrix[numMatrices];
                            MEM_copy(variant->BlendTable.Table, table, numMatrices * sizeof(tMdfBlendedMatrix));
                            numMatrices = 0;
                        }
                    }
                }
            } else {
                tMdfModelHeader* header = ModelRefs[i].ModelLOD[lod].Variants->Header;
                char* data = ModelRefs[i].ModelLOD[lod].Variants->Data;
                if (header) {
                    float* weights =
                        ModelRefs[i].PartMorphIndex >= 0 ? &MorphChannels[ModelRefs[i].PartMorphOffset] : 0;
                    graphics->ResolveCharModel(header, data, partBoneOffset, numMatrices, table, weights);
                }
            }
        }
        if (!AllowVariance) {
            MatrixTable[lod].NumEntries = numMatrices;
            if (numMatrices) {
                MatrixTable[lod].Table = new ("BlendedMatrixTable", 0x20000000, 0) tMdfBlendedMatrix[numMatrices];
                MEM_copy(MatrixTable[lod].Table, table, numMatrices * sizeof(tMdfBlendedMatrix));
                numMatrices = 0;
            }
        }
        graphics->ResetBlendedMatrixHistory();
    }
    if (partBoneOffset) {
        delete[] partBoneOffset;
    }

    InvDefaultMatrices = new ("InvDefaultMats", 0, 0) t4Matrix[numBones];
    for (int i = 0; i < NumModelParts; i++) {
        tMdfBone* bones = ModelRefs[i].Bones;
        for (int j = 0; j < ModelRefs[i].NumBones; j++) {
            tPose pose(as4Vector(bones[j].mOffset), asQuaternion(bones[j].mQuaternion));
            t4Matrix rest;
            pose.matrix(rest);
            if (bones[j].mParentId >= 0) {
                int index = ModelRefs[i].PartBoneOffset + j;
                t4Matrix m = rest * InvDefaultMatrices[bones[j].mParentId];
                InvDefaultMatrices[index] = m;
            } else {
                InvDefaultMatrices[ModelRefs[i].PartBoneOffset + j] = rest;
            }
        }
    }
    for (int b = 0; b < numBones; b++) {
        InvDefaultMatrices[b].transposeInverse();
    }

    for (int lod = 0; lod < 4; lod++) {
        for (int i = 0; i < NumModelParts; i++) {
            if (AllowVariance) {
                for (int v = 0; v < MaxModelVariants; v++) {
                    if (ModelRefs[i].ModelLOD[lod].Variants[v].Header) {
                        graphics->InitCharModelPart(ModelRefs[i].ModelLOD[lod].Variants[v].Header,
                                                    ModelRefs[i].ModelLOD[lod].Variants[v].BlendTable.NumEntries,
                                                    ModelRefs[i].ModelLOD[lod].Variants[v].BlendTable.Table, 0);
                    }
                }
            } else {
                tModelPartVariant* variant = ModelRefs[i].ModelLOD[lod].Variants;
                if (variant->Header) {
                    graphics->InitCharModelPart(variant->Header, MatrixTable[lod].NumEntries, MatrixTable[lod].Table,
                                                0);
                }
            }
        }
    }

    if (!AllowVariance) {
        NumTextureRefs = graphics->GetNumTexRefs();
        TextureRefs = new ("TextureRefs", 0, 0) tTextureRef[NumTextureRefs];
        for (int i = 0; i < NumTextureRefs; i++) {
            TextureRefs[i] = *graphics->GetTexRef(i);
        }
    }
}
#endif

INCLUDE_ASM("animation/animmodel", enablePart__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::enablePart(int partID, int lod)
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

INCLUDE_ASM("animation/animmodel", disablePart__10cAnimModelii);
#ifdef SKIP_ASM
void cAnimModel::disablePart(int partID, int lod)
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

INCLUDE_ASM("animation/animmodel", disableAllParts__10cAnimModel);
#ifdef SKIP_ASM
void cAnimModel::disableAllParts()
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

// Unpacks a rotation stored as three floats (the PSP's DecodeQuat, out of line there). EA hand-written VU0 and MMI
// code: each of x, y and z is rounded to an int whose low bit picks the component's sign and whose second bit picks
// which component the remaining fraction belongs to; the block leaves a scale vector in a and the square-rooted
// components in b, and the quaternion is built from them. No "memory" clobber: retail schedules later frame reads
// across the block.
static inline void DecodeQuat(tQuaternion* q, const float* data)
{
    t4Vector v(data[0], data[1], data[2], 0.0f);
    t4Vector a;
    t4Vector b;
    asm(
        "lqc2 $vf3, %2\n"
        "vaddw.xyz $vf4, $vf0, $vf0w\n"
        "vabs.xyz $vf6, $vf3\n"
        "vftoi0.xyzw $vf8, $vf3\n"
        "vadd.xyz $vf7, $vf3, $vf6\n"
        "qmfc2.ni $4, $vf8\n"
        "vftoi0.xyz $vf6, $vf4\n"
        "qmfc2.ni $5, $vf7\n"
        "pceqw $5, $5, $0\n"
        "paddw $4, $4, $5\n"
        "psraw $5, $4, 1\n"
        "qmtc2.ni $5, $vf7\n"
        "qmfc2.ni $2, $vf6\n"
        "paddw $2, $2, $4\n"
        "vitof0.xyzw $vf7, $vf7\n"
        "psllw $4, $4, 15\n"
        "psllw $4, $4, 15\n"
        "pceqw $5, $4, $0\n"
        "vsuba.xyz ACC, $vf3, $vf7\n"
        "vmsubw.xyz $vf3, $vf7, $vf0w\n"
        "pcgtw $4, $4, $0\n"
        "por $4, $4, $5\n"
        "vsubaw.xyz ACC, $vf3, $vf0w\n"
        "vmsubw.xyz $vf5, $vf4, $vf0w\n"
        "psllw $2, $2, 15\n"
        "psllw $2, $2, 15\n"
        "vmul.xyz $vf5, $vf5, $vf3\n"
        "vsub.xyz $vf9, $vf0, $vf5\n"
        "vmula.xyz ACC, $vf9, $vf5\n"
        "vmaddw.xyz $vf10, $vf4, $vf0w\n"
        "qmfc2.ni $5, $vf9\n"
        "pand $5, $5, $4\n"
        "qmfc2.ni $3, $vf5\n"
        "pnor $4, $4, $0\n"
        "pand $4, $4, $3\n"
        "por $5, $5, $4\n"
        "sq $5, %0\n"
        "sqc2 $vf10, %1\n"
        "lwc1 $f0, %1\n"
        "sqrt.s $f0, $f0\n"
        "swc1 $f0, %1\n"
        "lwc1 $f0, 4+%1\n"
        "sqrt.s $f0, $f0\n"
        "swc1 $f0, 4+%1\n"
        "lwc1 $f0, 8+%1\n"
        "sqrt.s $f0, $f0\n"
        "swc1 $f0, 8+%1\n"
        "lqc2 $vf3, %1\n"
        "pceqw $5, $2, $0\n"
        "pcgtw $2, $2, $0\n"
        "por $2, $2, $5\n"
        "vsub.xyz $vf4, $vf0, $vf3\n"
        "qmfc2.ni $5, $vf3\n"
        "pand $5, $5, $2\n"
        "pnor $2, $2, $0\n"
        "qmfc2.ni $3, $vf4\n"
        "pand $2, $2, $3\n"
        "por $5, $5, $2\n"
        "sq $5, %1"
        : "=m"(a), "=m"(b)
        : "m"(v)
        : "$2", "$3", "$4", "$5", "$f0");
    float ax = a.x;
    float ab = ax * a.y;
    float qw = ab * a.z;
    float qy = ab * b.z;
    float qz = ax * b.y;
    q->x = b.x;
    q->y = qy;
    q->z = qz;
    q->w = qw;
}

// One component of a rotation for the mirrored skeleton: index 0-3 picks x, y, z or w, 4-7 the same negated. Written
// out in place (an inline function's parameter copies change which address the loop pass hoists).
#define FLIP_QUAT_COMPONENT(q, index) ((index) < 4 ? (q)[index] : -(q)[(index) - 4])

INCLUDE_ASM("animation/animmodel", getFrameRoot__10cAnimModelRC15tAnimBlendFramei);
#ifdef SKIP_ASM
// 99.90%: same code; only the copy of the three rotation floats into DecodeQuat's input differs (retail loads and
// stores them in y, z, x order). See docs/problematic_functions.md.
// Finds the part in the frame's animation, reads its root position and rotation channels, mirrors them for a
// flipped frame and, for a part with no parent, places them in the frame's orientation offset.
tPose cAnimModel::getFrameRoot(const tAnimBlendFrame& frame, int part)
{
    const tAnimSourceFrame& sf = frame.SourceFrame;
    tAnimID first = sf.AnimID;
    int numParts = cAnimDataBase::TheAnimDataBase->DataSources[first.SourceID]->Anims[first.AnimID].mNumParts;
    for (int i = 0; i < numParts; i++) {
        tAnimID id = sf.AnimID;
        cAdfDataSource* source = cAnimDataBase::TheAnimDataBase->DataSources[id.SourceID];
        const tAdfAnimHeader* anim = &source->Anims[id.AnimID];
        if (source->Chunks[anim->mAnimChunkIndex + i * anim->mNumChunksPerPart].mPartID != part) {
            continue;
        }
        tModelPartRef* ref = &ModelRefs[PartModelOffset[part]];
        int boneOffset = ref->PartBoneOffset;
        tMdfBone* bone = ref->Bones;
        int chan;
        if (frame.IsFlipped) {
            chan = BoneChannelOffset[bone->mFlipSourceChanID + boneOffset];
        } else {
            chan = BoneChannelOffset[boneOffset];
        }
        chan -= BoneChannelOffset[boneOffset];

        tPose pose;
        float pos[3];
        cAnimDataBase::TheAnimDataBase->DataSources[sf.AnimID.SourceID]->getFramePartData(
            pos, &sf, i, chan, 3);
        pose.P = t4Vector(pos[0], pos[1], pos[2], 1.0f);
        if (frame.IsFlipped) {
            const float* scale = bone->mFlipOffsetScale;
            pose.P = t4Vector(pose.P.x * scale[0], pose.P.y * scale[1], pose.P.z * scale[2], pose.P.w * scale[3]);
        }
        if (bone->mParentPartId == -1) {
            pose.P = frame.OrientationOffset.xform(pose.P);
        }

        float rot[3];
        cAnimDataBase::TheAnimDataBase->DataSources[sf.AnimID.SourceID]->getFramePartData(
            rot, &sf, i, chan + 3, 3);
        DecodeQuat(static_cast<tQuaternion*>(&pose.Q), rot);
        if (frame.IsFlipped) {
            pose.Q = tQuaternion(FLIP_QUAT_COMPONENT(pose.Q, bone->mFlipQuat[3]),
                                 FLIP_QUAT_COMPONENT(pose.Q, bone->mFlipQuat[0]),
                                 FLIP_QUAT_COMPONENT(pose.Q, bone->mFlipQuat[1]),
                                 FLIP_QUAT_COMPONENT(pose.Q, bone->mFlipQuat[2]));
        }
        if (bone->mParentPartId == -1) {
            pose.Q = static_cast<const tquat&>(frame.OrientationOffset.Q) * pose.Q;
        }
        return pose;
    }
    return tPose::Identity;
}
#endif

// Moves offset toward target by t (the PSP's OffsetBlend; EA hand-written VU0 code, inline on the PS2).
static inline void OffsetBlend(t4Vector& offset, const t4Vector& target, float t)
{
    asm("lqc2 $vf4, %1\n"
        "qmtc2.ni %2, $vf3\n"
        "lqc2 $vf5, %3\n"
        "vmulaw.xyzw ACC, $vf4, $vf0w\n"
        "vmsubax.xyzw ACC, $vf4, $vf3x\n"
        "vmaddx.xyzw $vf4, $vf5, $vf3x\n"
        "sqc2 $vf4, %0"
        : "=m"(offset)
        : "m"(offset), "r"(t), "m"(target));
}

// Turns rotation toward target by t (the PSP's QuaternionBlend; EA hand-written VU0 and MMI code, inline on the
// PS2): target is negated when the two point apart, then the linear blend is normalised. The block reuses the
// register holding t.
static inline void QuaternionBlend(tQuaternion& rotation, const tQuaternion& target, float t)
{
    asm("lqc2 $vf4, %1\n"
        "qmtc2.ni %2, $vf3\n"
        "lqc2 $vf5, %3\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf7, $vf4, $vf5\n"
        "vadday.x ACC, $vf7, $vf7y\n"
        "vmaddaz.x ACC, $vf6, $vf7z\n"
        "vmaddw.x $vf7, $vf6, $vf7w\n"
        "qmfc2.ni %2, $vf7\n"
        "lui $3, 0x8000\n"
        "and $3, $3, %2\n"
        "pextlw $3, $3, $3\n"
        "pextlw $3, $3, $3\n"
        "qmfc2.ni %2, $vf5\n"
        "pxor %2, %2, $3\n"
        "qmtc2.ni %2, $vf5\n"
        "vmulaw.xyzw ACC, $vf4, $vf0w\n"
        "vmsubax.xyzw ACC, $vf4, $vf3x\n"
        "vmaddx.xyzw $vf3, $vf5, $vf3x\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vrsqrt Q, $vf0w, $vf4x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf3, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(rotation)
        : "m"(rotation), "r"(t), "m"(target)
        : "$3");
}

// The bones and morph targets that the frames so far blend the same way (no source name; a local of
// cAnimModel::blend). Size 0x110.
struct tChanMask {
    /* 0x000 */ unsigned long Mask; // 64-bit
    /* 0x008 */ float Weights[64]; // each frame's share
    /* 0x108 */ float Total; // the weight given at higher priorities
    /* 0x10C */ float Pending; // the weight of the current priority so far
};

INCLUDE_ASM("animation/animmodel", blend__10cAnimModeliPC15tAnimBlendFrameb);
#ifdef SKIP_ASM
// 96.32%: same logic and calls; register allocation differs (retail spills the priority and keeps loop counters in
// caller-saved registers around the calls; see docs/problematic_functions.md).
// Splits the bones into levels that the frames cover alike and gives each frame its share in each level (a lower
// priority only gets what the higher ones left), then reads every frame's channels and blends them into the bone
// offsets, rotations and morph weights. Bones no frame set go back to their rest pose.
void cAnimModel::blend(int numFrames, const tAnimBlendFrame* frames, bool minimalOnly)
{
    cAnimDataBase* db = cAnimDataBase::TheAnimDataBase;
    t4Vector offset;
    tQuaternion rotation;
    float morphs[128];
    float flipMorphs[128];
    float channels[128];
    int rotationSet[64];
    int offsetSet[64];
    int morphSet[8];
    tChanMask levels[64];

    MEM_fill(rotationSet, 0, sizeof(rotationSet));
    int numLevels = 1;
    MEM_fill(offsetSet, 0, sizeof(offsetSet));
    MEM_fill(morphSet, 0, sizeof(morphSet));
    levels[0].Mask = ~0UL;
    levels[0].Total = 0.0f;
    levels[0].Pending = 0.0f;
    int priority = frames[0].Priority;
    for (int f = 0; f < numFrames; f++) {
        const tAnimBlendFrame& frame = frames[f];
        if (frame.Weight < 0.03f) {
            for (int l = 0; l < numLevels; l++) {
                levels[l].Weights[f] = 0.0f;
            }
            continue;
        }
        if (frame.Priority < priority) {
            for (int l = 0; l < numLevels; l++) {
                levels[l].Total += (1.0f - levels[l].Total) * levels[l].Pending;
                if (levels[l].Total > 1.0f) {
                    levels[l].Total = 1.0f;
                }
                levels[l].Pending = 0.0f;
            }
            priority = frame.Priority;
        }

        unsigned long mask = 0;
        const tAnimSourceFrame& sf = frame.SourceFrame;
        tAnimID id = sf.AnimID;
        cAdfDataSource* source = db->DataSources[id.SourceID];
        const tAdfAnimHeader* anim = &source->Anims[id.AnimID];
        int numParts = anim->mNumParts;
        for (int p = 0; p < numParts; p++) {
            int partID = source->Chunks[anim->mAnimChunkIndex + p * anim->mNumChunksPerPart].mPartID;
            if (partID > MaxPartID) {
                continue;
            }
            int ref = PartModelOffset[partID];
            if (ref >= 0) {
                mask |= ModelRefs[ref].PartMask;
            }
        }
        mask &= AllEnabledPartsMask;
        mask &= frame.Mask;
        if (minimalOnly) {
            mask &= AnimMinPartsMask;
        }

        int count = numLevels;
        for (int l = 0; l < count; l++) {
            unsigned long in = levels[l].Mask & mask;
            unsigned long out = levels[l].Mask & ~mask;
            if (in == 0) {
                levels[l].Mask = out;
                levels[l].Weights[f] = 0.0f;
                continue;
            }
            if (out != 0) {
                levels[numLevels].Mask = out;
                levels[numLevels].Total = levels[l].Total;
                levels[numLevels].Pending = levels[l].Pending;
                levels[numLevels].Weights[f] = 0.0f;
                if (f != 0) {
                    MEM_copy(levels[numLevels].Weights, levels[l].Weights, f * sizeof(float));
                }
                numLevels++;
            }
            levels[l].Mask = in;
            levels[l].Pending += frame.Weight;
            float weight = (1.0f - levels[l].Total) * frame.Weight / levels[l].Pending;
            if (weight < 0.03f) {
                weight = 0.0f;
            } else if (weight >= 0.97f) {
                weight = 1.0f;
            }
            levels[l].Weights[f] = weight;
        }
    }

    for (int l = 0; l < numLevels; l++) {
        for (int f = 0; f < numFrames; f++) {
            float w = levels[l].Weights[f];
            if (w == 0.0f) {
                continue;
            }
            const tAnimBlendFrame& frame = frames[f];
            const tAnimSourceFrame& sf = frame.SourceFrame;
            tAnimID id = sf.AnimID;
            int numParts = db->DataSources[id.SourceID]->Anims[id.AnimID].mNumParts;
            for (int p = 0; p < numParts; p++) {
                id = sf.AnimID;
                cAdfDataSource* source = db->DataSources[id.SourceID];
                const tAdfAnimHeader* anim = &source->Anims[id.AnimID];
                int partID = source->Chunks[anim->mAnimChunkIndex + p * anim->mNumChunksPerPart].mPartID;
                if (partID > MaxPartID) {
                    continue;
                }
                int refIndex = PartModelOffset[partID];
                if (refIndex < 0) {
                    continue;
                }
                tModelPartRef* ref = &ModelRefs[refIndex];
                unsigned long levelMask = levels[l].Mask;
                if ((ref->PartMask & levelMask) == 0) {
                    continue;
                }
                int numMorphs = ref->NumMorphTargs;
                int morphIndex = ref->PartMorphIndex;
                if (numMorphs != 0 && ((levelMask >> (TotalBones + morphIndex)) & 1)) {
                    int morphOffset = ref->PartMorphOffset;
                    float* morph;
                    if (w == 1.0f) {
                        morph = &MorphChannels[morphOffset];
                    } else {
                        morph = &morphs[morphOffset];
                    }
                    if (frame.IsFlipped) {
                        db->DataSources[sf.AnimID.SourceID]->getFramePartData(flipMorphs, &sf, p, 0, numMorphs);
                        for (int k = 0; k < numMorphs; k++) {
                            morph[k] = flipMorphs[reinterpret_cast<const int*>(ref->Unknown40)[k]];
                        }
                    } else {
                        db->DataSources[sf.AnimID.SourceID]->getFramePartData(morph, &sf, p, 0, numMorphs);
                    }
                    if (w == 1.0f) {
                        morphSet[morphIndex] = 1;
                    } else {
                        float* out = &MorphChannels[morphOffset];
                        float invW = 1.0f - w;
                        for (int k = 0; k < numMorphs; k++) {
                            out[k] = invW * out[k] + w * morph[k];
                        }
                    }
                }

                if (ref->NumBones > 0) {
                    db->DataSources[sf.AnimID.SourceID]->getFramePartData(channels, &sf, p, 0, 128);
                }
                int first = ref->PartBoneOffset;
                tMdfBone* bone = ref->Bones;
                for (int b = first; b < first + ref->NumBones; b++, bone++) {
                    if (((levels[l].Mask >> b) & 1) == 0) {
                        continue;
                    }
                    int chan;
                    if (frame.IsFlipped) {
                        chan = BoneChannelOffset[bone->mFlipSourceChanID + first];
                    } else {
                        chan = BoneChannelOffset[b];
                    }
                    chan -= BoneChannelOffset[first];
                    if (bone->mChanMask & 1) {
                        t4Vector* target = (w == 1.0f) ? &BoneOffset[b] : &offset;
                        target->x = channels[chan];
                        target->y = channels[chan + 1];
                        target->z = channels[chan + 2];
                        target->w = 1.0f;
                        chan += 3;
                        if (frame.IsFlipped) {
                            *target = target->scale(as4Vector(bone->mFlipOffsetScale));
                        }
                        if (bone->mParentPartId == -1) {
                            *target = frame.OrientationOffset.xform(*target);
                        }
                        if (w == 1.0f) {
                            offsetSet[b] = 1;
                        } else {
                            OffsetBlend(BoneOffset[b], *target, w);
                        }
                    }
                    if (bone->mChanMask & 2) {
                        tQuaternion* quats = reinterpret_cast<tQuaternion*>(BoneQuaternion);
                        tQuaternion* target = (w == 1.0f) ? &quats[b] : &rotation;
                        DecodeQuat(target, &channels[chan]);
                        if (frame.IsFlipped) {
                            *target = tQuaternion(FLIP_QUAT_COMPONENT(*target, bone->mFlipQuat[3]),
                                                  FLIP_QUAT_COMPONENT(*target, bone->mFlipQuat[0]),
                                                  FLIP_QUAT_COMPONENT(*target, bone->mFlipQuat[1]),
                                                  FLIP_QUAT_COMPONENT(*target, bone->mFlipQuat[2]));
                        }
                        if (bone->mParentPartId == -1) {
                            *target = static_cast<const tquat&>(frame.OrientationOffset.Q) * *target;
                        }
                        if (w == 1.0f) {
                            rotationSet[b] = 1;
                        } else {
                            QuaternionBlend(quats[b], *target, w);
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < NumModelParts; i++) {
        tMdfBone* bone = ModelRefs[i].Bones;
        for (int k = 0; k < ModelRefs[i].NumBones; k++, bone++) {
            int b = ModelRefs[i].PartBoneOffset + k;
            if (!offsetSet[b]) {
                BoneOffset[b] = as4Vector(bone->mOffset);
            }
            if (!rotationSet[b]) {
                reinterpret_cast<tQuaternion*>(BoneQuaternion)[b] = asQuaternion(bone->mQuaternion);
            }
        }
        if (ModelRefs[i].PartMorphIndex >= 0 && !morphSet[ModelRefs[i].PartMorphIndex]) {
            MEM_fill(&MorphChannels[ModelRefs[i].PartMorphOffset], 0, ModelRefs[i].NumMorphTargs * sizeof(float));
        }
    }
}
#endif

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
    cGraphicsMan* graphics = GrMan;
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
    cGraphicsMan* graphics = GrMan;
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
