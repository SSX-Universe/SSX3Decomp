#ifndef BE_BELIBRARY_H
#define BE_BELIBRARY_H

#include "common.h"

enum eBELocationID {
    kLOCATION_ARA1 = 0,
    kLOCATION_BRA2 = 1,
    kLOCATION_CRA3 = 2,
    kLOCATION_DRA4 = 3,
    kLOCATION_ERA5 = 4,
    kLOCATION_ASS1 = 5,
    kLOCATION_DSS2 = 6,
    kLOCATION_ESS3 = 7,
    kLOCATION_ABA1 = 8,
    kLOCATION_CBA2 = 9,
    kLOCATION_EBA3 = 10,
    kLOCATION_BHP1 = 11,
    kLOCATION_CHP2 = 12,
    kLOCATION_EHP3 = 13,
    kLOCATION_ABC1 = 14,
    kLOCATION_DBC2 = 15,
    kLOCATION_EBC3 = 16,
    kLOCATION_HUB_A = 17,
    kLOCATION_HUB_B = 18,
    kLOCATION_HUB_C = 19,
    kLOCATION_HUB_D = 20,
    kLOCATION_HUB_E = 21,
    kLOCATION_DEBUG = 22,
    kMAX_LOCATIONS = 23,
};

enum eBEPeakID {
    kPEAK_1 = 0,
    kPEAK_2 = 1,
    kPEAK_3 = 2,
    kPEAK_NUM = 3,
};

enum eBELocationType {
    kLOCATIONTYPE_COURSE = 0,
    kLOCATIONTYPE_HUB = 1,
    kLOCATIONTYPE_NUM = 2,
};

enum eBESectionType {
    kSECTIONTYPE_COURSE = 0,
    kSECTIONTYPE_HUB = 1,
    kSECTIONTYPE_SPOKE = 2,
    kSECTIONTYPE_TRANSPORT = 3,
    kSECTIONTYPE_SKY = 4,
    kSECTIONTYPE_NUM = 5,
};

// One location (course or hub). The PSP build has a 32-character bigfileName, so its later fields are 0x10
// further on. Size 0x64.
struct tBELocationDB {
    /* 0x00 */ eBELocationID locationID;
    /* 0x04 */ char locationName[32];
    /* 0x24 */ char shortName[16];
    /* 0x34 */ char fileName[16];
    /* 0x44 */ char bigfileName[16];
    /* 0x54 */ eBEPeakID segmentID;
    /* 0x58 */ eBELocationType type;
    /* 0x5C */ int scriptID;
    /* 0x60 */ int difficulty; // eLocationDifficulty
};

// One world section. Size 0x18.
struct tBESectionDB {
    /* 0x00 */ int sectionID; // eBESectionID
    /* 0x04 */ char fileName[16];
    /* 0x14 */ eBESectionType type;
};

// A race setup. The PS2 build has six riders (the PSP build four), so everything after the arrays is
// 0x10 further on. Only the members used by decompiled code are declared.
class cBERaceDB {
public:
    /* 0x00 */ int playerID[6];
    /* 0x18 */ int riderID[6];
    /* 0x30 */ int iNumberRiders;
    /* 0x34 */ int iNumberHumans;
    /* 0x38 */ int iNumberMissionRiders;
    /* 0x3C */ int iNumberAI;
    /* 0x40 */ int iLocationIdx;
    /* 0x44 */ char Unknown44[0x5];
    /* 0x49 */ char cGamePath; // 0x3D in the PSP build
};

// A player's settings. The PS2 record is much smaller than the PSP build's (0x3C): a 12-character name, and
// one more flag bit in front of iIsMissionMan. Size 0x1C. Only the members used by decompiled code are
// declared.
class cBEPlayerDB {
public:
    /* 0x00 */ char strUserName[12];
    /* 0x0C */ int iControllerID;
    /* 0x10 */ unsigned int iHumanID : 1; // a full int in the PSP build
    /* 0x10 */ unsigned int iUseDualShock : 1;
    /* 0x10 */ unsigned int iIsMissionMan : 1;
    /* 0x11 */ char cCharacterID;
    /* 0x12 */ char cCheatCharacterID;
    /* 0x13 */ char cControlMap;
    /* 0x14 */ char Unknown14[0x8];
};

// One mission of the back-end library: 0x24 bytes on the PS2 (the PSP build's tBEMissionInfoDB is 0x4C and
// holds strings where the PS2 has hashes). Only the members used by decompiled code are declared.
struct tBEMissionInfoDB {
    /* 0x00 */ unsigned int uiMissionID;
    /* 0x04 */ unsigned int uiMissionNameHash; // string hashes where the PSP build has 16-char names
    /* 0x08 */ unsigned int uiMissionShortDescHash;
    /* 0x0C */ unsigned int uiMissionLongDescHash;
    /* 0x10 */ int iLocationID;
    /* 0x14 */ char Unknown14[0x10];
};

// The back end's static game data tables. Only the tables used by decompiled code are declared.
// A location's map picture and its session count (same layout as the PSP build).
struct tBEPictureDB {  // size 0x2C
    /* 0x00 */ int iLocationID;
    /* 0x04 */ char strFileName[20];
    /* 0x18 */ int numSessionPoints;
    /* 0x1C */ float world_topleft_x;
    /* 0x20 */ float world_topleft_y;
    /* 0x24 */ float world_bottomright_x;
    /* 0x28 */ float world_bottomright_y;
};

// One character. Size 0x88, same as the PSP build. Only the members used by decompiled code are declared.
struct tBECharacterDB {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ int iWeight;
    /* 0x44 */ char Unknown44[0x44];
};

// A saved profile. Size 0xF88 on the PS2 (0xF98 in the PSP build, where mCareerHighlights is at 0x458). Only
// the members used by decompiled code are declared.
class cBEProfileLib {
public:
    /* 0x000 */ char Unknown000[0xBB8];
    /* 0xBB8 */ char mCareerHighlights[8];
    /* 0xBC0 */ char UnknownBC0[0x3C8];
};

class cBELibrary {
public:
    static cBEProfileLib profileLib[];
    static int getCharacterID(int rider);
    static int getProfileIndex(int rider);
    static int getRiderIndex(int profile);

    static tBECharacterDB characterDB[];
    static cBERaceDB raceDB;
    static cBEPlayerDB playerDB[];
    static tBELocationDB locationDB[kMAX_LOCATIONS];
    static tBESectionDB sectionDB[60];
    static tBEMissionInfoDB missionInfo[88]; // 52 in the PSP build
    static tBEPictureDB pictureDB[22];
};

#endif /* BE_BELIBRARY_H */
