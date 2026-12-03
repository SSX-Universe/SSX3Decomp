#ifndef ANIMATION_MDFARCHIVE_H
#define ANIMATION_MDFARCHIVE_H

#include "common.h"

// "Mdf" in these names may really be "Mpf"; being checked (docs/notes/unconfirmed_file_names.md). The July 17
// assert path (animation/mdfarchive.cpp) and retail's "MdfModel %s" tag both say Mdf.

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
    /* 0x20 */ char Unknown20[0xC];
    /* 0x2C */ int mOffsetVerts;
    /* 0x30 */ char Unknown30[0x1A];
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
