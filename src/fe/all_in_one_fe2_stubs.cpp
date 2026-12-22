// Descriptive file name (marked): the $I stub of fe/all_in_one_fe2's static initialiser, after the second fe unity
// unit's inline copies, and calcChecksum, emitted after it.
#include "common.h"
#include "fe/ovstatemap.h"

// Unnamed (src/fe/all_in_one_fe2): its second argument is compared with 0xFFFF, the first is a flag.
void func_002127E8(int unknown1, int unknown2);

// The 256-entry reflected CRC-16 table (polynomial 0xA001) calcChecksum reads. This unit's .data.
unsigned short kCRC16Table[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
    0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
    0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
    0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
    0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
    0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
    0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
    0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
    0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
    0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
    0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
    0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
    0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
    0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
    0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040,
};

INCLUDE_ASM("fe/all_in_one_fe2_stubs", func_00222428__Fv);
#ifdef SKIP_ASM
void func_00222428()
{
    func_002127E8(1, 0xFFFF);
}
#endif

INCLUDE_ASM("fe/all_in_one_fe2_stubs", calcChecksum__FPCUci);
#ifdef SKIP_ASM
extern unsigned short kCRC16Table[]; // the 256-entry reflected CRC-16 table (polynomial 0xA001)

// Unnamed (devvy: calcCRC16, no callers): CRC-16 of the bytes, starting from 0xFBEA with no final xor.
unsigned int calcChecksum(const unsigned char* bytes, int count)
{
    const unsigned char* end = bytes + count;
    unsigned int crc = 0xFBEA;
    while (bytes < end) {
        crc = kCRC16Table[(*bytes++ ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kGameEventHUDElem);
#ifdef SKIP_ASM
// The HUD parts each game event shows (cOVStateHUD1P::mRenderFlags bits), by event.
extern const unsigned int kGameEventHUDElem[14] = {
    0x1530C047, 0x1530C056, 0x1530C016, 0x1530C016, 0x1530C047, 0x1530C047, 0x1530C006,
    0x1530C006, 0x1530C006, 0x1530C006, 0x1530C006, 0x1530C006, 0x1530C380, 0x1530C380,
};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kBuyAttribStats);
#ifdef SKIP_ASM
extern const int kBuyAttribStats[kATTRIB_NUM] = {1, 3, 0, 4, 6, 5, 2}; // descriptive name
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kCareerRaceLocations);
#ifdef SKIP_ASM
extern const int kCareerRaceLocations[8] = {14, 0, 1, 15, 2, 3, 16, 4}; // descriptive name
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kCareerRacePeaks);
#ifdef SKIP_ASM
extern const int kCareerRacePeaks[8] = {0, 0, 0, 1, 1, 1, 2, 2}; // descriptive name
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kCareerFreestyleLocations);
#ifdef SKIP_ASM
extern const int kCareerFreestyleLocations[12] = {14, 5, 8, 11, 15, 6, 9, 12, 16, 7, 10, 13}; // descriptive name
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gPauseFreerideMenu);
#ifdef SKIP_ASM
extern const int gPauseFreerideMenu[7] = {1, 11, 10, 12, 4, 3, 5}; // the pause menus' options (PSP names)
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gPauseCompeteMenu);
#ifdef SKIP_ASM
extern const int gPauseCompeteMenu[6] = {1, 2, 12, 4, 3, 6};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gPauseBigChallengeMenu);
#ifdef SKIP_ASM
extern const int gPauseBigChallengeMenu[6] = {1, 7, 12, 4, 3, 8};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gPauseSpokeMenu);
#ifdef SKIP_ASM
extern const int gPauseSpokeMenu[5] = {1, 12, 4, 3, 5};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gQuickPlayMenu);
#ifdef SKIP_ASM
extern const int gQuickPlayMenu[5] = {1, 2, 4, 3, 5};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", gOnlinePauseMenu);
#ifdef SKIP_ASM
extern const int gOnlinePauseMenu[3] = {1, 3, 13};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakRaceLocations);
#ifdef SKIP_ASM
const tMapLocation kPeakRaceLocations[3][4] = {{{0, 0, 0, false, true, "", "kT_HELPARA1", "ara1path"}, {1, 0, 0, false, true, "", "kT_HELPBRA2Blah", "bra0path"}, {14, 5, 4, false, false, "", "", "abc1path"}, {14, 5, 6, true, false, "", "", "peak1racepath"}}, {{2, 0, 0, false, true, "", "kT_HELPCRA3", "cra3path"}, {3, 0, 0, false, true, "", "kT_HELPDRA4", "dra4path"}, {15, 5, 4, false, false, "", "", "dbc2path"}, {15, 5, 7, true, false, "", "", "peak2racepath"}}, {{4, 0, 0, false, true, "", "kT_HELPERA5", "era5path"}, {16, 5, 4, false, false, "", "", "ebc3path"}, {16, 5, 8, true, false, "", "", "peak3racepath"}, {23, 7, 14, true, false, "DONOTUSE", "DONOTUSE", ""}}};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakFreestyleLocations);
#ifdef SKIP_ASM
const tMapLocation kPeakFreestyleLocations[3][5] = {{{5, 1, 1, false, true, "", "kT_HELPASS1", "ass1path"}, {8, 2, 3, false, true, "", "kT_HELPABA1", "aba1path"}, {11, 3, 2, false, true, "", "kT_HELPBHP1", "bhp1path"}, {14, 6, 5, false, false, "Happiness Jam", "", "abc1path"}, {14, 6, 9, true, false, "", "", "peak1fspath"}}, {{6, 1, 1, false, true, "", "kT_HELPDSS2", "dss2path"}, {9, 2, 3, false, true, "", "kT_HELPCBA2", "cba2path"}, {12, 3, 2, false, true, "", "kT_HELPCHP2", "chp2path"}, {15, 6, 5, false, false, "Ruthless Jam", "", "dbc2path"}, {15, 6, 10, true, false, "", "", "peak2fspath"}}, {{7, 1, 1, false, true, "", "kT_HELPESS3", "ess3path"}, {10, 2, 3, false, true, "", "kT_HELPEBA3", "eba3path"}, {13, 3, 2, false, true, "", "kT_HELPEHP3", "ehp3path"}, {16, 6, 5, false, false, "Throne Jam", "", "ebc3path"}, {16, 6, 11, true, false, "", "", "peak3fspath"}}};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakFreerideLocations);
#ifdef SKIP_ASM
const tMapLocation kPeakFreerideLocations[3][8] = {{{14, 4, 12, false, true, "", "kT_HELPABC1", "abc1path"}, {17, 4, 12, true, false, "Green Station", "", ""}, {5, 4, 12, false, true, "", "kT_HELPASS1", "ass1path"}, {0, 4, 12, false, true, "", "kT_HELPARA1", "ara1path"}, {8, 4, 12, false, true, "", "kT_HELPABA1", "aba1path"}, {18, 4, 12, true, false, "Blue Station", "", ""}, {1, 4, 12, false, true, "", "kT_HELPBRA2Blah", "bra0path"}, {11, 4, 12, false, true, "", "kT_HELPBHP1", "bhp1path"}}, {{19, 4, 12, true, false, "Yellow Station", "", ""}, {2, 4, 12, false, true, "", "kT_HELPCRA3", "cra3path"}, {9, 4, 12, false, true, "", "kT_HELPCBA2", "cba2path"}, {12, 4, 12, false, true, "", "kT_HELPCHP2", "chp2path"}, {15, 4, 12, false, true, "", "kT_HELPDBC2", "dbc2path"}, {20, 4, 12, true, false, "Red Station", "", ""}, {6, 4, 12, false, true, "", "kT_HELPDSS2", "dss2path"}, {3, 4, 12, false, true, "", "kT_HELPDRA4", "dra4path"}}, {{16, 4, 12, false, true, "", "kT_HELPEBC3", "ebc3path"}, {21, 4, 12, true, false, "Black Station", "", ""}, {4, 4, 12, false, true, "", "kT_HELPERA5", "era5path"}, {10, 4, 12, false, true, "", "kT_HELPEBA3", "eba3path"}, {13, 4, 12, false, true, "", "kT_HELPEHP3", "ehp3path"}, {7, 4, 12, false, true, "", "kT_HELPESS3", "ess3path"}, {23, 7, 14, true, true, "DONOTUSE", "DONOTUSE", ""}, {23, 7, 14, true, true, "DONOTUSE", "DONOTUSE", ""}}};
#endif

