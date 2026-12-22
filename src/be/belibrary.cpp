#include "common.h"
#include "be/belibrary.h"
#include "be/berules.h"
#include "be/bedbreward.h"
#include "be/bedbbolt.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/beintoption.h"
#include "be/beintsavefile.h"
#include "be/beintbagt.h"
#include "be/beintnetwork.h"
#include "be/beintscore.h"
#include "be/beintmission.h"
#include "be/beintecon.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"

// Creates an unnamed interface (see docs/unnamed_symbols.md).
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "util/bxustr.h"
#include <string.h>
#include "filesys.h"
#include <stdio.h>
#include "be/beintbolt.h"

// The instance of the interface at slot 9 (see docs/unnamed_symbols.md).

tBELocationDB cBELibrary::locationDB[kMAX_LOCATIONS] = {
    { kLOCATION_ARA1, "Snow Jam", "Snow Jam", "ARA1", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 0, 0 },
    { kLOCATION_BRA2, "Metro-City", "Metro", "BRA2", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 1, 0 },
    { kLOCATION_CRA3, "Ruthless Ridge", "Ridge", "CRA3", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 2, 1 },
    { kLOCATION_DRA4, "Intimidator", "Intimid", "DRA4", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 3, 2 },
    { kLOCATION_ERA5, "Gravitude", "Gravitude", "ERA5", "BAM", kPEAK_3, kLOCATIONTYPE_COURSE, 4, 2 },
    { kLOCATION_ASS1, "R&B", "R&B", "ASS1", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 6, 0 },
    { kLOCATION_DSS2, "Style Mile", "Style", "DSS2", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 7, 1 },
    { kLOCATION_ESS3, "Kick Doubt", "Kick", "ESS3", "BAM", kPEAK_3, kLOCATIONTYPE_COURSE, 8, 2 },
    { kLOCATION_ABA1, "Crow's Nest", "Crow", "ABA1", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 9, 0 },
    { kLOCATION_CBA2, "Launch Time", "Launch", "CBA2", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 10, 1 },
    { kLOCATION_EBA3, "Much-2-Much", "Much", "EBA3", "BAM", kPEAK_3, kLOCATIONTYPE_COURSE, 11, 2 },
    { kLOCATION_BHP1, "The Junction", "Disfunk", "BHP1", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 12, 0 },
    { kLOCATION_CHP2, "Schizophrenia", "Schizo", "CHP2", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 13, 1 },
    { kLOCATION_EHP3, "Perpendiculous", "Perpend", "EHP3", "BAM", kPEAK_3, kLOCATIONTYPE_COURSE, 14, 2 },
    { kLOCATION_ABC1, "Happiness", "Happiness", "ABC1", "BAM", kPEAK_1, kLOCATIONTYPE_COURSE, 15, 0 },
    { kLOCATION_DBC2, "Ruthless", "Ruthless", "DBC2", "BAM", kPEAK_2, kLOCATIONTYPE_COURSE, 16, 1 },
    { kLOCATION_EBC3, "The Throne", "Throne", "EBC3", "BAM", kPEAK_3, kLOCATIONTYPE_COURSE, 17, 2 },
    { kLOCATION_HUB_A, "Green Base Station", "Green Station", "A", "BAM", kPEAK_1, kLOCATIONTYPE_HUB, 18, 0 },
    { kLOCATION_HUB_B, "Blue Base Station", "Blue Station", "B", "BAM", kPEAK_1, kLOCATIONTYPE_HUB, 19, 0 },
    { kLOCATION_HUB_C, "Yellow Mid Station", "Yellow Station", "C", "BAM", kPEAK_2, kLOCATIONTYPE_HUB, 20, 1 },
    { kLOCATION_HUB_D, "Red Mid Station", "Red Station", "D", "BAM", kPEAK_2, kLOCATIONTYPE_HUB, 21, 1 },
    { kLOCATION_HUB_E, "Black Top Station", "Black Station", "E", "BAM", kPEAK_3, kLOCATIONTYPE_HUB, 22, 2 },
    { kLOCATION_DEBUG, "Debug Track", "DEBUG", "dbg", "DBG", kPEAK_1, kLOCATIONTYPE_COURSE, -1, 0 }
};

tBESectionDB cBELibrary::sectionDB[50] = {
    { 0, "ARA1", kSECTIONTYPE_COURSE }, { 1, "BRA2", kSECTIONTYPE_COURSE },
    { 2, "CRA3", kSECTIONTYPE_COURSE }, { 3, "DRA4", kSECTIONTYPE_COURSE },
    { 4, "ERA5", kSECTIONTYPE_COURSE }, { 5, "ASS1", kSECTIONTYPE_COURSE },
    { 6, "DSS2", kSECTIONTYPE_COURSE }, { 7, "ESS3", kSECTIONTYPE_COURSE },
    { 8, "ABA1", kSECTIONTYPE_COURSE }, { 9, "CBA2", kSECTIONTYPE_COURSE },
    { 10, "EBA3", kSECTIONTYPE_COURSE }, { 11, "BHP1", kSECTIONTYPE_COURSE },
    { 12, "CHP2", kSECTIONTYPE_COURSE }, { 13, "EHP3", kSECTIONTYPE_COURSE },
    { 14, "ABC1", kSECTIONTYPE_COURSE }, { 15, "DBC2", kSECTIONTYPE_COURSE },
    { 16, "EBC3", kSECTIONTYPE_COURSE }, { 17, "A", kSECTIONTYPE_HUB },
    { 18, "B", kSECTIONTYPE_HUB }, { 19, "C", kSECTIONTYPE_HUB },
    { 20, "D", kSECTIONTYPE_HUB }, { 21, "E", kSECTIONTYPE_HUB },
    { 22, "EBC3_E", kSECTIONTYPE_SPOKE }, { 23, "E_ERA5", kSECTIONTYPE_SPOKE },
    { 24, "E_ESS3", kSECTIONTYPE_SPOKE }, { 25, "E_EHP3", kSECTIONTYPE_SPOKE },
    { 26, "E_EBA3", kSECTIONTYPE_SPOKE }, { 27, "ERA5_C", kSECTIONTYPE_SPOKE },
    { 28, "C_CRA3", kSECTIONTYPE_SPOKE }, { 29, "C_CHP2", kSECTIONTYPE_SPOKE },
    { 30, "C_CBA2", kSECTIONTYPE_SPOKE }, { 31, "CRA3_D", kSECTIONTYPE_SPOKE },
    { 32, "DBC2_D", kSECTIONTYPE_SPOKE }, { 33, "D_DRA4", kSECTIONTYPE_SPOKE },
    { 34, "D_DSS2", kSECTIONTYPE_SPOKE }, { 35, "DRA4_A", kSECTIONTYPE_SPOKE },
    { 36, "ABC1_A", kSECTIONTYPE_SPOKE }, { 37, "A_ARA1", kSECTIONTYPE_SPOKE },
    { 38, "A_ASS1", kSECTIONTYPE_SPOKE }, { 39, "A_ABA1", kSECTIONTYPE_SPOKE },
    { 40, "ARA1_B", kSECTIONTYPE_SPOKE }, { 41, "B_BRA2", kSECTIONTYPE_SPOKE },
    { 42, "B_BHP1", kSECTIONTYPE_SPOKE }, { 43, "TRANSP", kSECTIONTYPE_TRANSPORT },
    { 44, "ASKY", kSECTIONTYPE_SKY }, { 45, "BSKY", kSECTIONTYPE_SKY },
    { 46, "CSKY", kSECTIONTYPE_SKY }, { 47, "DSKY", kSECTIONTYPE_SKY },
    { 48, "ESKY", kSECTIONTYPE_SKY }, { 49, "dbg", kSECTIONTYPE_COURSE }
};

tBEPathDB cBELibrary::gamePathDB[3] = {
    { { 1, 1, 1, 1, 1, 1, 1 }, "World Circuit" },
    { { 1, 1, 1, 1, 1, 1, 1 }, "Quick Play" },
    { { 1, 1, 1, 1, 0, 1, 1 }, "Multiplayer" }
};

// The name of each game mode.
char cBELibrary::gameModeDB[7][0x3C] = {
    "Race",
    "Slope Style",
    "Big Air",
    "Half Pipe",
    "Free Ride",
    "Time Challenge",
    "Points Challenge"
};

tBEEventDB cBELibrary::gameEventDB[14] = {
    { 0, "Race" },
    { 1, "Slope Style" },
    { 3, "Half Pipe" },
    { 2, "Big Air" },
    { 5, "Rival Time Chall." },
    { 6, "Rival Points Chall." },
    { 5, "Time Chall. Peak 1" },
    { 5, "Time Chall. Peak 2" },
    { 5, "Time Chall. Peak 3" },
    { 6, "Points Chall. Peak 1" },
    { 6, "Points Chall. Peak 2" },
    { 6, "Points Chall. Peak 3" },
    { 4, "Free Ride" },
    { 4, "Mission" }
};

tBEMissionInfoDB cBELibrary::missionInfo[88] = {
    { 0x0472B9B2, 0x0A366D40, 0x051F3B34, 0x0D515A87, 8, 500, 1, 0, 1, 0x0472B943, -1, 1 },
    { 0x0472B943, 0x0A366D41, 0x052F3B34, 0x0D525A87, 8, 1000, 1, 1, 0, 0x0472B9B7, -1, 1 },
    { 0x0472B9B7, 0x0A366D42, 0x053F3B34, 0x0D535A87, 8, 2000, 1, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0472B942, 0x0A366D43, 0x05CF3B34, 0x0D545A87, 8, 500, 1, 0, 1, 0x0472B953, -1, 0 },
    { 0x0472B953, 0x0A366D44, 0x05DF3B34, 0x0D5D5A87, 8, 1000, 1, 1, 0, 0x0472B947, -1, 0 },
    { 0x0472B947, 0x0A366D45, 0x05EF3B34, 0x0D5E5A87, 8, 2000, 1, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0672B907, 0x0A366D61, 0x072F3B34, 0x0D725A87, 14, 2000, 1, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0672B917, 0x0A366D62, 0x073F3B34, 0x0D735A87, 14, 2000, 1, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0672B927, 0x0A366D63, 0x07CF3B34, 0x0D745A87, 14, 2000, 1, 0, 1, 0xFFFFFFFF, -1, 2 },
    { 0x0672BEA2, 0x0A366D67, 0x078F3B34, 0x0D805A87, 14, 500, 1, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0672BEB2, 0x0A366D60, 0x071F3B34, 0x0D715A87, 14, 500, 1, 0, 1, 0xFFFFFFFF, -1, 2 },
    { 0x0472BFB2, 0x0A366D64, 0x07DF3B34, 0x0D7D5A87, 0, 500, 1, 0, 1, 0x0472BF43, 4, 1 },
    { 0x0472BF43, 0x0A366D65, 0x07EF3B34, 0x0D7E5A87, 0, 1000, 1, 1, 0, 0x0472BFB7, 4, 0 },
    { 0x0472BFB7, 0x0A366D66, 0x07FF3B34, 0x0D7F5A87, 0, 2000, 1, 1, 0, 0xFFFFFFFF, 4, 1 },
    { 0x0472BF42, 0x0A366DB5, 0x0AEF3B34, 0x0DAE5A87, 0, 500, 1, 0, 1, 0x0472BF53, 4, 0 },
    { 0x0472BF53, 0x0A366D94, 0x08DF3B34, 0x0D8D5A87, 0, 1000, 1, 1, 0, 0x0472BF47, 4, 0 },
    { 0x0472BF47, 0x0A366D95, 0x08EF3B34, 0x0D8E5A87, 0, 2000, 1, 1, 0, 0xFFFFFFFF, 4, 0 },
    { 0x0472B8B3, 0x0A366DB3, 0x0ACF3B34, 0x0DA45A87, 0, 1000, 1, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0472B843, 0x0A366DB4, 0x0ADF3B34, 0x0DAD5A87, 0, 1000, 1, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0472B857, 0x0A366D86, 0x09FF3B34, 0x0D9F5A87, 0, 2000, 1, 0, 1, 0xFFFFFFFF, 2, 1 },
    { 0x0472B867, 0x0A366D87, 0x098F3B34, 0x0DA05A87, 0, 2000, 1, 0, 1, 0xFFFFFFFF, 5, 3 },
    { 0x0672BE72, 0x0A366D90, 0x081F3B34, 0x0D815A87, 5, 500, 1, 0, 1, 0x0672BE83, -1, 0 },
    { 0x0672BE83, 0x0A366D96, 0x08FF3B34, 0x0D8F5A87, 5, 1000, 1, 1, 0, 0x0672BE77, -1, 0 },
    { 0x0672BE77, 0x0A366D97, 0x088F3B34, 0x0D905A87, 5, 2000, 1, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0672BE82, 0x0A366D91, 0x082F3B34, 0x0D825A87, 5, 500, 1, 0, 1, 0x0672BE93, -1, 1 },
    { 0x0672BE93, 0x0A366D92, 0x083F3B34, 0x0D835A87, 5, 1000, 1, 1, 0, 0x0672BE87, -1, 1 },
    { 0x0672BE87, 0x0A366D93, 0x08CF3B34, 0x0D845A87, 5, 2000, 1, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0672CEA2, 0x0A366D89, 0x09AF3B34, 0x0D9A5A87, 5, 500, 1, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0672C967, 0x0A366DA3, 0x0BCF3B34, 0x0DB45A87, 5, 2000, 1, 0, 1, 0xFFFFFFFF, -1, 2 },
    { 0x0482BDB2, 0x0A366DA4, 0x0BDF3B34, 0x0DBD5A87, 1, 1000, 1, 0, 1, 0x0482BD43, -1, 0 },
    { 0x0482BD43, 0x0A366DA5, 0x0BEF3B34, 0x0DBE5A87, 1, 2000, 1, 1, 0, 0x0482BDB7, -1, 0 },
    { 0x0482BDB7, 0x0A366DA6, 0x0BFF3B34, 0x0DBF5A87, 1, 4000, 1, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0482BD42, 0x0A366DA8, 0x0B9F3B34, 0x0DB95A87, 1, 1000, 1, 0, 1, 0x0482BD53, -1, 0 },
    { 0x0482BD53, 0x0A366D98, 0x089F3B34, 0x0D895A87, 1, 2000, 1, 1, 0, 0x0482BD47, -1, 0 },
    { 0x0482BD47, 0x0A366D99, 0x08AF3B34, 0x0D8A5A87, 1, 4000, 1, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0482BD22, 0x0A366DA7, 0x0B8F3B34, 0x0DC05A87, 1, 1000, 1, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0482BA13, 0x0A366DB0, 0x0A1F3B34, 0x0DA15A87, 1, 2000, 1, 0, 1, 0xFFFFFFFF, -1, 2 },
    { 0x0372BE22, 0x0A366D34, 0x02DF3B34, 0x0D2D5A87, 11, 1000, 1, 0, 1, 0x0372BE33, -1, 1 },
    { 0x0372BE33, 0x0A366D35, 0x02EF3B34, 0x0D2E5A87, 11, 2000, 1, 1, 0, 0x0372BE27, -1, 1 },
    { 0x0372BE27, 0x0A366D36, 0x02FF3B34, 0x0D2F5A87, 11, 4000, 1, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0492A3B2, 0x0A366A37, 0x028F3BD4, 0x0A305A87, 2, 1000, 2, 0, 1, 0x0492A343, -1, 0 },
    { 0x0492A343, 0x0A366A38, 0x0D1F3B34, 0x0DD15A87, 2, 2000, 2, 1, 0, 0x0492A3B7, -1, 0 },
    { 0x0492A3B7, 0x0A366A39, 0x0D1F3B34, 0x0DD15A87, 2, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0492A302, 0x0A366A43, 0x05CF3BD4, 0x0A545A87, 2, 1000, 2, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0492A312, 0x0A366A40, 0x051F3BD4, 0x0A515A87, 2, 1000, 2, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0482CDB7, 0x0A366DB2, 0x0A3F3B34, 0x0DA35A87, 9, 4000, 2, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0482CD42, 0x0A366DB6, 0x0AFF3B34, 0x0DAF5A87, 9, 1000, 2, 0, 1, 0x0482CD53, -1, 0 },
    { 0x0482CD53, 0x0A366DB7, 0x0A8F3B34, 0x0DB05A87, 9, 2000, 2, 1, 0, 0x0482CD47, -1, 1 },
    { 0x0482CD47, 0x0A366DB8, 0x0A9F3B34, 0x0DA95A87, 9, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0382BC22, 0x0A366DC2, 0x0D3F3B34, 0x0DD35A87, 12, 1000, 2, 0, 1, 0x0382BC33, -1, 0 },
    { 0x0382BC33, 0x0A366DC3, 0x0DCF3B34, 0x0DD45A87, 12, 2000, 2, 1, 0, 0x0382BC27, -1, 0 },
    { 0x0382BC27, 0x0A366DC4, 0x0DDF3B34, 0x0DDD5A87, 12, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x04A2A1B2, 0x0A366DB9, 0x0AAF3B34, 0x0DAA5A87, 3, 1000, 2, 0, 1, 0x04A2A143, -1, 0 },
    { 0x04A2A143, 0x0A366DC0, 0x0D1F3B34, 0x0DD15A87, 3, 2000, 2, 1, 0, 0x04A2A1B7, -1, 0 },
    { 0x04A2A1B7, 0x0A366DC1, 0x0D2F3B34, 0x0DD25A87, 3, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x04A2A102, 0x0A366DA9, 0x0BAF3B34, 0x0DBA5A87, 3, 1000, 2, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x04A2A747, 0x0A366A42, 0x053F3BD4, 0x0A535A87, 3, 4000, 2, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0682A082, 0x0A366A34, 0x02DF3BD4, 0x0A2D5A87, 6, 1000, 2, 0, 1, 0x0682A093, -1, 0 },
    { 0x0682A093, 0x0A366A35, 0x02EF3BD4, 0x0A2E5A87, 6, 2000, 2, 1, 0, 0x0682A087, -1, 0 },
    { 0x0682A087, 0x0A366A36, 0x02FF3BD4, 0x0A2F5A87, 6, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0682A677, 0x0A366A30, 0x021F3BD4, 0x0A215A87, 6, 4000, 2, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0682A687, 0x0A366D88, 0x099F3B34, 0x0D995A87, 6, 4000, 2, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0682A3B2, 0x0A366A31, 0x022F3BD4, 0x0A225A87, 15, 1000, 2, 0, 1, 0x0682A343, -1, 1 },
    { 0x0682A343, 0x0A366A32, 0x023F3BD4, 0x0A235A87, 15, 2000, 2, 1, 0, 0x0682A3B7, -1, 1 },
    { 0x0682A3B7, 0x0A366A33, 0x02CF3BD4, 0x0A245A87, 15, 4000, 2, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0682A423, 0x0A366DC6, 0x0DFF3B34, 0x0DDF5A87, 15, 2000, 2, 0, 1, 0xFFFFFFFF, -1, 3 },
    { 0x0682A547, 0x0A366DC9, 0x0DAF3B34, 0x0DDA5A87, 15, 4000, 2, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x04B2A7B2, 0x0A366D71, 0x062F3B34, 0x0D625A87, 4, 2000, 3, 0, 1, 0x04B2A743, -1, 0 },
    { 0x04B2A743, 0x0A366D72, 0x063F3B34, 0x0D635A87, 4, 4000, 3, 1, 0, 0x04B2A7B7, -1, 0 },
    { 0x04B2A7B7, 0x0A366D73, 0x063F3B34, 0x0D635A87, 4, 6000, 3, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x04B2A702, 0x0A366D68, 0x079F3B34, 0x0D795A87, 4, 2000, 3, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0692A672, 0x0A366D75, 0x06EF3B34, 0x0D6E5A87, 7, 2000, 3, 0, 1, 0x0692A683, -1, 1 },
    { 0x0692A683, 0x0A366D76, 0x06FF3B34, 0x0D6F5A87, 7, 4000, 3, 1, 0, 0x0692A677, -1, 1 },
    { 0x0692A677, 0x0A366D77, 0x068F3B34, 0x0D705A87, 7, 6000, 3, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0692A077, 0x0A366D78, 0x069F3B34, 0x0D695A87, 7, 6000, 3, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0692A087, 0x0A366D69, 0x07AF3B34, 0x0D7A5A87, 7, 6000, 3, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0692D1B2, 0x0A366D52, 0x043F3B34, 0x0D435A87, 16, 2000, 3, 0, 1, 0x0692D143, -1, 0 },
    { 0x0692D143, 0x0A366D53, 0x04CF3B34, 0x0D445A87, 16, 4000, 3, 1, 0, 0x0692D1B7, -1, 0 },
    { 0x0692D1B7, 0x0A366D54, 0x04DF3B34, 0x0D4D5A87, 16, 6000, 3, 1, 0, 0xFFFFFFFF, -1, 0 },
    { 0x0692A102, 0x0A366D50, 0x041F3B34, 0x0D415A87, 16, 2000, 3, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0692A112, 0x0A366D79, 0x06AF3B34, 0x0D6A5A87, 16, 2000, 3, 0, 1, 0xFFFFFFFF, -1, 0 },
    { 0x0492A1B7, 0x0A366A46, 0x05FF3BD4, 0x0A5F5A87, 10, 6000, 3, 0, 1, 0xFFFFFFFF, -1, 1 },
    { 0x0492A152, 0x0A366A44, 0x05DF3BD4, 0x0A5D5A87, 10, 2000, 3, 0, 1, 0x0492A163, -1, 1 },
    { 0x0492A163, 0x0A366A47, 0x058F3BD4, 0x0A605A87, 10, 4000, 3, 1, 0, 0x0492A157, -1, 1 },
    { 0x0492A157, 0x0A366A45, 0x05EF3BD4, 0x0A5E5A87, 10, 6000, 3, 1, 0, 0xFFFFFFFF, -1, 1 },
    { 0x0392A032, 0x0A366D37, 0x028F3B34, 0x0D305A87, 13, 2000, 3, 0, 1, 0x0392A003, -1, 2 },
    { 0x0392A003, 0x0A366D38, 0x029F3B34, 0x0D295A87, 13, 4000, 3, 1, 0, 0x0392A037, -1, 2 },
    { 0x0392A037, 0x0A366D39, 0x02AF3B34, 0x0D2A5A87, 13, 6000, 3, 1, 0, 0xFFFFFFFF, -1, 2 }
};

signed char cBELibrary::secCollectibles[23][1] = {
    { 30 }, { 35 }, { 30 }, { 25 }, { 30 }, { 30 }, { 30 }, { 30 },
    { 2 }, { 4 }, { 5 }, { 4 }, { 5 }, { 8 }, { 44 }, { 44 },
    { 44 }, { 5 }, { 5 }, { 5 }, { 5 }, { 5 }, { 0 }
};

// Twenty short names (riders and the hidden characters); nothing decompiled reads them yet.
char cBELibrary::cheatCharacterDB[20][8] = {
    "Brodi", "Eddie", "JP", "Luther", "Marisol",
    "Marty", "Seeiah", "Hiro", "Jurgen", "Luther",
    "Stretch", "Cudmore", "Bun San", "Churchl", "Gutless",
    "Snowbal", "Legend", "? Rider", "Canhuck", "Myth"
};

tBEHighScore kHighScoresDefault[26][5] = {
    { { 801, 5, "STEVE" }, { 827, 0, "BEN" }, { 840, 1, "JAMES" },
      { 870, 2, "MARK" }, { 901, 3, "MIKE" } },
    { { 1141, 4, "BARRY" }, { 1195, 6, "ANDREA" }, { 1200, 7, "DARCY" },
      { 1271, 8, "CRAIG" }, { 1315, 9, "HICHAM" } },
    { { 1801, 5, "CHRIS" }, { 1836, 0, "DOM" }, { 1850, 1, "BLAIR" },
      { 1879, 2, "BASIL" }, { 1917, 3, "GARY" } },
    { { 130000, 4, "ALEC" }, { 127500, 6, "JON" }, { 114000, 7, "DEAN" },
      { 105420, 8, "ERIC" }, { 102000, 9, "RYAN" } },
    { { 350000, 5, "JAY" }, { 325000, 0, "DARCY" }, { 315000, 1, "JESS" },
      { 304000, 2, "SIMON" }, { 280000, 3, "CHRIS" } },
    { { 1000000, 4, "BADBRAD" }, { 980000, 6, "ERIC" }, { 875000, 7, "KEN" },
      { 845000, 8, "GARY" }, { 780000, 9, "CHRIS" } },
    { { 177, 5, "BOB" }, { 181, 0, "JUN" }, { 190, 1, "DEAN" },
      { 198, 2, "ERIC" }, { 207, 3, "RYAN" } },
    { { 195000, 4, "BOTROS" }, { 150000, 6, "JUN" }, { 105000, 7, "JAMES" },
      { 98000, 8, "KEN" }, { 79000, 9, "MIKE" } },
    { { 200, 5, "PAUL" }, { 213, 0, "MARK" }, { 220, 1, "DEAN" },
      { 236, 2, "RYAN" }, { 241, 3, "ERIC" } },
    { { 210000, 4, "DEAN" }, { 195000, 6, "TIFFIN" }, { 170000, 7, "GARY" },
      { 155000, 8, "HICHAM" }, { 137000, 9, "BASIL" } },
    { { 165, 5, "HICHAM" }, { 179, 0, "MARK" }, { 190, 1, "DEAN" },
      { 217, 2, "TRICKY" }, { 243, 3, "ERIC" } },
    { { 230000, 4, "CRAIG" }, { 215000, 6, "BEN" }, { 150000, 7, "JAMES" },
      { 123000, 8, "DARRYLL" }, { 110000, 9, "MIKE" } },
    { { 177, 5, "BOMBER" }, { 185, 0, "TRICKY" }, { 191, 1, "SIMON" },
      { 204, 2, "JAY" }, { 215, 3, "BADBRAD" } },
    { { 178, 1, "MJ" }, { 189, 6, "JON" }, { 193, 7, "DEAN" },
      { 202, 8, "ERIC" }, { 210, 9, "RYAN" } },
    { { 179, 5, "DAVE" }, { 184, 0, "SCOTT" }, { 188, 1, "JAMES" },
      { 196, 2, "MARK" }, { 207, 3, "MIKE" } },
    { { 181, 4, "BASIL" }, { 188, 6, "BEN" }, { 199, 7, "GARY" },
      { 208, 8, "HICHAM" }, { 217, 9, "BASIL" } },
    { { 180, 5, "RYAN" }, { 186, 0, "CRAIG" }, { 196, 1, "BEN" },
      { 206, 2, "JAMES" }, { 216, 3, "BASIL" } },
    { { 340000, 4, "SINISA" }, { 280000, 6, "BRAD" }, { 200000, 7, "BASIL" },
      { 115000, 8, "CHRIS" }, { 75000, 9, "RYAN" } },
    { { 450000, 5, "ANDREW" }, { 325000, 0, "DOM" }, { 270000, 1, "ANDREA" },
      { 192000, 2, "MIKE" }, { 125000, 3, "BOB" } },
    { { 750000, 4, "ANDREA" }, { 600000, 6, "DEAN" }, { 410000, 7, "BEN" },
      { 240000, 8, "BASIL" }, { 187000, 9, "CHRIS" } },
    { { 72000, 5, "BEN" }, { 56000, 0, "BOB" }, { 44000, 1, "JON" },
      { 32000, 2, "JESS" }, { 25000, 3, "GARY" } },
    { { 120000, 4, "MIKE" }, { 101000, 6, "JESS" }, { 69000, 7, "GARY" },
      { 41000, 8, "DARRYLL" }, { 33000, 9, "ERIC" } },
    { { 185000, 5, "DARRYLL" }, { 154000, 0, "ERIC" }, { 126000, 1, "GARY" },
      { 93000, 2, "CHRIS" }, { 75000, 3, "HICHAM" } },
    { { 200000, 4, "DOM" }, { 160000, 6, "BOTROS" }, { 132000, 7, "ANDREA" },
      { 118000, 8, "DARCY" }, { 105000, 9, "BARRY" } },
    { { 250000, 5, "MIKE" }, { 210000, 0, "HICHAM" }, { 185000, 1, "DARCY" },
      { 130000, 2, "BOTROS" }, { 118000, 3, "MARK" } },
    { { 500000, 4, "DARCY" }, { 340000, 6, "DOM" }, { 210000, 7, "CHRIS" },
      { 180000, 8, "BEN" }, { 160000, 9, "BOTROS" } },
};

tBEAttribcostDB cBELibrary::attribCost[10] = {
    { 0, 250 }, { 1, 500 }, { 2, 750 }, { 3, 1000 }, { 4, 1250 },
    { 5, 1500 }, { 6, 1750 }, { 7, 2000 }, { 8, 2500 }, { 9, 5000 }
};

tBETrackRewardDB cBELibrary::trackReward[17] = {
    { 0, { 250, 100, 50, 25 } }, { 1, { 250, 150, 100, 50 } },
    { 2, { 500, 250, 150, 50 } }, { 3, { 500, 400, 200, 100 } },
    { 4, { 1000, 800, 400, 200 } }, { 5, { 250, 100, 50, 25 } },
    { 6, { 500, 250, 150, 50 } }, { 7, { 1000, 500, 250, 100 } },
    { 8, { 250, 75, 50, 25 } }, { 9, { 500, 200, 100, 50 } },
    { 10, { 1000, 400, 200, 100 } }, { 11, { 250, 75, 50, 25 } },
    { 12, { 500, 200, 100, 50 } }, { 13, { 1000, 400, 200, 100 } },
    { 14, { 250, 100, 51, 26 } }, { 15, { 500, 250, 51, 26 } },
    { 16, { 1000, 500, 51, 26 } }
};

tRivalPair kRivalPairs[10] = {
    { 1, 3, 8 }, { 2, 3, 6 }, { 3, 1, 0 }, { 0, 4, 3 }, { 4, 0, 9 },
    { 5, 7, 3 }, { 6, 7, 2 }, { 7, 5, 9 }, { 8, 4, 1 }, { 9, 0, 5 }
};

tBEPictureDB cBELibrary::pictureDB[22] = {
    { 14, "ses_ABC1", 7, 1.0343e+05f, -68737.0f, -45458.0f, 80152.0f },
    { 17, "ses_HUB_A", 1, -106768.0f, 63892.0f, -61391.0f, 18515.0f },
    { 0, "ses_ARA1", 7, -1.0866e+05f, -11855.0f, -277488.0f, 156973.0f },
    { 5, "ses_ASS1", 7, -101896.0f, 63353.0f, -266619.0f, 228079.0f },
    { 8, "ses_ABA1", 2, -30355.0f, 60133.0f, -96294.0f, 126072.0f },
    { 18, "ses_HUB_B", 1, -2.7527e+05f, 172085.0f, -2.478e+05f, 144616.0f },
    { 1, "ses_BRA2", 8, -313543.0f, 146558.0f, -52264.0f, -114721.0f },
    { 11, "ses_BHP1", 2, -300855.0f, 134847.0f, -251757.0f, 85749.0f },
    { 19, "ses_HUB_C", 1, -192069.0f, -8112.0f, -154037.0f, -46144.0f },
    { 2, "ses_CRA3", 7, 91271.0f, -1.8966e+05f, -154476.0f, 56087.0f },
    { 9, "ses_CBA2", 2, -75866.0f, -3.974e+04f, -1.3703e+05f, 21423.0f },
    { 12, "ses_CHP2", 2, -219762.0f, -70133.0f, -160933.0f, -128962.0f },
    { 20, "ses_HUB_D", 1, 80204.0f, -101191.0f, 118686.0f, -139673.0f },
    { 3, "ses_DRA4", 7, 126088.0f, -110778.0f, -37989.0f, 53299.0f },
    { 6, "ses_DSS2", 7, 162209.0f, -261805.0f, -8611.0f, -90985.0f },
    { 15, "ses_DBC2", 6, 112469.0f, -276947.0f, -7.956e+04f, -84918.0f },
    { 21, "ses_HUB_E", 1, -3.934e+05f, 192368.0f, -355783.0f, 1.5475e+05f },
    { 4, "ses_ERA5", 7, -166332.0f, -1.857e+04f, -369392.0f, 184489.0f },
    { 7, "ses_ESS3", 6, -173468.0f, 156308.0f, -343063.0f, 325902.0f },
    { 10, "ses_EBA3", 2, -403927.0f, 1.5518e+05f, -472904.0f, 224157.0f },
    { 13, "ses_EHP3", 2, -366835.0f, 86593.0f, -419779.0f, 139538.0f },
    { 16, "ses_EBC3", 5, -474009.0f, 342568.0f, -331204.0f, 199763.0f }
};

tBESimDB cBELibrary::simDB[30] = {
    { 5, 1, { 2500, 1200, 500, 350, 200 }, 90 }, { 5, 2, { 2500, 1200, 500, 350, 200 }, 90 },
    { 5, 3, { 3000, 1300, 550, 400, 250 }, 90 }, { 6, 1, { 3500, 2000, 900, 700, 500 }, 75 },
    { 6, 2, { 4000, 2000, 900, 700, 500 }, 75 }, { 6, 3, { 4500, 2200, 950, 750, 550 }, 75 },
    { 7, 1, { 6500, 3900, 2250, 1400, 950 }, 60 }, { 7, 2, { 6000, 4000, 2200, 1400, 950 }, 60 },
    { 7, 3, { 7500, 4400, 2400, 1600, 980 }, 60 }, { 8, 1, { 600, 420, 200, 120, 50 }, 60 },
    { 8, 2, { 600, 420, 200, 120, 50 }, 60 }, { 8, 3, { 700, 520, 240, 140, 80 }, 60 },
    { 9, 1, { 900, 500, 300, 240, 140 }, 60 }, { 9, 2, { 900, 500, 300, 240, 140 }, 60 },
    { 9, 3, { 1200, 620, 450, 300, 200 }, 60 }, { 10, 1, { 1600, 1100, 800, 620, 450 }, 60 },
    { 10, 2, { 1600, 1100, 800, 620, 450 }, 60 }, { 10, 3, { 1800, 1200, 850, 650, 450 }, 60 },
    { 11, 1, { 1600, 950, 450, 300, 200 }, 120 }, { 11, 2, { 1600, 900, 450, 300, 200 }, 120 },
    { 11, 3, { 1800, 1200, 500, 400, 300 }, 120 }, { 12, 1, { 2200, 1700, 950, 750, 600 }, 120 },
    { 12, 2, { 2200, 1700, 950, 750, 600 }, 120 }, { 12, 3, { 2600, 1800, 1200, 750, 600 }, 120 },
    { 13, 1, { 5000, 3000, 2200, 1700, 1200 }, 150 }, { 13, 2, { 5000, 3000, 2200, 1700, 1200 }, 150 },
    { 13, 3, { 5400, 3400, 2600, 1800, 1200 }, 150 }, { 14, 1, { 0, 0, 0, 0, 0 }, 300 },
    { 15, 1, { 0, 0, 0, 0, 0 }, 300 }, { 16, 1, { 0, 0, 0, 0, 0 }, 300 }
};

tBEPeakDB cBELibrary::peakDB[18] = {
    { 6, 1, 800, 0, { 220, 508, 0, 0, 0 }, 50 }, { 6, 2, 760, 0, { 190, 478, 0, 0, 0 }, 100 },
    { 6, 3, 670, 0, { 177, 436, 0, 0, 0 }, 250 }, { 7, 1, 1140, 0, { 230, 530, 840, 0, 0 }, 200 },
    { 7, 2, 1075, 0, { 223, 509, 798, 0, 0 }, 400 }, { 7, 3, 970, 0, { 210, 480, 740, 0, 0 }, 750 },
    { 8, 1, 1800, 0, { 190, 470, 820, 1147, 1490 }, 250 }, { 8, 2, 1637, 0, { 179, 456, 778, 1085, 1376 }, 500 },
    { 8, 3, 1500, 0, { 175, 440, 680, 1000, 1280 }, 1000 }, { 9, 1, 1300, 720, { 550, 0, 0, 0, 0 }, 50 },
    { 9, 2, 3500, 720, { 1500, 0, 0, 0, 0 }, 100 }, { 9, 3, 7000, 720, { 2500, 0, 0, 0, 0 }, 250 },
    { 10, 1, 3500, 720, { 1500, 0, 0, 0, 0 }, 200 }, { 10, 2, 6000, 720, { 2350, 0, 0, 0, 0 }, 400 },
    { 10, 3, 8500, 720, { 3200, 0, 0, 0, 0 }, 750 }, { 11, 1, 10000, 2100, { 2000, 3500, 5000, 6500, 8000 }, 250 },
    { 11, 2, 14000, 2100, { 2500, 5000, 7500, 9800, 11500 }, 500 }, { 11, 3, 17500, 2100, { 2750, 6250, 8500, 12000, 15000 }, 1000 }
};

tBEPlatinumDB cBELibrary::platinumDB[20] = {
    { 0, 150 }, { 1, 150 }, { 2, 160 }, { 3, 165 }, { 4, 160 },
    { 5, 10000 }, { 6, 10000 }, { 7, 12000 }, { 8, 2000 }, { 9, 2000 },
    { 10, 2000 }, { 11, 7000 }, { 12, 8000 }, { 13, 9000 }, { 14, 165 },
    { 15, 195 }, { 16, 155 }, { 14, 4000 }, { 15, 5000 }, { 16, 6000 }
};

// The value each challenge type needs for its three levels.
short cBELibrary::highlightLevel[kMaxChallenges][3] = {
    { 2500, 12000, 30000 }, { 3, 5, 8 }, { 5, 8, 9 }, { 3, 6, 10 },
    { 5, 8, 10 }, { 5, 8, 10 }, { 1500, 5000, 10000 }, { 10, 20, 100 }
};

// The attribute levels loadData adds 5 to for each character's start (all zero in retail).
tBEStatDB kCharacterStartStatTable[10] = { { 0 } };

INCLUDE_ASM("be/belibrary", __10cBELibrary);
#ifdef SKIP_ASM
// Loads the game data, sets up the default high scores and creates every back-end interface.
cBELibrary::cBELibrary()
{
    loadData();
    memcpy(highScores, kHighScoresDefault, sizeof(highScores));

    cBENewRaceInterface::getThis();
    cBENewPlayerInterface::getThis();
    cBECharacterInterface::getThis();
    cBEStatInterface::getThis();
    cBEOptionInterface::getThis();
    cBESaveInterface::getThis();
    cBEBAGTInterface::getThis();
    cBENetworkInterface::getThis();
    cBEScoreInterface::getThis();
    cBEBoltInterface::getThis(); // one more interface that the PSP build doesn't have
    cBEMissionInterface::getThis();
    cBEEconInterface::getThis();
    cBEAggressionInterface::getThis();
    cBERewardInterface::getThis();
}
#endif

INCLUDE_ASM("be/belibrary", _$_10cBELibrary);
#ifdef SKIP_ASM
// Frees the back end interfaces.
cBELibrary::~cBELibrary()
{
    delete cBENewRaceInterface::instance;
    cBENewRaceInterface::instance = 0;
    delete cBENewPlayerInterface::instance;
    cBENewPlayerInterface::instance = 0;
    delete cBECharacterInterface::instance;
    cBECharacterInterface::instance = 0;
    delete cBEStatInterface::instance;
    cBEStatInterface::instance = 0;
    delete cBEOptionInterface::instance;
    cBEOptionInterface::instance = 0;
    cBESaveInterface::purgeInterface();
    delete cBEBAGTInterface::instance;
    cBEBAGTInterface::instance = 0;
    delete cBENetworkInterface::instance;
    cBENetworkInterface::instance = 0;
    delete cBEScoreInterface::instance;
    cBEScoreInterface::instance = 0;
    delete cBEBoltInterface::instance;
    cBEBoltInterface::instance = 0;
    delete cBEMissionInterface::instance;
    cBEMissionInterface::instance = 0;
    delete cBEEconInterface::instance;
    cBEEconInterface::instance = 0;
    delete cBEAggressionInterface::instance;
    cBEAggressionInterface::instance = 0;
    delete cBERewardInterface::instance;
    cBERewardInterface::instance = 0;
}
#endif

INCLUDE_ASM("be/belibrary", newProfile__10cBELibraryc);
#ifdef SKIP_ASM
// Clears the player, gives it the localised default name and resets its careers and the interface copies.
void cBELibrary::newProfile(char index)
{
    cBEPlayerDB* player = &playerDB[index];
    memset(player, 0, sizeof(cBEPlayerDB));
    player->iUseDualShock = 1;
    player->cCharacterID = 4;
    char format[64];
    strcpy(format, SSXApp->FELocale->getString("kT_MEMPlayerName"));
    sprintf(player->strUserName, format, index + 1);
    profileLib[index].charProfile[0].initAll(1);
    cBENewPlayerInterface::getThis()->discard();
    cBEStatInterface::getThis()->discard();
    cBEBAGTInterface::getThis()->discard();
}
#endif

INCLUDE_ASM("be/belibrary", loadData__10cBELibrary);
#ifdef SKIP_ASM
// The back end's tables as a new game has them.
void cBELibrary::loadData()
{
    int i;

    gBoltDB.load();
    cBELibrary::rewardDB.init(false);

    memset(&raceDB, 0, sizeof(raceDB));
    for (i = 0; i < 6; i++) {
        raceDB.playerID[i] = i;
        raceDB.riderID[i] = i;
    }

    memset(playerDB, 0, 6 * sizeof(cBEPlayerDB));
    for (i = 0; i < 6; i++) {
        playerDB[i].strUserName[0] = 0;
        playerDB[i].iUseDualShock = 1;
        playerDB[i].cCharacterID = 4;
    }

    char* data = FILE_load("data/be/charDB.dbl", 0x100);
    // An int local: a constant size would give an inline block copy.
    int size = 10 * sizeof(tBECharacterDB);
    memcpy(characterDB, data, size);
    delete[] data;

    for (i = 0; i < 10; i++) {
        statDefault[i].eCharacterID = i;
        statDefault[i].start.cSpeed = kCharacterStartStatTable[i].cSpeed + 5;
        statDefault[i].start.cAccel = kCharacterStartStatTable[i].cAccel + 5;
        statDefault[i].start.cTrick = kCharacterStartStatTable[i].cTrick + 5;
        statDefault[i].start.cEdging = kCharacterStartStatTable[i].cEdging + 5;
        statDefault[i].start.cSpin = kCharacterStartStatTable[i].cSpin + 5;
        statDefault[i].start.cToughness = kCharacterStartStatTable[i].cToughness + 5;
        statDefault[i].start.cStability = kCharacterStartStatTable[i].cStability + 5;
        statDefault[i].cMaxAccel = 11;
        statDefault[i].cMaxEdging = 11;
        statDefault[i].cMaxSpeed = 11;
        statDefault[i].cMaxSpin = 11;
        statDefault[i].cMaxStability = 11;
        statDefault[i].cMaxToughness = 11;
        statDefault[i].cMaxTrick = 11;
    }

    memset(&cBELibrary::optionDB, 0, sizeof(cBELibrary::optionDB));
    for (int profile = 0; profile < 3; profile++) {
        profileLib[profile].charProfile[0].initAll(1);
    }

    // From 35 on, the entries are listed in the order retail stores them.
    grabPointsDB[0].pointsPerGrab = 0;
    grabPointsDB[0].pointsPerSec = 0;
    grabPointsDB[3].pointsPerGrab = 200;
    grabPointsDB[3].pointsPerSec = 400;
    grabPointsDB[4].pointsPerGrab = 200;
    grabPointsDB[4].pointsPerSec = 400;
    grabPointsDB[5].pointsPerGrab = 200;
    grabPointsDB[5].pointsPerSec = 400;
    grabPointsDB[6].pointsPerGrab = 200;
    grabPointsDB[6].pointsPerSec = 400;
    grabPointsDB[7].pointsPerGrab = 250;
    grabPointsDB[7].pointsPerSec = 400;
    grabPointsDB[8].pointsPerGrab = 250;
    grabPointsDB[8].pointsPerSec = 400;
    grabPointsDB[9].pointsPerGrab = 250;
    grabPointsDB[9].pointsPerSec = 400;
    grabPointsDB[10].pointsPerGrab = 300;
    grabPointsDB[10].pointsPerSec = 400;
    grabPointsDB[11].pointsPerGrab = 300;
    grabPointsDB[11].pointsPerSec = 400;
    grabPointsDB[12].pointsPerGrab = 300;
    grabPointsDB[12].pointsPerSec = 400;
    grabPointsDB[13].pointsPerGrab = 300;
    grabPointsDB[13].pointsPerSec = 400;
    grabPointsDB[14].pointsPerGrab = 350;
    grabPointsDB[14].pointsPerSec = 400;
    grabPointsDB[15].pointsPerGrab = 300;
    grabPointsDB[15].pointsPerSec = 400;
    grabPointsDB[16].pointsPerGrab = 300;
    grabPointsDB[16].pointsPerSec = 400;
    grabPointsDB[17].pointsPerGrab = 300;
    grabPointsDB[17].pointsPerSec = 400;
    grabPointsDB[19].pointsPerGrab = 200;
    grabPointsDB[19].pointsPerSec = 500;
    grabPointsDB[20].pointsPerGrab = 200;
    grabPointsDB[20].pointsPerSec = 500;
    grabPointsDB[21].pointsPerGrab = 200;
    grabPointsDB[21].pointsPerSec = 500;
    grabPointsDB[22].pointsPerGrab = 200;
    grabPointsDB[22].pointsPerSec = 500;
    grabPointsDB[23].pointsPerGrab = 200;
    grabPointsDB[23].pointsPerSec = 500;
    grabPointsDB[24].pointsPerGrab = 200;
    grabPointsDB[24].pointsPerSec = 500;
    grabPointsDB[25].pointsPerGrab = 200;
    grabPointsDB[25].pointsPerSec = 500;
    grabPointsDB[26].pointsPerGrab = 200;
    grabPointsDB[26].pointsPerSec = 500;
    grabPointsDB[27].pointsPerGrab = 200;
    grabPointsDB[27].pointsPerSec = 500;
    grabPointsDB[28].pointsPerGrab = 200;
    grabPointsDB[28].pointsPerSec = 500;
    grabPointsDB[29].pointsPerGrab = 200;
    grabPointsDB[29].pointsPerSec = 500;
    grabPointsDB[30].pointsPerGrab = 200;
    grabPointsDB[30].pointsPerSec = 500;
    grabPointsDB[31].pointsPerGrab = 200;
    grabPointsDB[31].pointsPerSec = 500;
    grabPointsDB[32].pointsPerGrab = 200;
    grabPointsDB[32].pointsPerSec = 500;
    grabPointsDB[33].pointsPerGrab = 200;
    grabPointsDB[33].pointsPerSec = 500;
    grabPointsDB[41].pointsPerGrab = 1000;
    grabPointsDB[41].pointsPerSec = 3000;
    grabPointsDB[43].pointsPerGrab = 2000;
    grabPointsDB[43].pointsPerSec = 3000;
    grabPointsDB[45].pointsPerGrab = 2500;
    grabPointsDB[45].pointsPerSec = 3000;
    grabPointsDB[42].pointsPerGrab = 1000;
    grabPointsDB[42].pointsPerSec = 3000;
    grabPointsDB[44].pointsPerGrab = 2000;
    grabPointsDB[44].pointsPerSec = 3000;
    grabPointsDB[46].pointsPerGrab = 2500;
    grabPointsDB[46].pointsPerSec = 3000;
    grabPointsDB[47].pointsPerGrab = 1000;
    grabPointsDB[47].pointsPerSec = 3000;
    grabPointsDB[49].pointsPerGrab = 2000;
    grabPointsDB[49].pointsPerSec = 3000;
    grabPointsDB[51].pointsPerGrab = 2500;
    grabPointsDB[51].pointsPerSec = 3000;
    grabPointsDB[48].pointsPerGrab = 1000;
    grabPointsDB[48].pointsPerSec = 3000;
    grabPointsDB[50].pointsPerGrab = 2000;
    grabPointsDB[50].pointsPerSec = 3000;
    grabPointsDB[52].pointsPerGrab = 2500;
    grabPointsDB[52].pointsPerSec = 3000;
    grabPointsDB[53].pointsPerGrab = 1000;
    grabPointsDB[53].pointsPerSec = 3000;
    grabPointsDB[55].pointsPerGrab = 2000;
    grabPointsDB[55].pointsPerSec = 3000;
    grabPointsDB[57].pointsPerGrab = 2500;
    grabPointsDB[57].pointsPerSec = 3000;
    grabPointsDB[54].pointsPerGrab = 1000;
    grabPointsDB[54].pointsPerSec = 3000;
    grabPointsDB[56].pointsPerGrab = 2000;
    grabPointsDB[56].pointsPerSec = 3000;
    grabPointsDB[58].pointsPerGrab = 2500;
    grabPointsDB[58].pointsPerSec = 3000;
    grabPointsDB[35].pointsPerGrab = 1000;
    grabPointsDB[35].pointsPerSec = 3000;
    grabPointsDB[37].pointsPerGrab = 2000;
    grabPointsDB[37].pointsPerSec = 3000;
    grabPointsDB[39].pointsPerGrab = 2500;
    grabPointsDB[39].pointsPerSec = 3000;
    grabPointsDB[36].pointsPerGrab = 1000;
    grabPointsDB[36].pointsPerSec = 3000;
    grabPointsDB[38].pointsPerGrab = 2000;
    grabPointsDB[38].pointsPerSec = 3000;
    grabPointsDB[40].pointsPerGrab = 2500;
    grabPointsDB[40].pointsPerSec = 3000;
    grabPointsDB[65].pointsPerGrab = 1000;
    grabPointsDB[65].pointsPerSec = 3000;
    grabPointsDB[67].pointsPerGrab = 2000;
    grabPointsDB[67].pointsPerSec = 3000;
    grabPointsDB[69].pointsPerGrab = 2500;
    grabPointsDB[69].pointsPerSec = 3000;
    grabPointsDB[66].pointsPerGrab = 1000;
    grabPointsDB[66].pointsPerSec = 3000;
    grabPointsDB[68].pointsPerGrab = 2000;
    grabPointsDB[68].pointsPerSec = 3000;
    grabPointsDB[70].pointsPerGrab = 2500;
    grabPointsDB[70].pointsPerSec = 3000;
    grabPointsDB[59].pointsPerGrab = 1000;
    grabPointsDB[59].pointsPerSec = 3000;
    grabPointsDB[61].pointsPerGrab = 2000;
    grabPointsDB[61].pointsPerSec = 3000;
    grabPointsDB[63].pointsPerGrab = 2500;
    grabPointsDB[63].pointsPerSec = 3000;
    grabPointsDB[60].pointsPerGrab = 1000;
    grabPointsDB[60].pointsPerSec = 3000;
    grabPointsDB[62].pointsPerGrab = 2000;
    grabPointsDB[62].pointsPerSec = 3000;
    grabPointsDB[64].pointsPerGrab = 2500;
    grabPointsDB[64].pointsPerSec = 3000;
    grabPointsDB[71].pointsPerGrab = 3000;
    grabPointsDB[71].pointsPerSec = 4000;
    grabPointsDB[72].pointsPerGrab = 3000;
    grabPointsDB[72].pointsPerSec = 4000;
    grabPointsDB[73].pointsPerGrab = 3000;
    grabPointsDB[73].pointsPerSec = 4000;
    grabPointsDB[74].pointsPerGrab = 3000;
    grabPointsDB[74].pointsPerSec = 4000;
    grabPointsDB[75].pointsPerGrab = 3000;
    grabPointsDB[75].pointsPerSec = 4000;
    grabPointsDB[76].pointsPerGrab = 3000;
    grabPointsDB[76].pointsPerSec = 4000;
    grabPointsDB[77].pointsPerGrab = 3000;
    grabPointsDB[77].pointsPerSec = 4000;
    grabPointsDB[78].pointsPerGrab = 3000;
    grabPointsDB[78].pointsPerSec = 4000;
    grabPointsDB[79].pointsPerGrab = 3000;
    grabPointsDB[79].pointsPerSec = 4000;
    grabPointsDB[80].pointsPerGrab = 3000;
    grabPointsDB[80].pointsPerSec = 4000;
    grabPointsDB[81].pointsPerGrab = 5000;
    grabPointsDB[81].pointsPerSec = 5000;
    grabPointsDB[82].pointsPerGrab = 5000;
    grabPointsDB[82].pointsPerSec = 5000;
    grabPointsDB[83].pointsPerGrab = 5000;
    grabPointsDB[83].pointsPerSec = 5000;
    grabPointsDB[84].pointsPerGrab = 5000;
    grabPointsDB[84].pointsPerSec = 5000;
}
#endif

INCLUDE_ASM("be/belibrary", debugReloadData__10cBELibrary);
#ifdef SKIP_ASM
// The PSP name; the PS2 retail build compiles the reload out.
void cBELibrary::debugReloadData() {}
#endif

INCLUDE_ASM("be/belibrary", getCharacterID__10cBELibraryi);
#ifdef SKIP_ASM
int cBELibrary::getCharacterID(int rider)
{
    return playerDB[raceDB.playerID[rider]].cCharacterID;
}
#endif

INCLUDE_ASM("be/belibrary", getCheatCharacterID__10cBELibraryi);
#ifdef SKIP_ASM
int cBELibrary::getCheatCharacterID(int rider)
{
    return playerDB[raceDB.playerID[rider]].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/belibrary", getProfileIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The profile a rider plays on: 0 or 1 for a human, 2 for a computer rider (no controller).
int cBELibrary::getProfileIndex(int rider)
{
    cBEPlayerDB& player = playerDB[raceDB.playerID[rider]];
    if (player.iControllerID == -1) {
        return 2;
    }
    return player.iHumanID;
}
#endif

INCLUDE_ASM("be/belibrary", getRiderIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The rider slot played by the given profile, or -1 when no rider uses it.
int cBELibrary::getRiderIndex(int profile)
{
    const int* playerID = raceDB.playerID;
    for (int i = 0; i < 6; i++) {
        if (playerDB[playerID[i]].iHumanID == profile) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/belibrary", func_0014A180__Fv);
#ifdef SKIP_ASM
void func_0014A180() {}
#endif

INCLUDE_ASM("be/belibrary", writeToData__10cBELibraryPv);
#ifdef SKIP_ASM
// The save data: the race setup, the players, the first two players' careers, the third career row and the
// rules, packed one after another.
void cBELibrary::writeToData(void* data)
{
    char* out = static_cast<char*>(data);
    int idx;

    memcpy(out, &raceDB, sizeof(raceDB));
    out += sizeof(raceDB);
    memcpy(out, playerDB, 6 * sizeof(cBEPlayerDB));
    out += 6 * sizeof(cBEPlayerDB);
    idx = playerDB[0].cCharacterID;
    memcpy(out, &profileLib[0].charProfile[idx], sizeof(cBEProfileLib));
    out += sizeof(cBEProfileLib);
    idx = playerDB[1].cCharacterID;
    if (idx >= 0) {
        memcpy(out, &profileLib[1].charProfile[idx], sizeof(cBEProfileLib));
        out += sizeof(cBEProfileLib);
    }
    memcpy(out, profileLib[2].charProfile, sizeof(profileLib[2]));
    out += sizeof(profileLib[2]);
    memcpy(out, &cBERules::mRules, sizeof(cBERules::mRules));
}
#endif

INCLUDE_ASM("be/belibrary", readFromData__10cBELibraryPv);
#ifdef SKIP_ASM
// Loads what writeToData saved; each interface then drops its edits so that it picks up the new data.
void cBELibrary::readFromData(void* data)
{
    char* in = static_cast<char*>(data);
    cBEInterface* beInterface;
    int idx;

    memcpy(&raceDB, in, sizeof(raceDB));
    cBENewRaceInterface::getThis()->discard();
    in += sizeof(raceDB);
    memcpy(playerDB, in, 6 * sizeof(cBEPlayerDB));
    cBENewPlayerInterface::getThis()->discard();
    in += 6 * sizeof(cBEPlayerDB);
    idx = playerDB[0].cCharacterID;
    memcpy(&profileLib[0].charProfile[idx], in, sizeof(cBEProfileLib));
    in += sizeof(cBEProfileLib);
    idx = playerDB[1].cCharacterID;
    if (idx >= 0) {
        memcpy(&profileLib[1].charProfile[idx], in, sizeof(cBEProfileLib));
        in += sizeof(cBEProfileLib);
    }
    memcpy(profileLib[2].charProfile, in, sizeof(profileLib[2]));
    in += sizeof(profileLib[2]);
    memcpy(&cBERules::mRules, in, sizeof(cBERules::mRules));
    beInterface = cBEBAGTInterface::getThis();
    beInterface->discard();
    beInterface = cBEMissionInterface::getThis();
    beInterface->discard();
    beInterface = cBEScoreInterface::getThis();
    beInterface->discard();
    beInterface = cBEStatInterface::getThis();
    beInterface->discard();
}
#endif

INCLUDE_ASM("be/belibrary", getHighScoreTable__10cBELibraryii);
#ifdef SKIP_ASM
tBEHighScore* cBELibrary::getHighScoreTable(int location, int gameEvent)
{
    int type = getScoreType(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(gameEvent));
    return type != 26 ? highScores[type] : 0;
}
#endif

INCLUDE_ASM("be/belibrary", getScoreType__10cBELibrary13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
// One event and its score table slot.
struct tScoreTypeEntry {
    int event;
    int scoreType;
};

// Two {event, score table slot} entries for each location up to EBC3 (kScoreTypeMap: the PSP getScoreType's static).
extern const tScoreTypeEntry kScoreTypeMap[][2];

int cBELibrary::getScoreType(eBELocationID location, eBEGameEvent event)
{
    if (location > kLOCATION_EBC3) {
        return 26;
    }
    // Events 6 to 11 have slots 0 to 5 wherever they are (PS2 values; they differ from the PSP enum).
    int value = event;
    if (static_cast<unsigned int>(value - 6) < 3) {
        return value - 6;
    }
    if (static_cast<unsigned int>(value - 9) < 3) {
        return value - 6;
    }
    const tScoreTypeEntry* row = kScoreTypeMap[location];
    for (int i = 0; i < 2; i++) {
        if (row[i].event == event) {
            return row[i].scoreType;
        }
    }
    return 26;
}
#endif

INCLUDE_RODATA("be/belibrary", D_0045A2E0);

INCLUDE_RODATA("be/belibrary", kScoreTypeMap);
#ifdef SKIP_ASM
const tScoreTypeEntry kScoreTypeMap[kLOCATION_EBC3 + 1][2] = {
    {{0, 12}, {14, 26}},
    {{0, 13}, {14, 26}},
    {{0, 14}, {14, 26}},
    {{0, 15}, {14, 26}},
    {{0, 16}, {14, 26}},
    {{1, 17}, {14, 26}},
    {{1, 18}, {14, 26}},
    {{1, 19}, {14, 26}},
    {{3, 20}, {14, 26}},
    {{3, 21}, {14, 26}},
    {{3, 22}, {14, 26}},
    {{2, 23}, {14, 26}},
    {{2, 24}, {14, 26}},
    {{2, 25}, {14, 26}},
    {{4, 6}, {5, 7}},
    {{4, 8}, {5, 9}},
    {{4, 10}, {5, 11}},
};
#endif

