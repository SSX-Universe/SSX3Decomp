#ifndef ANIMATION_MDFARCHIVE_H
#define ANIMATION_MDFARCHIVE_H

#include "common.h"

// "Mdf" in these names may really be "Mpf"; being checked (docs/notes/unconfirmed_file_names.md). The July 17
// assert path (animation/mdfarchive.cpp) and retail's "MdfModel %s" tag both say Mdf.

struct tMdfBlendedMatrix;

// One key of a tUnknownMdfMaterial track: an offset into the model data, made a pointer by ResolveCharModel,
// and a second offset relative to it. Size 0x8.
struct tMdfKey {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};

// Size 0x8.
struct tUnknownMdfTrack {
    /* 0x0 */ tMdfKey* Keys;
    /* 0x4 */ int NumKeys;
};

// A textured record of the model data (ResolveCharModel looks its name up as a texture). Size 0x14.
struct tUnknownMdfMaterial {
    /* 0x00 */ int Flags;       // 0x8000 for alpha names ("alph..." or "ea...")
    /* 0x04 */ int TextureId;   // an index into the name records until resolved
    /* 0x08 */ short EnvMap;    // N of an "envN" second name
    /* 0x0A */ short Alpha;     // the name record's alpha scaled by 128
    /* 0x0C */ int NumTracks;
    /* 0x10 */ tUnknownMdfTrack* Tracks;
};

// The 32-byte name record a tUnknownMdfMaterial's TextureId indexes before it is resolved.
struct tUnknownMdfTextureName {
    /* 0x00 */ char Name[16];
    /* 0x10 */ char SecondName[4];
    /* 0x14 */ float Alpha;
    /* 0x18 */ char Unknown18[8];
};

// A list of indices into the model's blended matrices, remapped to the shared ids (July 17 name, from the
// SetBlendMatrices signature; field names aren't known). Size 0x8.
struct tMpfMatrixBlock {
    /* 0x0 */ int Count;
    /* 0x4 */ int* Ids;
};

// One model's header in an MDF archive, followed in memory by its unpacked data. Size 0x60 on the PS2 (the
// PSP's tMsfModelHeader is 0x50). Only the members used by decompiled code are declared.
struct tMdfModelHeader {
    /* 0x00 */ char mName[16];
    /* 0x10 */ int mDataOffset;
    /* 0x14 */ int mDataSize;
    // The offsets below are into the data after the header. Names are the PSP tMsfModelHeader members at the
    // matching places.
    /* 0x18 */ int mOffsetBones;
    /* 0x1C */ int mOffsetHotSpots;
    /* 0x20 */ int Unknown20;   // the tUnknownMdfMaterial records
    /* 0x24 */ char Unknown24[8];
    /* 0x2C */ int mOffsetVerts;
    /* 0x30 */ int Unknown30;   // the tMpfMatrixBlock records
    /* 0x34 */ int Unknown34;   // the tMdfBlendedMatrix records
    // Set by cPS2GraphicsMan::ResolveCharModel from the offsets above.
    /* 0x38 */ tMdfBlendedMatrix* Unknown38;
    /* 0x3C */ tMpfMatrixBlock* Unknown3C;
    /* 0x40 */ float* Unknown40; // ResolveCharModel's morphWeights (PSP parameter name)
    /* 0x44 */ short Unknown44; // number of blended matrices
    /* 0x46 */ short Unknown46; // number of tMpfMatrixBlock
    /* 0x48 */ short Unknown48; // number of tUnknownMdfMaterial
    /* 0x4A */ short mNumBones;
    /* 0x4C */ short Unknown4C;
    /* 0x4E */ short Unknown4E;
    /* 0x50 */ short Unknown50;
    /* 0x52 */ signed char mPartId;
    /* 0x53 */ char Unknown53[0xD];
};

// The start of an MDF archive (PSP debug layout). Size 0xC.
struct tMdfArchive {
    /* 0x0 */ int mCookie;
    /* 0x4 */ short mNumModels;
    /* 0x6 */ short mHeaderOffset;
    /* 0x8 */ int mBodyOffset;
};

// A loaded MDF model archive: model headers plus packed model data. Same layout as the PSP build.
class cMdfArchive {
public:
    cMdfArchive();
    ~cMdfArchive();
    void attachArchive(void* archive);
    // Not in the PSP map (names from the PSP class method list; PS2 bodies and order: after attachArchive).
    void attachConstArchive(const void* archive);
    void loadArchive(const char* name, int memFlags);
    void purge();
    void linkArchive(const tMdfArchive* archive);
    int getNumModelParts() const;
    bool findModelPart(const char* name) const;
    const tMdfModelHeader* getModelPartPtr(const char* name) const;
    const tMdfModelHeader* getModelPartPtrByIndex(int index) const;
    tMdfModelHeader* getModelPart(const char* name) const;
    tMdfModelHeader* getModelPartByIndex(int index) const;

    /* 0x0 */ void* Archive;
    /* 0x4 */ const tMdfArchive* ArchiveHeader;
    /* 0x8 */ const tMdfModelHeader* ModelHeaders;
    /* 0xC */ const char* Data;
};

#endif /* ANIMATION_MDFARCHIVE_H */
