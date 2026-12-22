// descriptive file name: no SSX build or EA reference names the DTS encoder's file (the PSP has no DTS code; the
// NASCAR 2005, FIFA 2005, MOH, GoldenEye and NFL Street 2 GameCube symbols and NFS Most Wanted have none either).
// SNDSYS_linkdtsencoder and the DTSENC_* functions, between snd/cmn/sexithndl and the PS2 driver in retail. -G0 like
// src/snd/. C: compiled as C++ (tried 2026-12-12), 8 functions stop matching (DTSENC_dmatospr/dmafromspr grow from 192
// to 236 bytes; filterblock, init, packscales40/51, encodeframe, transform8 change too), so the C front end built it.
#include "common.h"

// The encoder's per-channel block (0x1C bytes).
typedef struct {
    /* 0x00 */ int* Unknown00;              // the filter history (snddtsbitpos->Unknown04 words)
    /* 0x04 */ unsigned char Unknown04[24]; // a 7-bit scale factor index per band
} tChannel;

// The encoder state (0x98 bytes; snddtsbitpos points at it).
typedef struct {
    /* 0x00 */ unsigned char Unknown00;  // the mode (1: 4 channels, 2: 5.1)
    /* 0x01 */ unsigned char Unknown01;  // the number of channels
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ unsigned short Unknown04; // the filter length (0xE0, 0x160 or 0x1E0 by quality)
    /* 0x06 */ unsigned short Unknown06; // the output bit position
    /* 0x08 */ unsigned char* Unknown08; // the output frame
    /* 0x0C */ float Unknown0C[24];       // a weight per band
    /* 0x6C */ int Unknown6C[6];         // the LFE decimation filter's history
    /* 0x84 */ tChannel* Unknown84[5];   // per channel
} tUnknown0050AC68;

// The work area (snddtsstate points at it; in the scratchpad when it can be).
typedef struct {
    /* 0x000 */ char Unknown000[0x600];          // 24 bands of 16 samples
    /* 0x600 */ char Unknown600[0x200];          // two work blocks the transform passes bounce between
    /* 0x800 */ char Unknown800[0x200];
    /* 0xA00 */ unsigned short UnknownA00[16];   // the codes of one band
    /* 0xA20 */ char* UnknownA20;                // the line buffer, then the band peaks
    /* 0xA24 */ char* UnknownA24;                // the window table
    /* 0xA28 */ char* UnknownA28;                // the transform tables
    /* 0xA2C */ char* UnknownA2C;
    /* 0xA30 */ char* UnknownA30;
    /* 0xA34 */ char* UnknownA34;
    /* 0xA38 */ char* UnknownA38;
    /* 0xA3C */ unsigned char UnknownA3C;        // the work area is in the scratchpad
} tUnknown0050AC6C;

typedef struct { float lanes[4]; } __attribute__((aligned(16))) tV4;
typedef struct { int w[4]; } __attribute__((aligned(16))) tV4Int;

// The encoder's hooks, which SNDSYS_linkdtsencoder fills in (declared as in snd.h, which is C++ only).
extern int (*snddtsgetsizes)(int mode, int quality, int* stateSize, int* workSize);
extern int (*snddtsinit)(int mode, int quality, char* state);
extern int (*snddtsencode)(int* data, int output, char* work);

// The unit's .bss (retail has both in it, at 0x0050AC68 and 0x0050AC6C, so they are file statics).
#ifdef SKIP_ASM
static tUnknown0050AC68* snddtsbitpos;
static tUnknown0050AC6C* snddtsstate;
#endif
// The encoder's tables (in .data: DTSENC_init rewrites snddtsbandlevels).
float snddtsbandcos[24] = {
    0.500150621f, 0.501358449f, 0.50378871f, 0.507471144f, 0.51245147f, 0.518792689f, 0.526577294f, 0.535909832f,
    0.546920419f, 0.559769809f, 0.574655175f, 0.591818511f, 0.611557364f, 0.634238958f, 0.660319805f, 0.690372109f,
    0.725120544f, 0.765494168f, 0.812702119f, 0.868344724f, 0.934583604f, 1.01440823f, 1.11207163f, 1.23383272f,
};
// The scale factor table.
int snddtsscalefactors[136] = {
    1, 1, 2, 2, 2, 2, 3, 3, 3, 4, 4, 5,
    6, 7, 7, 8, 10, 11, 12, 14, 16, 18, 20, 23,
    26, 30, 34, 38, 44, 50, 56, 64, 72, 82, 93, 106,
    120, 136, 155, 176, 200, 226, 257, 292, 331, 376, 427, 484,
    550, 624, 708, 804, 912, 1035, 1175, 1334, 1514, 1718, 1950, 2213,
    2512, 2851, 3236, 3673, 4169, 4732, 5370, 6095, 6918, 7852, 8913, 10116,
    11482, 13032, 14791, 16788, 19055, 21627, 24547, 27861, 31623, 35892, 40738, 46238,
    52481, 59566, 67608, 76736, 87096, 98855, 112202, 127350, 144544, 164059, 186209, 211349,
    239883, 272270, 309030, 350752, 398107, 451856, 512861, 582103, 660693, 749894, 851138, 966051,
    1096478, 1244515, 1412538, 1603245, 1819701, 2065380, 2344229, 2660725, 3019952, 3427678, 3890451, 4415704,
    5011872, 5688529, 6456542, 7328245, 8317638, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
// The transform tables (DMAed to the scratchpad with the band levels after them).
float snddtscos4[4] = {
    0.707106769f, 1.30656302f, 0.541196108f, 0.0f,
};
float snddtscos8[8] = {
    0.509795606f, 0.601344883f, 0.899976194f, 2.56291556f, 0.541196108f, 1.30656302f, 0.0f, 0.0f,
};
float snddtscos16[12] = {
    0.502419293f, 0.522498608f, 0.566944063f, 0.646821797f, 0.788154602f, 1.06067765f, 1.72244716f, 5.10114861f,
    0.509795606f, 0.601344883f, 0.899976194f, 2.56291556f,
};
float snddtscos32[24] = {
    0.50060302f, 0.505470932f, 0.515447319f, 0.531042576f, 0.553103924f, 0.582934976f, 0.622504115f, 0.674808323f,
    0.744536281f, 0.839349627f, 0.972568214f, 1.16943991f, 1.4841646f, 2.05778098f, 3.40760851f, 10.1900082f,
    0.502419293f, 0.522498608f, 0.566944063f, 0.646821797f, 0.788154602f, 1.06067765f, 1.72244716f, 5.10114861f,
};
// A level per band, set from snddtsbandcos by DTSENC_init.
float snddtsbandlevels[48] = {
    45.4685783f, 45.5783806f, 45.7993164f, 46.1340828f, 46.5868454f, 47.1633224f, 15.0450287f, 15.3116722f,
    15.6262598f, 15.9933844f, 16.4186783f, 16.9090595f, 17.4730244f, 18.121069f, 3.47536635f, 3.63353634f,
    3.8164227f, 4.02891541f, 4.27737808f, 4.57023382f, 4.91885948f, 5.33898926f, 5.85300684f, 6.49385452f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
// The QMF window tables, one per quality (0xE0, 0x160 and 0x1E0 tap filters).
float snddtsqmfwindow0[256] = {
    -0.000110607565f, -0.000110595436f, -0.000110616653f, -0.000115579533f, -0.000125009698f, -0.000138526157f, -0.000155853588f, -0.000176752103f,
    -0.000201052957f, -0.000228629928f, -0.000259369379f, -0.000293195539f, -0.000330034789f, -0.000369815069f, -0.000412490597f, -0.000457995484f,
    -0.000506141048f, -0.000557899417f, -0.000609896437f, -0.000666927197f, -0.000725958904f, -0.000786703022f, -0.000849415082f, -0.000914225413f,
    -0.000981079531f, -0.00104977156f, -0.00112004671f, -0.00119164679f, -0.00126429612f, -0.00133773556f, -0.0014117019f, -0.00148589746f,
    -0.00156003807f, -0.00163384457f, -0.00170675793f, -0.00177911483f, -0.00184934377f, -0.00191810459f, -0.00198479975f, -0.00204871385f,
    -0.00210941606f, -0.00216658134f, -0.00221984647f, -0.00226873695f, -0.0023127289f, -0.00235131546f, -0.00238399324f, -0.00241028727f,
    -0.00242975214f, -0.00244190427f, -0.00244627008f, -0.00244246167f, -0.00242975703f, -0.00240816921f, -0.00237671519f, -0.00233518379f,
    -0.00228328048f, -0.00222048908f, -0.00214635138f, -0.00206053024f, -0.00196276093f, -0.00185274647f, -0.00173015601f, -0.00159470784f,
    0.00144615606f, 0.00128429744f, 0.00110901229f, 0.000920168881f, 0.000717642077f, 0.000501480885f, 0.000271428085f, 2.77979016e-05f,
    -0.000229547237f, -0.000500524999f, -0.000784868316f, -0.00108237856f, -0.00139287626f, -0.00171611179f, -0.002051719f, -0.00239929184f,
    -0.00275844755f, -0.00312875258f, -0.00350971241f, -0.00390081084f, -0.00430141995f, -0.00471090246f, -0.00512865558f, -0.00555386906f,
    -0.00598600041f, -0.00642412854f, -0.00686748186f, -0.00731530739f, -0.00776669756f, -0.00822072383f, -0.00867649354f, -0.00913313311f,
    -0.0095896991f, -0.0100451829f, -0.0104986196f, -0.0109490519f, -0.011395474f, -0.0118369311f, -0.0122723961f, -0.0127008399f,
    -0.0131213507f, -0.0135328546f, -0.0139345117f, -0.0143253263f, -0.0147043206f, -0.0150706386f, -0.0154233947f, -0.0157617014f,
    -0.016084699f, -0.0163916349f, -0.0166817941f, -0.0169544071f, -0.0172087681f, -0.0174442865f, -0.0176603235f, -0.0178563818f,
    -0.0180319585f, -0.0181865525f, -0.0183198359f, -0.0184313841f, -0.0185209997f, -0.0185884386f, -0.0186334625f, -0.0186561123f,
    0.0186561123f, 0.0186334625f, 0.0185884386f, 0.0185209997f, 0.0184313841f, 0.0183198359f, 0.0181865525f, 0.0180319585f,
    0.0178563818f, 0.0176603235f, 0.0174442865f, 0.0172087681f, 0.0169544071f, 0.0166817941f, 0.0163916349f, 0.016084699f,
    0.0157617014f, 0.0154233947f, 0.0150706386f, 0.0147043206f, 0.0143253263f, 0.0139345117f, 0.0135328546f, 0.0131213507f,
    0.0127008399f, 0.0122723961f, 0.0118369311f, 0.011395474f, 0.0109490519f, 0.0104986196f, 0.0100451829f, 0.0095896991f,
    0.00913313311f, 0.00867649354f, 0.00822072383f, 0.00776669756f, 0.00731530739f, 0.00686748186f, 0.00642412854f, 0.00598600041f,
    0.00555386906f, 0.00512865558f, 0.00471090246f, 0.00430141995f, 0.00390081084f, 0.00350971241f, 0.00312875258f, 0.00275844755f,
    0.00239929184f, 0.002051719f, 0.00171611179f, 0.00139287626f, 0.00108237856f, 0.000784868316f, 0.000500524999f, 0.000229547237f,
    -2.77979016e-05f, -0.000271428085f, -0.000501480885f, -0.000717642077f, -0.000920168881f, -0.00110901229f, -0.00128429744f, -0.00144615606f,
    0.00159470784f, 0.00173015601f, 0.00185274647f, 0.00196276093f, 0.00206053024f, 0.00214635138f, 0.00222048908f, 0.00228328048f,
    0.00233518379f, 0.00237671519f, 0.00240816921f, 0.00242975703f, 0.00244246167f, 0.00244627008f, 0.00244190427f, 0.00242975214f,
    0.00241028727f, 0.00238399324f, 0.00235131546f, 0.0023127289f, 0.00226873695f, 0.00221984647f, 0.00216658134f, 0.00210941606f,
    0.00204871385f, 0.00198479975f, 0.00191810459f, 0.00184934377f, 0.00177911483f, 0.00170675793f, 0.00163384457f, 0.00156003807f,
    0.00148589746f, 0.0014117019f, 0.00133773556f, 0.00126429612f, 0.00119164679f, 0.00112004671f, 0.00104977156f, 0.000981079531f,
    0.000914225413f, 0.000849415082f, 0.000786703022f, 0.000725958904f, 0.000666927197f, 0.000609896437f, 0.000557899417f, 0.000506141048f,
    0.000457995484f, 0.000412490597f, 0.000369815069f, 0.000330034789f, 0.000293195539f, 0.000259369379f, 0.000228629928f, 0.000201052957f,
    0.000176752103f, 0.000155853588f, 0.000138526157f, 0.000125009698f, 0.000115579533f, 0.000110616653f, 0.000110595436f, 0.000110607565f,
};
float snddtsqmfwindow1[384] = {
    1.39085369e-05f, 1.47808296e-05f, 1.55397847e-05f, 1.61590724e-05f, 1.66175687e-05f, 1.68913029e-05f, 1.69549076e-05f, 1.67876678e-05f,
    1.63651948e-05f, 1.56621554e-05f, 1.46549819e-05f, 1.3320413e-05f, 1.16345855e-05f, 9.57056818e-06f, 7.09975757e-06f, 4.19589333e-06f,
    8.35207629e-07f, -3.00420061e-06f, -7.34384912e-06f, -1.22020965e-05f, -1.75964742e-05f, -2.3546545e-05f, -3.00727315e-05f, -3.71949536e-05f,
    -4.49240579e-05f, -5.32539416e-05f, -6.21795334e-05f, -7.17087969e-05f, -8.18739427e-05f, -9.26752618e-05f, -0.00010399997f, -0.000115971743f,
    -0.000128482643f, -0.000141548197f, -0.000155129688f, -0.000169196472f, -0.000183718701f, -0.000198650683f, -0.00021394463f, -0.000229547237f,
    -0.000245399773f, -0.000261441543f, -0.000277602521f, -0.000293808029f, -0.000309979543f, -0.000326034031f, -0.000341879495f, -0.000357417768f,
    -0.000372551469f, -0.000387176522f, -0.000401190569f, -0.000414480135f, -0.000426922954f, -0.000438398332f, -0.000448792067f, -0.000457976479f,
    -0.000465829158f, -0.00047221256f, -0.000477003923f, -0.000480077142f, -0.000481292635f, -0.000480546034f, -0.000477653171f, -0.000472573796f,
    0.000465184305f, 0.000455306174f, 0.000442861172f, 0.00042774115f, 0.000409856817f, 0.000389101799f, 0.000365394895f, 0.00033866227f,
    0.000308846706f, 0.000275890401f, 0.000239749061f, 0.000200388778f, 0.000157794188f, 0.000111963884f, 6.29021306e-05f, 1.06372117e-05f,
    -4.47912207e-05f, -0.000103326223f, -0.000164894605f, -0.000229407204f, -0.000296758662f, -0.000366814376f, -0.000439427153f, -0.000514446991f,
    -0.000591660209f, -0.000670919544f, -0.000751932617f, -0.000834500825f, -0.000918372185f, -0.00100324606f, -0.00108881888f, -0.00117478147f,
    -0.00126081135f, -0.001346556f, -0.00143164257f, -0.00151568314f, -0.00159828016f, -0.00167902489f, -0.00175749359f, -0.00183324818f,
    -0.00190583989f, -0.00197481015f, -0.0020396905f, -0.00210000621f, -0.00215527788f, -0.00220502424f, -0.00224876287f, -0.00228600902f,
    -0.00231627654f, -0.002339083f, -0.00235395576f, -0.00236042426f, -0.00235802704f, -0.00234642508f, -0.00232454808f, -0.0022933525f,
    -0.00225116243f, -0.00219788169f, -0.00213327049f, -0.00205702172f, -0.00196880987f, -0.00186831586f, -0.00175525004f, -0.00162935862f,
    0.00149042474f, 0.00133826933f, 0.00117275142f, 0.00099376787f, 0.000801251503f, 0.000595169666f, 0.000375523639f, 0.00014235347f,
    -0.000104259263f, -0.000364191568f, -0.000637278019f, -0.000923309068f, -0.00122203259f, -0.00153315777f, -0.00185635977f, -0.00219128258f,
    -0.0025375206f, -0.00289460411f, -0.00326197944f, -0.00363906613f, -0.00402555149f, -0.00442050816f, -0.00482345885f, -0.00523366546f,
    -0.00565041602f, -0.00607296126f, -0.00650051562f, -0.00693227304f, -0.00736740278f, -0.00780504849f, -0.00824433099f, -0.00868435111f,
    -0.00912419613f, -0.00956294034f, -0.00999964587f, -0.0104333656f, -0.0108631505f, -0.0112880468f, -0.0117071001f, -0.0121193565f,
    -0.0125238709f, -0.0129197072f, -0.01330595f, -0.0136816921f, -0.0140460366f, -0.014398111f, -0.0147370743f, -0.015062117f,
    -0.0153724449f, -0.015667282f, -0.0159459393f, -0.0162076987f, -0.0164519418f, -0.0166780334f, -0.0168854259f, -0.0170735996f,
    -0.0172420833f, -0.0173904505f, -0.0175183285f, -0.0176253971f, -0.0177113693f, -0.017776072f, -0.0178192742f, -0.0178410038f,
    0.0178410038f, 0.0178192742f, 0.017776072f, 0.0177113693f, 0.0176253971f, 0.0175183285f, 0.0173904505f, 0.0172420833f,
    0.0170735996f, 0.0168854259f, 0.0166780334f, 0.0164519418f, 0.0162076987f, 0.0159459393f, 0.015667282f, 0.0153724449f,
    0.015062117f, 0.0147370743f, 0.014398111f, 0.0140460366f, 0.0136816921f, 0.01330595f, 0.0129197072f, 0.0125238709f,
    0.0121193565f, 0.0117071001f, 0.0112880468f, 0.0108631505f, 0.0104333656f, 0.00999964587f, 0.00956294034f, 0.00912419613f,
    0.00868435111f, 0.00824433099f, 0.00780504849f, 0.00736740278f, 0.00693227304f, 0.00650051562f, 0.00607296126f, 0.00565041602f,
    0.00523366546f, 0.00482345885f, 0.00442050816f, 0.00402555149f, 0.00363906613f, 0.00326197944f, 0.00289460411f, 0.0025375206f,
    0.00219128258f, 0.00185635977f, 0.00153315777f, 0.00122203259f, 0.000923309068f, 0.000637278019f, 0.000364191568f, 0.000104259263f,
    -0.00014235347f, -0.000375523639f, -0.000595169666f, -0.000801251503f, -0.00099376787f, -0.00117275142f, -0.00133826933f, -0.00149042474f,
    0.00162935862f, 0.00175525004f, 0.00186831586f, 0.00196880987f, 0.00205702172f, 0.00213327049f, 0.00219788169f, 0.00225116243f,
    0.0022933525f, 0.00232454808f, 0.00234642508f, 0.00235802704f, 0.00236042426f, 0.00235395576f, 0.002339083f, 0.00231627654f,
    0.00228600902f, 0.00224876287f, 0.00220502424f, 0.00215527788f, 0.00210000621f, 0.0020396905f, 0.00197481015f, 0.00190583989f,
    0.00183324818f, 0.00175749359f, 0.00167902489f, 0.00159828016f, 0.00151568314f, 0.00143164257f, 0.001346556f, 0.00126081135f,
    0.00117478147f, 0.00108881888f, 0.00100324606f, 0.000918372185f, 0.000834500825f, 0.000751932617f, 0.000670919544f, 0.000591660209f,
    0.000514446991f, 0.000439427153f, 0.000366814376f, 0.000296758662f, 0.000229407204f, 0.000164894605f, 0.000103326223f, 4.47912207e-05f,
    -1.06372117e-05f, -6.29021306e-05f, -0.000111963884f, -0.000157794188f, -0.000200388778f, -0.000239749061f, -0.000275890401f, -0.000308846706f,
    -0.00033866227f, -0.000365394895f, -0.000389101799f, -0.000409856817f, -0.00042774115f, -0.000442861172f, -0.000455306174f, -0.000465184305f,
    0.000472573796f, 0.000477653171f, 0.000480546034f, 0.000481292635f, 0.000480077142f, 0.000477003923f, 0.00047221256f, 0.000465829158f,
    0.000457976479f, 0.000448792067f, 0.000438398332f, 0.000426922954f, 0.000414480135f, 0.000401190569f, 0.000387176522f, 0.000372551469f,
    0.000357417768f, 0.000341879495f, 0.000326034031f, 0.000309979543f, 0.000293808029f, 0.000277602521f, 0.000261441543f, 0.000245399773f,
    0.000229547237f, 0.00021394463f, 0.000198650683f, 0.000183718701f, 0.000169196472f, 0.000155129688f, 0.000141548197f, 0.000128482643f,
    0.000115971743f, 0.00010399997f, 9.26752618e-05f, 8.18739427e-05f, 7.17087969e-05f, 6.21795334e-05f, 5.32539416e-05f, 4.49240579e-05f,
    3.71949536e-05f, 3.00727315e-05f, 2.3546545e-05f, 1.75964742e-05f, 1.22020965e-05f, 7.34384912e-06f, 3.00420061e-06f, -8.35207629e-07f,
    -4.19589333e-06f, -7.09975757e-06f, -9.57056818e-06f, -1.16345855e-05f, -1.3320413e-05f, -1.46549819e-05f, -1.56621554e-05f, -1.63651948e-05f,
    -1.67876678e-05f, -1.69549076e-05f, -1.68913029e-05f, -1.66175687e-05f, -1.61590724e-05f, -1.55397847e-05f, -1.47808296e-05f, -1.39085369e-05f,
};
float snddtsqmfwindow2[512] = {
    -1.39019178e-07f, -1.69373862e-07f, -2.03067756e-07f, -2.40423844e-07f, -2.81814351e-07f, -3.27668914e-07f, -3.78475221e-07f, -4.34785534e-07f,
    -4.97227632e-07f, -5.66512085e-07f, -6.43432543e-07f, -7.28873943e-07f, -8.23816436e-07f, -9.29341695e-07f, -1.04663707e-06f, -1.1769996e-06f,
    -1.32184061e-06f, -1.48268111e-06f, -1.66115979e-06f, -1.859034e-06f, -2.07817175e-06f, -2.32055095e-06f, -2.58825753e-06f, -2.88347064e-06f,
    -3.20845902e-06f, -3.56557098e-06f, -3.957221e-06f, -4.38587904e-06f, -4.85405053e-06f, -5.3642525e-06f, -5.91899425e-06f, -6.52075596e-06f,
    -7.17196463e-06f, -7.87496083e-06f, -8.63196419e-06f, -9.44505064e-06f, -1.03161101e-05f, -1.12468088e-05f, -1.22385527e-05f, -1.32924397e-05f,
    -1.44092182e-05f, -1.5589243e-05f, -1.68324277e-05f, -1.81382038e-05f, -1.95054599e-05f, -2.09325044e-05f, -2.24170162e-05f, -2.39559886e-05f,
    -2.55456907e-05f, -2.7181617e-05f, -2.88584433e-05f, -3.05699868e-05f, -3.23091626e-05f, -3.40679399e-05f, -3.58373363e-05f, -3.76073476e-05f,
    -3.93669688e-05f, -4.11041256e-05f, -4.28057028e-05f, -4.44575126e-05f, -4.60443043e-05f, -4.75497691e-05f, -4.895655e-05f, -5.02462754e-05f,
    5.13995765e-05f, 5.23961207e-05f, 5.32146987e-05f, 5.38332388e-05f, 5.42289126e-05f, 5.43781971e-05f, 5.4256976e-05f, 5.38406384e-05f,
    5.31041842e-05f, 5.20223621e-05f, 5.05697935e-05f, 4.87211255e-05f, 4.64511795e-05f, 4.37351155e-05f, 4.05486207e-05f, 3.68680885e-05f,
    3.26707996e-05f, 2.79351552e-05f, 2.26408574e-05f, 1.67691378e-05f, 1.0302977e-05f, 3.22730671e-06f, -4.47063348e-06f, -1.28013062e-05f,
    -2.17724064e-05f, -3.13887358e-05f, -4.16519579e-05f, -5.25603646e-05f, -6.41086444e-05f, -7.62876662e-05f, -8.90842712e-05f, -0.000102481063f,
    -0.000116456213f, -0.000130983302f, -0.000146031132f, -0.000161563599f, -0.000177539536f, -0.000193912652f, -0.000210631377f, -0.000227638855f,
    -0.000244872877f, -0.00026226585f, -0.000279744912f, -0.000297231774f, -0.000314643024f, -0.000331890071f, -0.000348879374f, -0.000365512591f,
    -0.000381686754f, -0.000397294585f, -0.000412224705f, -0.000426362007f, -0.000439587981f, -0.000451781059f, -0.000462817203f, -0.000472570275f,
    -0.000480912335f, -0.000487714628f, -0.000492847757f, -0.000496182416f, -0.000497594476f, -0.000496948196f, -0.000494122854f, -0.00048899604f,
    0.000481449242f, 0.000471367879f, 0.000458642608f, 0.000443170109f, 0.000424853613f, 0.000403603772f, 0.000379339675f, 0.000351989438f,
    0.000321491127f, 0.00028779346f, 0.0002508568f, 0.000210653758f, 0.000167169972f, 0.000120404911f, 7.03725309e-05f, 1.71019801e-05f,
    -3.93618284e-05f, -9.89575565e-05f, -0.000161606979f, -0.000227214259f, -0.000295665959f, -0.000366830121f, -0.000440556381f, -0.000516675471f,
    -0.000594999001f, -0.000675319752f, -0.000757410948f, -0.000841027126f, -0.0009259035f, -0.0010117566f, -0.00109828461f, -0.00118516735f,
    -0.00127206743f, -0.00135863002f, -0.00144448422f, -0.00152924319f, -0.00161250553f, -0.00169385562f, -0.0017728653f, -0.00184909452f,
    -0.00192209252f, -0.00199139956f, -0.00205654721f, -0.00211706129f, -0.00217246218f, -0.00222226651f, -0.00226598931f, -0.00230314536f,
    -0.00233325106f, -0.00235582562f, -0.00237039407f, -0.00237648748f, -0.00237364718f, -0.00236142357f, -0.00233938079f, -0.00230709719f,
    -0.00226416788f, -0.00221020589f, -0.00214484497f, -0.00206774077f, -0.00197857269f, -0.00187704619f, -0.00176289433f, -0.00163587893f,
    0.00149579265f, 0.00134246028f, 0.00117574073f, 0.000995527371f, 0.000801750459f, 0.000594377343f, 0.000373413932f, 0.000138905642f,
    -0.000109062021f, -0.000370362599f, -0.000644828251f, -0.000932249415f, -0.00123237411f, -0.00154490897f, -0.00186951761f, -0.00220582238f,
    -0.00255340384f, -0.00291180168f, -0.00328051462f, -0.00365900295f, -0.00404668692f, -0.00444295024f, -0.00484714098f, -0.00525857089f,
    -0.00567651866f, -0.00610023364f, -0.00652893307f, -0.00696180761f, -0.00739802234f, -0.00783671904f, -0.00827701669f, -0.00871801935f,
    -0.00915881153f, -0.00959846564f, -0.0100360438f, -0.010470598f, -0.0109011773f, -0.011326829f, -0.0117465975f, -0.0121595338f,
    -0.0125646936f, -0.0129611418f, -0.0133479582f, -0.0137242349f, -0.0140890833f, -0.0144416336f, -0.0147810448f, -0.0151064973f,
    -0.0154172033f, -0.0157124065f, -0.0159913823f, -0.0162534472f, -0.0164979547f, -0.0167242941f, -0.0169319082f, -0.0171202756f,
    -0.017288927f, -0.0174374375f, -0.0175654348f, -0.0176726039f, -0.0177586582f, -0.0178233907f, -0.0178666376f, -0.0178882889f,
    0.0178882889f, 0.0178666376f, 0.0178233907f, 0.0177586582f, 0.0176726039f, 0.0175654348f, 0.0174374375f, 0.017288927f,
    0.0171202756f, 0.0169319082f, 0.0167242941f, 0.0164979547f, 0.0162534472f, 0.0159913823f, 0.0157124065f, 0.0154172033f,
    0.0151064973f, 0.0147810448f, 0.0144416336f, 0.0140890833f, 0.0137242349f, 0.0133479582f, 0.0129611418f, 0.0125646936f,
    0.0121595338f, 0.0117465975f, 0.011326829f, 0.0109011773f, 0.010470598f, 0.0100360438f, 0.00959846564f, 0.00915881153f,
    0.00871801935f, 0.00827701669f, 0.00783671904f, 0.00739802234f, 0.00696180761f, 0.00652893307f, 0.00610023364f, 0.00567651866f,
    0.00525857089f, 0.00484714098f, 0.00444295024f, 0.00404668692f, 0.00365900295f, 0.00328051462f, 0.00291180168f, 0.00255340384f,
    0.00220582238f, 0.00186951761f, 0.00154490897f, 0.00123237411f, 0.000932249415f, 0.000644828251f, 0.000370362599f, 0.000109062021f,
    -0.000138905642f, -0.000373413932f, -0.000594377343f, -0.000801750459f, -0.000995527371f, -0.00117574073f, -0.00134246028f, -0.00149579265f,
    0.00163587893f, 0.00176289433f, 0.00187704619f, 0.00197857269f, 0.00206774077f, 0.00214484497f, 0.00221020589f, 0.00226416788f,
    0.00230709719f, 0.00233938079f, 0.00236142357f, 0.00237364718f, 0.00237648748f, 0.00237039407f, 0.00235582562f, 0.00233325106f,
    0.00230314536f, 0.00226598931f, 0.00222226651f, 0.00217246218f, 0.00211706129f, 0.00205654721f, 0.00199139956f, 0.00192209252f,
    0.00184909452f, 0.0017728653f, 0.00169385562f, 0.00161250553f, 0.00152924319f, 0.00144448422f, 0.00135863002f, 0.00127206743f,
    0.00118516735f, 0.00109828461f, 0.0010117566f, 0.0009259035f, 0.000841027126f, 0.000757410948f, 0.000675319752f, 0.000594999001f,
    0.000516675471f, 0.000440556381f, 0.000366830121f, 0.000295665959f, 0.000227214259f, 0.000161606979f, 9.89575565e-05f, 3.93618284e-05f,
    -1.71019801e-05f, -7.03725309e-05f, -0.000120404911f, -0.000167169972f, -0.000210653758f, -0.0002508568f, -0.00028779346f, -0.000321491127f,
    -0.000351989438f, -0.000379339675f, -0.000403603772f, -0.000424853613f, -0.000443170109f, -0.000458642608f, -0.000471367879f, -0.000481449242f,
    0.00048899604f, 0.000494122854f, 0.000496948196f, 0.000497594476f, 0.000496182416f, 0.000492847757f, 0.000487714628f, 0.000480912335f,
    0.000472570275f, 0.000462817203f, 0.000451781059f, 0.000439587981f, 0.000426362007f, 0.000412224705f, 0.000397294585f, 0.000381686754f,
    0.000365512591f, 0.000348879374f, 0.000331890071f, 0.000314643024f, 0.000297231774f, 0.000279744912f, 0.00026226585f, 0.000244872877f,
    0.000227638855f, 0.000210631377f, 0.000193912652f, 0.000177539536f, 0.000161563599f, 0.000146031132f, 0.000130983302f, 0.000116456213f,
    0.000102481063f, 8.90842712e-05f, 7.62876662e-05f, 6.41086444e-05f, 5.25603646e-05f, 4.16519579e-05f, 3.13887358e-05f, 2.17724064e-05f,
    1.28013062e-05f, 4.47063348e-06f, -3.22730671e-06f, -1.0302977e-05f, -1.67691378e-05f, -2.26408574e-05f, -2.79351552e-05f, -3.26707996e-05f,
    -3.68680885e-05f, -4.05486207e-05f, -4.37351155e-05f, -4.64511795e-05f, -4.87211255e-05f, -5.05697935e-05f, -5.20223621e-05f, -5.31041842e-05f,
    -5.38406384e-05f, -5.4256976e-05f, -5.43781971e-05f, -5.42289126e-05f, -5.38332388e-05f, -5.32146987e-05f, -5.23961207e-05f, -5.13995765e-05f,
    5.02462754e-05f, 4.895655e-05f, 4.75497691e-05f, 4.60443043e-05f, 4.44575126e-05f, 4.28057028e-05f, 4.11041256e-05f, 3.93669688e-05f,
    3.76073476e-05f, 3.58373363e-05f, 3.40679399e-05f, 3.23091626e-05f, 3.05699868e-05f, 2.88584433e-05f, 2.7181617e-05f, 2.55456907e-05f,
    2.39559886e-05f, 2.24170162e-05f, 2.09325044e-05f, 1.95054599e-05f, 1.81382038e-05f, 1.68324277e-05f, 1.5589243e-05f, 1.44092182e-05f,
    1.32924397e-05f, 1.22385527e-05f, 1.12468088e-05f, 1.03161101e-05f, 9.44505064e-06f, 8.63196419e-06f, 7.87496083e-06f, 7.17196463e-06f,
    6.52075596e-06f, 5.91899425e-06f, 5.3642525e-06f, 4.85405053e-06f, 4.38587904e-06f, 3.957221e-06f, 3.56557098e-06f, 3.20845902e-06f,
    2.88347064e-06f, 2.58825753e-06f, 2.32055095e-06f, 2.07817175e-06f, 1.859034e-06f, 1.66115979e-06f, 1.48268111e-06f, 1.32184061e-06f,
    1.1769996e-06f, 1.04663707e-06f, 9.29341695e-07f, 8.23816436e-07f, 7.28873943e-07f, 6.43432543e-07f, 5.66512085e-07f, 4.97227632e-07f,
    4.34785534e-07f, 3.78475221e-07f, 3.27668914e-07f, 2.81814351e-07f, 2.40423844e-07f, 2.03067756e-07f, 1.69373862e-07f, 1.39019178e-07f,
};
// The LFE decimation filter's coefficients.
float snddtslfefilter[14] = {
    0.00794326421f, -0.969853103f, 1.96960402f, 1.0f, -1.9643358f, -0.978793859f, 1.97855461f, 1.0f,
    -1.99518478f, -0.992509604f, 1.9922787f, 1.0f, -1.99741805f, 0.0f,
};
extern signed char snddtslfescale[4]; // snd/ps2/snddrv defines it: its .data starts with it

void DTSENC_dmatospr(void* source, void* dest, int count, int flags);   // DMA to the scratchpad
void DTSENC_dmafromspr(void* source, void* dest, int count, int flags); // DMA from the scratchpad
void DTSENC_putbits(int value, int n);
void DTSENC_writeheader(void);
void DTSENC_encodelfe(int lfeInput, signed char* out, signed char* out8);
void DTSENC_filterblock(char* source, char* output, char* line);
void DTSENC_quantize40(int ch);
void DTSENC_packscales40(void);
void DTSENC_quantize51(int ch);
void DTSENC_packscales51(int* inputs);
int DTSENC_getbuffersize(int type, int rate, int* size0, int* size1);
int DTSENC_init(int mode, int rate, char* buf);
int DTSENC_encodeframe(int* data, int output, char* buf);
void DTSENC_copyblock(void* source, void* dest, int count);
void DTSENC_s16tofloat(void* source, void* dest, int count);
void DTSENC_window4(void* input, void* weights, void* out);
void DTSENC_window6(void* input, void* weights, void* out);
void DTSENC_window8(void* input, void* weights, void* out);
void DTSENC_transform1(void* src);
void DTSENC_transform2(void* src, void* dst);
void DTSENC_transform3(tV4* src, tV4* dst);
void DTSENC_transform4(void* src, void* dst);
void DTSENC_transform5(void* src, void* dst);
void DTSENC_transform6(tV4* src, tV4* dst);
void DTSENC_transform7(tV4* src, tV4* dst, tV4* output);
void DTSENC_transform8(tV4* src, tV4* dst, tV4* output);
void DTSENC_transform9(void* in, void* scale, void* out);
void DTSENC_transform10(void* in, void* scale, void* out, int stride);
void DTSENC_bandpeaks(void* src, float* dst);
void DTSENC_quantize12bit(void* in, void* out, float scale);
void DTSENC_quantize10bit(void* in, void* out, float scale);
void DTSENC_quantize8bit(const float* samples, unsigned char* codes, float scale);
void DTSENC_quantize5bit(const float* samples, unsigned char* codes, float scale);
void DTSENC_decimatelfe(short* in, float* out, float* state, const float* coef);
INCLUDE_ASM("snd/ps2/dtsencoder", SNDSYS_linkdtsencoder);
#ifdef SKIP_ASM
void SNDSYS_linkdtsencoder()
{
    snddtsgetsizes = DTSENC_getbuffersize;
    snddtsinit = DTSENC_init;
    snddtsencode = DTSENC_encodeframe;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmatospr);
#ifdef SKIP_ASM
void DTSENC_dmatospr(void* a, void* b, int count, int flags)
{
    if (*(volatile int*)0x1000D400 & 0x100) {
        while (*(volatile int*)0x1000D400 & 0x100) {
        }
    }
    *(volatile int*)0x1000D410 = (int)a;
    *(volatile int*)0x1000D480 = (int)b;
    *(volatile int*)0x1000D420 = count;
    *(volatile int*)0x1000D400 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D400 & 0x100) {
            while (*(volatile int*)0x1000D400 & 0x100) {
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_dmafromspr);
#ifdef SKIP_ASM
void DTSENC_dmafromspr(void* a, void* b, int count, int flags)
{
    if (*(volatile int*)0x1000D000 & 0x100) {
        while (*(volatile int*)0x1000D000 & 0x100) {
        }
    }
    *(volatile int*)0x1000D010 = (int)b;
    *(volatile int*)0x1000D080 = (int)a;
    *(volatile int*)0x1000D020 = count;
    *(volatile int*)0x1000D000 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D000 & 0x100) {
            while (*(volatile int*)0x1000D000 & 0x100) {
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_putbits);
#ifdef SKIP_ASM
// Appends the low n bits of a value, most significant first, to the encoder's output frame (DTSENC_writeBits in
// DevvyDont's decomp; name kept func_). Bytes are addressed with the index XOR 1 (the frame is stored as byte-swapped
// 16-bit words) and each one is cleared when first written.
void DTSENC_putbits(int value, int n)
{
    unsigned int fieldBits = value << (0x20 - n);
    int byte;
    int room;
    int take;
    int rem;
    fieldBits = fieldBits >> (0x20 - n);
    while (n > 0) {
        byte = snddtsbitpos->Unknown06 >> 3;
        if (byte & 1) {
            byte = byte - 1;
        } else {
            byte = byte + 1;
        }
        room = 8 - (snddtsbitpos->Unknown06 & 7);
        if (room == 8) {
            snddtsbitpos->Unknown08[byte] = 0;
        }
        take = (room >= n) ? n : room;
        rem = n - take;
        snddtsbitpos->Unknown08[byte] |= (fieldBits >> rem) << (room - take);
        n = rem;
        snddtsbitpos->Unknown06 += take;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_writeheader);
#ifdef SKIP_ASM
// Writes the fixed header and side information of a frame (DTSENC_writeFrameHeader in the DevvyDont decomp; name kept
// func_).
void DTSENC_writeheader(void)
{
    int i;
    int j;

    snddtsbitpos->Unknown06 = 0;
    DTSENC_putbits(0xF8724E1F, 0x20);
    DTSENC_putbits(0xB3EE8, 0x20);
    DTSENC_putbits(0x7FFE8001, 0x20);
    DTSENC_putbits(0x0FC3C7DC, 0x1C);
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_putbits(8, 6);
    } else {
        DTSENC_putbits(9, 6);
    }
    DTSENC_putbits(0x6E000, 19);
    DTSENC_putbits((snddtsbitpos->Unknown01 - 1) | 0x021C0000, 26);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(22, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(23, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(6, 3);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(1, 1);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(3, 2);
    }
    for (j = 6; j < 11; j++) {
        for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(7, 3);
    }
    DTSENC_putbits(8, 5);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) DTSENC_putbits(0, 0x18);
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        j = 0;
        switch (snddtsbitpos->Unknown00) {
        case 1:
            for (; j < 14; j++) DTSENC_putbits(13, 5);
            for (; j < 24; j++) DTSENC_putbits(11, 5);
            break;
        case 2:
        default:
            for (; j < 5; j++) DTSENC_putbits(13, 5);
            for (; j < 14; j++) DTSENC_putbits(11, 5);
            for (; j < 24; j++) DTSENC_putbits(8, 5);
            break;
        }
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        DTSENC_putbits(0, 0x18);
        DTSENC_putbits(0, 0x18);
    }
    if (snddtsbitpos->Unknown00 == 1) {
        snddtsbitpos->Unknown08[0xE8] = 0;
        snddtsbitpos->Unknown08[0x7CB] = 0xFF;
        snddtsbitpos->Unknown08[0x7CA] = 0xFF;
    } else {
        snddtsbitpos->Unknown08[0x7D5] |= 7;
        snddtsbitpos->Unknown08[0x7D4] = 0xFF;
        snddtsbitpos->Unknown08[0x7D7] = 0xF8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodelfe);
#ifdef SKIP_ASM
// Encodes a frame of the LFE channel (DTSENC_encodeLfe in the DevvyDont decomp; name kept func_): 8 decimated samples
// as 8-bit codes plus their scale-factor index. The peak magnitude picks the scale index, through the small table below
// 4, otherwise from a log2 estimate taken from the float bits corrected against the scale-factor table.
void DTSENC_encodelfe(int lfeInput, signed char* out, signed char* out8)
{
    float buf[8];
    float max;
    float min;
    float scale;
    int i;
    int n;
    int idx;

    max = 0.0f;
    min = 0.0f;
    DTSENC_decimatelfe((short*)lfeInput, buf, (float*)snddtsbitpos->Unknown6C, snddtslfefilter);
    for (i = 0; i < 8; i++) {
        if (max < buf[i]) {
            max = buf[i];
        } else if (buf[i] < min) {
            min = buf[i];
        }
    }
    min = -min;
    if (max < min) {
        max = min;
    }
    if (max < 4.0f) {
        idx = snddtslfescale[(int)max];
    } else {
        n = (int)((float)*(int*)&max * 6.524646209982166e-07f) - 696;
        idx = n + 1;
        if (max < (float)snddtsscalefactors[n]) {
            idx = n;
        }
    }
    *out = idx;
    scale = 1.0f / (float)snddtsscalefactors[idx] * 28.571428298950195f;
    for (i = 0; i < 8; i++) {
        out8[i] = (int)(buf[i] * scale);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_filterblock);
#ifdef SKIP_ASM
// Decodes the four
// parts of a block through the transform passes, using scratchpad DMA when both buffers are in main memory.
void DTSENC_filterblock(char* source, char* output, char* line)
{
    short useDma; // the short type keeps retail's registers
    int i;

    if (snddtsstate->UnknownA3C) {
        useDma = 0;
        if (((unsigned int)source & 0x70000000) != 0x70000000) {
            useDma = ((unsigned int)line & 0x70000000) != 0x70000000;
        }
    } else {
        useDma = 0;
    }
    if (useDma) {
        DTSENC_dmatospr(line, snddtsstate->UnknownA20, snddtsbitpos->Unknown04 >> 2, 0);
        DTSENC_s16tofloat(source, snddtsstate->UnknownA20 + snddtsbitpos->Unknown04 * 4, 0x200);
        if (*(volatile int*)0x1000D400 & 0x100) { // waits for the toSPR DMA channel
            while (*(volatile int*)0x1000D400 & 0x100) {
            }
        }
    } else {
        DTSENC_copyblock(line, snddtsstate->UnknownA20, snddtsbitpos->Unknown04);
    }

    for (i = 0; i < 4; i++) {
        if (useDma) {
            if (snddtsbitpos->Unknown04 == 0xE0) {
                DTSENC_window4(snddtsstate->UnknownA20 + i * 0x200, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            } else if (snddtsbitpos->Unknown04 == 0x160) {
                DTSENC_window6(snddtsstate->UnknownA20 + i * 0x200, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            } else {
                DTSENC_window8(snddtsstate->UnknownA20 + i * 0x200, snddtsstate->UnknownA24,
                              snddtsstate->Unknown600);
            }
        } else {
            DTSENC_s16tofloat(source, snddtsstate->UnknownA20 + snddtsbitpos->Unknown04 * 4, 0x80);
            if (snddtsbitpos->Unknown04 == 0xE0) {
                DTSENC_window4(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            } else if (snddtsbitpos->Unknown04 == 0x160) {
                DTSENC_window6(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            } else {
                DTSENC_window8(snddtsstate->UnknownA20, snddtsstate->UnknownA24, snddtsstate->Unknown600);
            }
            DTSENC_copyblock(snddtsstate->UnknownA20 + 0x200, snddtsstate->UnknownA20, snddtsbitpos->Unknown04);
        }
        source += 0x100;
        DTSENC_transform1(snddtsstate->Unknown600);
        DTSENC_transform2(snddtsstate->Unknown600, snddtsstate->Unknown800);
        DTSENC_transform3((tV4*)snddtsstate->Unknown800, (tV4*)snddtsstate->Unknown600);
        DTSENC_transform4(snddtsstate->Unknown600, snddtsstate->Unknown800);
        DTSENC_transform5(snddtsstate->Unknown800, snddtsstate->Unknown600);
        DTSENC_transform6((tV4*)snddtsstate->Unknown600, (tV4*)snddtsstate->UnknownA28);
        DTSENC_transform7((tV4*)snddtsstate->Unknown600, (tV4*)snddtsstate->UnknownA2C, (tV4*)snddtsstate->Unknown800);
        DTSENC_transform8((tV4*)snddtsstate->Unknown800, (tV4*)snddtsstate->UnknownA30, (tV4*)snddtsstate->Unknown600);
        DTSENC_transform9(snddtsstate->Unknown600, snddtsstate->UnknownA34, snddtsstate->Unknown800);
        DTSENC_transform10(snddtsstate->Unknown800, snddtsstate->UnknownA38, output, 0x40);
        output += 0x10;
    }

    if (useDma) {
        DTSENC_dmafromspr(snddtsstate->UnknownA20 + 0x800, line, snddtsbitpos->Unknown04 >> 2, 0x10000);
    } else {
        DTSENC_copyblock(snddtsstate->UnknownA20, line, snddtsbitpos->Unknown04);
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize40);
#ifdef SKIP_ASM
// Quantizes and packs one channel's subband samples into the frame: bands 0-13 as 10-bit codes, the rest as 8-bit
// (DTSENC_quantizeChannel40 in the DevvyDont decomp; name kept func_).
void DTSENC_quantize40(int ch)
{
    tChannel* blk;
    unsigned char *sf;
    unsigned char *out;
    unsigned short *quantized;
    unsigned char *codeBytes;
    float x;
    int i;
    int n;
    int idx;

    blk = snddtsbitpos->Unknown84[ch];
    DTSENC_bandpeaks(snddtsstate, (float*)snddtsstate->UnknownA20);
    sf = blk->Unknown04;
    for (i = 0; i < 24; i++) {
        x = ((float*)snddtsstate->UnknownA20)[i] * snddtsbitpos->Unknown0C[i];
        if (x < 4.0f) {
            idx = snddtslfescale[(int)x];
        } else {
            n = (int)((float)*(int *)&x * 6.5246462099821656e-07f) - 696;
            idx = n + 1;
            if (x < (float)snddtsscalefactors[n]) {
                idx = n;
            }
        }
        blk->Unknown04[i] = idx;
    }
    out = snddtsbitpos->Unknown08 + (ch * 220 + 234);
    quantized = snddtsstate->UnknownA00;
    for (i = 0; i < 14; i++) {
        DTSENC_quantize10bit((char*)snddtsstate + i * 0x40, quantized, 1.0f / (float)snddtsscalefactors[sf[i]]);
        out[1] = quantized[0] >> 2;
        out[0] = (quantized[0] << 6) | (quantized[1] >> 4);
        out[3] = (quantized[1] << 4) | (quantized[2] >> 6);
        out[2] = (quantized[2] << 2) | (quantized[3] >> 8);
        out[5] = quantized[3];
        out[4] = quantized[4] >> 2;
        out[7] = (quantized[4] << 6) | (quantized[5] >> 4);
        out[6] = (quantized[5] << 4) | (quantized[6] >> 6);
        out[9] = (quantized[6] << 2) | (quantized[7] >> 8);
        out[8] = quantized[7];
        out[0x371] = quantized[8] >> 2;
        out[0x370] = (quantized[8] << 6) | (quantized[9] >> 4);
        out[0x373] = (quantized[9] << 4) | (quantized[10] >> 6);
        out[0x372] = (quantized[10] << 2) | (quantized[11] >> 8);
        out[0x375] = quantized[11];
        out[0x374] = quantized[12] >> 2;
        out[0x377] = (quantized[12] << 6) | (quantized[13] >> 4);
        out[0x376] = (quantized[13] << 4) | (quantized[14] >> 6);
        out[0x379] = (quantized[14] << 2) | (quantized[15] >> 8);
        out[0x378] = quantized[15];
        out += 10;
    }
    for (; i < 24; i++) {
        DTSENC_quantize8bit((float*)((char*)snddtsstate + i * 0x40), (unsigned char*)quantized, 1.0f / (float)snddtsscalefactors[sf[i]]);
        codeBytes = (unsigned char *)quantized;
        out[1] = codeBytes[0];
        out[0] = codeBytes[1];
        out[3] = codeBytes[2];
        out[2] = codeBytes[3];
        out[5] = codeBytes[4];
        out[4] = codeBytes[5];
        out[7] = codeBytes[6];
        out[6] = codeBytes[7];
        out[0x371] = codeBytes[8];
        out[0x370] = codeBytes[9];
        out[0x373] = codeBytes[10];
        out[0x372] = codeBytes[11];
        out[0x375] = codeBytes[12];
        out[0x374] = codeBytes[13];
        out[0x377] = codeBytes[14];
        out[0x376] = codeBytes[15];
        out += 8;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales40);
#ifdef SKIP_ASM
// Packs every channel's scale factor indices into the frame, two channels (42 bytes of swapped 16-bit words) at a time
// (DTSENC_packScaleFactors40 in the DevvyDont decomp; name kept func_).
void DTSENC_packscales40(void)
{
    unsigned char* out;
    unsigned char* s;
    int i;

    out = snddtsbitpos->Unknown08 + 141;
    for (i = 0; i < snddtsbitpos->Unknown01; i += 2) {
        s = snddtsbitpos->Unknown84[i]->Unknown04;
        out[-1] = (s[0] * 2) | (s[1] >> 6);
        out[2] = (s[1] * 4) | (s[2] >> 5);
        out[1] = (s[2] * 8) | (s[3] >> 4);
        out[4] = (s[3] * 16) | (s[4] >> 3);
        out[3] = (s[4] << 5) | (s[5] >> 2);
        out[6] = (s[5] << 6) | (s[6] >> 1);
        out[5] = s[7] | (s[6] << 7);
        out[8] = (s[8] * 2) | (s[9] >> 6);
        out[7] = (s[9] * 4) | (s[10] >> 5);
        out[10] = (s[10] * 8) | (s[11] >> 4);
        out[9] = (s[11] * 16) | (s[12] >> 3);
        out[12] = (s[12] << 5) | (s[13] >> 2);
        out[11] = (s[13] << 6) | (s[14] >> 1);
        out[14] = s[15] | (s[14] << 7);
        out[13] = (s[16] * 2) | (s[17] >> 6);
        out[16] = (s[17] * 4) | (s[18] >> 5);
        out[15] = (s[18] * 8) | (s[19] >> 4);
        out[18] = (s[19] * 16) | (s[20] >> 3);
        out[17] = (s[20] << 5) | (s[21] >> 2);
        out[20] = (s[21] << 6) | (s[22] >> 1);
        out[19] = s[23] | (s[22] << 7);
        s = snddtsbitpos->Unknown84[i + 1]->Unknown04;
        out[22] = (s[0] * 2) | (s[1] >> 6);
        out[21] = (s[1] * 4) | (s[2] >> 5);
        out[24] = (s[2] * 8) | (s[3] >> 4);
        out[23] = (s[3] * 16) | (s[4] >> 3);
        out[26] = (s[4] << 5) | (s[5] >> 2);
        out[25] = (s[5] << 6) | (s[6] >> 1);
        out[28] = s[7] | (s[6] << 7);
        out[27] = (s[8] * 2) | (s[9] >> 6);
        out[30] = (s[9] * 4) | (s[10] >> 5);
        out[29] = (s[10] * 8) | (s[11] >> 4);
        out[32] = (s[11] * 16) | (s[12] >> 3);
        out[31] = (s[12] << 5) | (s[13] >> 2);
        out[34] = (s[13] << 6) | (s[14] >> 1);
        out[33] = s[15] | (s[14] << 7);
        out[36] = (s[16] * 2) | (s[17] >> 6);
        out[35] = (s[17] * 4) | (s[18] >> 5);
        out[38] = (s[18] * 8) | (s[19] >> 4);
        out[37] = (s[19] * 16) | (s[20] >> 3);
        out[40] = (s[20] << 5) | (s[21] >> 2);
        out[39] = (s[21] << 6) | (s[22] >> 1);
        out[42] = s[23] | (s[22] << 7);
        out += 42;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize51);
#ifdef SKIP_ASM
// Quantizes one channel's 24 bands and packs them into the output frame at ch * 172 + 284: a scale factor per band
// from its peak and weight, then 10-bit codes for bands 0-4, 8-bit codes for bands 5-13 and 5-bit codes for bands
// 14-23 (two bands per pass). The second 8 samples of each band go 0x35C bytes further on.
void DTSENC_quantize51(int ch)
{
    tChannel* block;
    unsigned char* scale;
    unsigned char* out;
    unsigned short* quantized;
    unsigned char* bytes;
    float x;
    int i;
    int n;
    int index;

    block = snddtsbitpos->Unknown84[ch];
    DTSENC_bandpeaks(snddtsstate, (float*)snddtsstate->UnknownA20);
    scale = block->Unknown04;
    for (i = 0; i < 24; i++) {
        x = ((float*)snddtsstate->UnknownA20)[i] * snddtsbitpos->Unknown0C[i];
        if (x < 4.0f) {
            index = snddtslfescale[(int)x];
        } else {
            // log2 from the float's bits, then a check against the table entry
            n = (int)((float)*(int*)&x * 6.5246462099821656e-07f) - 696;
            index = n + 1;
            if (x < (float)snddtsscalefactors[n]) {
                index = n;
            }
        }
        block->Unknown04[i] = index;
    }
    out = snddtsbitpos->Unknown08 + (ch * 172 + 284);
    quantized = snddtsstate->UnknownA00;
    bytes = (unsigned char*)quantized;
    for (i = 0; i < 5; i++) {
        DTSENC_quantize10bit((char*)snddtsstate + i * 0x40, quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (quantized[0] >> 7);
        out[0] = (quantized[0] << 1) | (quantized[1] >> 9);
        out[3] = quantized[1] >> 1;
        out[2] = (quantized[1] << 7) | (quantized[2] >> 3);
        out[5] = (quantized[2] << 5) | (quantized[3] >> 5);
        out[4] = (quantized[3] << 3) | (quantized[4] >> 7);
        out[7] = (quantized[4] << 1) | (quantized[5] >> 9);
        out[6] = quantized[5] >> 1;
        out[9] = (quantized[5] << 7) | (quantized[6] >> 3);
        out[8] = (quantized[6] << 5) | (quantized[7] >> 5);
        out[0xB] = (out[0xB] & 7) | (quantized[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (quantized[8] >> 7);
        out[0x35C] = (quantized[8] << 1) | (quantized[9] >> 9);
        out[0x35F] = quantized[9] >> 1;
        out[0x35E] = (quantized[9] << 7) | (quantized[10] >> 3);
        out[0x361] = (quantized[10] << 5) | (quantized[11] >> 5);
        out[0x360] = (quantized[11] << 3) | (quantized[12] >> 7);
        out[0x363] = (quantized[12] << 1) | (quantized[13] >> 9);
        out[0x362] = quantized[13] >> 1;
        out[0x365] = (quantized[13] << 7) | (quantized[14] >> 3);
        out[0x364] = (quantized[14] << 5) | (quantized[15] >> 5);
        out[0x367] = (out[0x367] & 7) | (quantized[15] << 3);
        out += 10;
    }
    for (; i < 14; i++) {
        DTSENC_quantize8bit((float*)((char*)snddtsstate + i * 0x40), (unsigned char*)quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 5);
        out[0] = (bytes[0] << 3) | (bytes[1] >> 5);
        out[3] = (bytes[1] << 3) | (bytes[2] >> 5);
        out[2] = (bytes[2] << 3) | (bytes[3] >> 5);
        out[5] = (bytes[3] << 3) | (bytes[4] >> 5);
        out[4] = (bytes[4] << 3) | (bytes[5] >> 5);
        out[7] = (bytes[5] << 3) | (bytes[6] >> 5);
        out[6] = (bytes[6] << 3) | (bytes[7] >> 5);
        out[9] = (out[9] & 7) | (bytes[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 5);
        out[0x35C] = (bytes[8] << 3) | (bytes[9] >> 5);
        out[0x35F] = (bytes[9] << 3) | (bytes[10] >> 5);
        out[0x35E] = (bytes[10] << 3) | (bytes[11] >> 5);
        out[0x361] = (bytes[11] << 3) | (bytes[12] >> 5);
        out[0x360] = (bytes[12] << 3) | (bytes[13] >> 5);
        out[0x363] = (bytes[13] << 3) | (bytes[14] >> 5);
        out[0x362] = (bytes[14] << 3) | (bytes[15] >> 5);
        out[0x365] = (out[0x365] & 7) | (bytes[15] << 3);
        out += 8;
    }
    for (; i < 24; i += 2) {
        DTSENC_quantize5bit((float*)((char*)snddtsstate + i * 0x40), (unsigned char*)quantized, 1.0f / (float)snddtsscalefactors[scale[i]]);
        out[1] = (out[1] & 0xF8) | (bytes[0] >> 2);
        out[0] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[3] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[2] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[5] = bytes[6] | (bytes[5] << 5);
        out[4] = (out[4] & 7) | (bytes[7] << 3);
        out[0x35D] = (out[0x35D] & 0xF8) | (bytes[8] >> 2);
        out[0x35C] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x35F] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x35E] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x361] = bytes[14] | (bytes[13] << 5);
        out[0x360] = (out[0x360] & 7) | (bytes[15] << 3);
        DTSENC_quantize5bit((float*)((char*)snddtsstate + (i + 1) * 0x40), (unsigned char*)quantized, 1.0f / (float)snddtsscalefactors[scale[i + 1]]);
        out[4] = (out[4] & 0xF8) | (bytes[0] >> 2);
        out[7] = (bytes[0] << 6) | (bytes[1] << 1) | (bytes[2] >> 4);
        out[6] = (bytes[2] << 4) | (bytes[3] >> 1);
        out[9] = (bytes[3] << 7) | (bytes[4] << 2) | (bytes[5] >> 3);
        out[8] = bytes[6] | (bytes[5] << 5);
        out[0xB] = (out[0xB] & 7) | (bytes[7] << 3);
        out[0x360] = (out[0x360] & 0xF8) | (bytes[8] >> 2);
        out[0x363] = (bytes[8] << 6) | (bytes[9] << 1) | (bytes[10] >> 4);
        out[0x362] = (bytes[10] << 4) | (bytes[11] >> 1);
        out[0x365] = (bytes[11] << 7) | (bytes[12] << 2) | (bytes[13] >> 3);
        out[0x364] = bytes[14] | (bytes[13] << 5);
        out[0x367] = (out[0x367] & 7) | (bytes[15] << 3);
        out += 10;
    }
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_packscales51);
#ifdef SKIP_ASM
// Packs every channel's scale factor indices and then the low-frequency channel into the frame
// (DTSENC_packScaleFactors51 in the DevvyDont decomp; name kept func_).
void DTSENC_packscales51(int* inputs)
{
    signed char values[8];
    signed char index;
    unsigned char *outCursor;
    unsigned char *sf;
    tChannel* blk;
    int i;

    outCursor = snddtsbitpos->Unknown08 + 0xAA;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        blk = snddtsbitpos->Unknown84[i];
        sf = blk->Unknown04;
        if (i & 1) {
            outCursor[-1] = (outCursor[-1] & 0xF8) | (sf[0] >> 4);
            outCursor[2] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[1] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[4] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[3] = (sf[3] << 7) | sf[4];
            outCursor[6] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[5] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[8] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[7] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[10] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[9] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[12] = (sf[11] << 7) | sf[12];
            outCursor[11] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[14] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[13] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[16] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[15] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[18] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[17] = (sf[19] << 7) | sf[20];
            outCursor[20] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[19] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[21] = (outCursor[21] & 7) | (sf[23] << 3);
        } else {
            outCursor[1] = (outCursor[1] & 0xF8) | (sf[0] >> 4);
            outCursor[0] = (sf[0] << 4) | (sf[1] >> 3);
            outCursor[3] = (sf[1] << 5) | (sf[2] >> 2);
            outCursor[2] = (sf[2] << 6) | (sf[3] >> 1);
            outCursor[5] = (sf[3] << 7) | sf[4];
            outCursor[4] = (sf[5] << 1) | (sf[6] >> 6);
            outCursor[7] = (sf[6] << 2) | (sf[7] >> 5);
            outCursor[6] = (sf[7] << 3) | (sf[8] >> 4);
            outCursor[9] = (sf[8] << 4) | (sf[9] >> 3);
            outCursor[8] = (sf[9] << 5) | (sf[10] >> 2);
            outCursor[11] = (sf[10] << 6) | (sf[11] >> 1);
            outCursor[10] = (sf[11] << 7) | sf[12];
            outCursor[13] = (sf[13] << 1) | (sf[14] >> 6);
            outCursor[12] = (sf[14] << 2) | (sf[15] >> 5);
            outCursor[15] = (sf[15] << 3) | (sf[16] >> 4);
            outCursor[14] = (sf[16] << 4) | (sf[17] >> 3);
            outCursor[17] = (sf[17] << 5) | (sf[18] >> 2);
            outCursor[16] = (sf[18] << 6) | (sf[19] >> 1);
            outCursor[19] = (sf[19] << 7) | sf[20];
            outCursor[18] = (sf[21] << 1) | (sf[22] >> 6);
            outCursor[21] = (sf[22] << 2) | (sf[23] >> 5);
            outCursor[20] = (outCursor[20] & 7) | (sf[23] << 3);
        }
        outCursor += 21;
    }
    outCursor = snddtsbitpos->Unknown08 + 0x113;
    DTSENC_encodelfe(inputs[5], &index, values);
    outCursor[-1] = (outCursor[-1] & 0xF8) | (values[0] >> 5);
    outCursor[2] = (values[0] << 5) | (values[1] >> 5);
    outCursor[1] = (values[1] << 5) | (values[2] >> 5);
    outCursor[4] = (values[2] << 5) | (values[3] >> 5);
    outCursor[3] = (values[3] << 5) | (values[4] >> 5);
    outCursor[6] = (values[4] << 5) | (values[5] >> 5);
    outCursor[5] = (values[5] << 5) | (values[6] >> 5);
    outCursor[8] = (values[6] << 5) | (values[7] >> 5);
    outCursor[7] = (values[7] << 5) | ((unsigned char)index >> 5);
    outCursor[10] = (outCursor[10] & 7) | (index << 5);
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_getbuffersize);
#ifdef SKIP_ASM
int DTSENC_getbuffersize(int type, int rate, int* size0, int* size1)
{
    int samples;
    int count;
    if (rate < 0) {
        return -2;
    }
    if (rate < 0x22) {
        samples = 0xE0;
    } else if (rate < 0x43) {
        samples = 0x160;
    } else if (rate < 0x65) {
        samples = 0x1E0;
    } else {
        return -2;
    }
    if (type == 1) {
        count = 4;
    } else if (type == 2) {
        count = 5;
    } else {
        return -1;
    }
    *size0 = (samples * 4 + 0x3C) * count + 0xA8;
    *size1 = (samples + (samples + 0x200)) * 4 + 0xC00;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_init);
#ifdef SKIP_ASM
// Sets up the encoder state in a buffer for a mode and quality; returns -1 for a bad mode and -2 for a bad quality
// (DTSENC_init in the DevvyDont decomp; name kept func_).
int DTSENC_init(int mode, int rate, char* buf)
{
    int i;
    int j;

    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    snddtsbitpos = (tUnknown0050AC68*)buf;
    buf += 0x98;
    if (rate < 0) {
        return -2;
    }
    if (rate < 34) {
        snddtsbitpos->Unknown04 = 0xE0;
    } else if (rate < 67) {
        snddtsbitpos->Unknown04 = 352;
    } else if (rate < 101) {
        snddtsbitpos->Unknown04 = 0x1E0;
    } else {
        return -2;
    }
    if (mode == 1) {
        snddtsbitpos->Unknown01 = 4;
    } else if (mode == 2) {
        snddtsbitpos->Unknown01 = 5;
    } else {
        return -1;
    }
    snddtsbitpos->Unknown08 = 0;
    snddtsbitpos->Unknown00 = mode;
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        tChannel* blk;
        buf = (char *)((((int)buf - 1) | 0xF) + 1);
        blk = (tChannel*)buf;
        snddtsbitpos->Unknown84[i] = blk;
        buf = (char *)((((int)buf + 0x1C - 1) | 0xF) + 1);
        blk->Unknown00 = (int*)buf;
        buf += snddtsbitpos->Unknown04 * 4;
        for (j = 0; j < snddtsbitpos->Unknown04; j++) {
            ((int *)snddtsbitpos->Unknown84[i]->Unknown00)[j] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        snddtsbitpos->Unknown6C[i] = 0;
    }
    i = 0;
    switch (mode) {
    case 1:
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        break;
    case 2:
    default:
        for (; i < 5; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00195694715f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.010999918f;
        }
        for (; i < 14; i++) {
            snddtsbitpos->Unknown0C[i] = 0.00787401572f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.0350000858f;
        }
        for (; i < 24; i++) {
            snddtsbitpos->Unknown0C[i] = 0.0666666701f;
            snddtsbandlevels[i] = snddtsbandcos[i] / 0.190000057f;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_encodeframe);
#ifdef SKIP_ASM
// Encodes one frame from the channels' input into an output buffer; returns -3 for a misaligned input or output
// (DTSENC_encodeFrame in the DevvyDont decomp; name kept func_).
int DTSENC_encodeframe(int* data, int output, char* buf)
{
    int i;

    if (output & 1) {
        return -3;
    }
    buf = (char *)((((int)buf - 1) | 0xF) + 1);
    snddtsstate = (tUnknown0050AC6C*)buf;
    snddtsstate->UnknownA3C = ((int)buf & 0x70000000) == 0x70000000;
    if (snddtsstate->UnknownA3C) {
        buf += 0xA40;
        snddtsstate->UnknownA24 = buf;
        if (snddtsbitpos->Unknown04 == 0xE0) {
            DTSENC_dmatospr(snddtsqmfwindow0, buf, 0x40, 0);
            buf += 0x400;
        } else if (snddtsbitpos->Unknown04 == 352) {
            DTSENC_dmatospr(snddtsqmfwindow1, buf, 0x60, 0);
            buf += 0x600;
        } else {
            DTSENC_dmatospr(snddtsqmfwindow2, buf, 0x80, 0);
            buf += 0x800;
        }
        snddtsstate->UnknownA20 = buf;
        buf += (snddtsbitpos->Unknown04 + 0x200) * 4;
        snddtsstate->UnknownA28 = buf;
        snddtsstate->UnknownA2C = buf + 0x10;
        snddtsstate->UnknownA30 = buf + 0x30;
        snddtsstate->UnknownA34 = buf + 0x60;
        snddtsstate->UnknownA38 = buf + 0xC0;
        DTSENC_dmatospr(snddtscos4, buf, 18, 0x10000);
    } else {
        snddtsstate->UnknownA20 = buf + 0xA40;
        if (snddtsbitpos->Unknown04 == 0xE0) {
            snddtsstate->UnknownA24 = (char*)snddtsqmfwindow0;
        } else if (snddtsbitpos->Unknown04 == 352) {
            snddtsstate->UnknownA24 = (char*)snddtsqmfwindow1;
        } else if (snddtsbitpos->Unknown04 == 0x1E0) {
            snddtsstate->UnknownA24 = (char*)snddtsqmfwindow2;
        }
        snddtsstate->UnknownA28 = (char*)snddtscos4;
        snddtsstate->UnknownA2C = (char*)snddtscos8;
        snddtsstate->UnknownA30 = (char*)snddtscos16;
        snddtsstate->UnknownA34 = (char*)snddtscos32;
        snddtsstate->UnknownA38 = (char*)snddtsbandlevels;
    }
    if (snddtsbitpos->Unknown08 != (unsigned char*)output) {
        snddtsbitpos->Unknown08 = (unsigned char*)output;
        snddtsbitpos->Unknown06 = 0;
        DTSENC_writeheader();
    }
    for (i = 0; i < snddtsbitpos->Unknown01; i++) {
        if (data[i] & 0xF) {
            return -3;
        }
        DTSENC_filterblock((char*)data[i], (char*)snddtsstate, (char*)snddtsbitpos->Unknown84[i]->Unknown00);
        if (snddtsbitpos->Unknown00 == 1) {
            DTSENC_quantize40(i);
        } else {
            DTSENC_quantize51(i);
        }
    }
    if (snddtsbitpos->Unknown00 == 1) {
        DTSENC_packscales40();
    } else {
        DTSENC_packscales51(data);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_copyblock);
#ifdef SKIP_ASM
/* Copies count words (count >> 5 passes of 128 bytes, at least one; both 16-byte aligned) through VU0 vf1-vf8
   (DevvyDont: DTSENC_copyBlock). The DTS encoder filterbank copies a channel history with it. The whole loop is
   one asm block: retail counts in v0, which no C variable here is given. */
void DTSENC_copyblock(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 5\n"
                     "1:\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf5, 0x40(%1)\n"
                     "sqc2 $vf6, 0x50(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf7, 0x60(%1)\n"
                     "addiu %0, %0, 0x80\n"
                     "sqc2 $vf8, 0x70(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x80\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_s16tofloat);
#ifdef SKIP_ASM
/* Converts count 16-bit PCM samples to floats scaled by 256, 16 per pass (count >> 4 passes, at least one; both
   16-byte aligned; DevvyDont: DTSENC_convertPcmToFloat). Each pass widens the samples to 32-bit lanes as
   sample << 8 with MMI (pextlh, psraw), moves them to vf1-vf4, converts them to float and stores four quadwords.
   The DTS encoder filterbank reads a channel input with it. The whole loop is one asm block: retail counts in
   v0, which no C variable here is given. */
void DTSENC_s16tofloat(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 4\n"
                     "1:\n"
                     "ld $7, 0x0(%0)\n"
                     "ld $8, 0x8(%0)\n"
                     "ld $9, 0x10(%0)\n"
                     "ld $10, 0x18(%0)\n"
                     "pextlh $7, $7, $0\n"
                     "pextlh $8, $8, $0\n"
                     "pextlh $9, $9, $0\n"
                     "pextlh $10, $10, $0\n"
                     "psraw $7, $7, 8\n"
                     "psraw $8, $8, 8\n"
                     "psraw $9, $9, 8\n"
                     "psraw $10, $10, 8\n"
                     "qmtc2.ni $7, $vf1\n"
                     "qmtc2.ni $8, $vf2\n"
                     "qmtc2.ni $9, $vf3\n"
                     "qmtc2.ni $10, $vf4\n"
                     "vitof0.xyzw $vf1, $vf1\n"
                     "vitof0.xyzw $vf2, $vf2\n"
                     "vitof0.xyzw $vf3, $vf3\n"
                     "vitof0.xyzw $vf4, $vf4\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "addiu %0, %0, 0x20\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x40\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "$7", "$8", "$9", "$10", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window4);
#ifdef SKIP_ASM
// Windows one block for the DTS analysis filterbank with the 4-tap prototype filter (DTSENC_windowBlock4Tap in
// DevvyDont's decomp; name kept func_): sixteen passes, each forming four outputs out_j = sum over t < 4 of
// weights[t] * input[j + 2t] on VU0 (vmula/vmadda), moved out with qmfc2, transposed with MMI (pextlw/pextuw/pcpyld/pcpyud)
// and stored with sq. One hand-written block: the counter and pointer steps are scheduled between the stores.
void DTSENC_window4(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(".set noreorder
"
                     "1:
"
                     "lqc2       $vf1, 0x0(%2)
"
                     "lqc2       $vf2, 0x100(%2)
"
                     "lqc2       $vf3, 0x200(%2)
"
                     "lqc2       $vf4, 0x300(%2)
"
                     "lqc2       $vf5, 0x0(%1)
"
                     "lqc2       $vf6, 0x80(%1)
"
                     "lqc2       $vf7, 0x100(%1)
"
                     "lqc2       $vf8, 0x180(%1)
"
                     "lqc2       $vf9, 0x200(%1)
"
                     "lqc2       $vf10, 0x280(%1)
"
                     "lqc2       $vf11, 0x300(%1)
"
                     "lqc2       $vf12, 0x380(%1)
"
                     "lqc2       $vf13, 0x400(%1)
"
                     "lqc2       $vf14, 0x480(%1)
"
                     "vmula.xyzw ACC, $vf1, $vf5
"
                     "vmadda.xyzw ACC, $vf2, $vf7
"
                     "vmadda.xyzw ACC, $vf3, $vf9
"
                     "vmadd.xyzw $vf5, $vf4, $vf11
"
                     "vmula.xyzw ACC, $vf1, $vf6
"
                     "vmadda.xyzw ACC, $vf2, $vf8
"
                     "vmadda.xyzw ACC, $vf3, $vf10
"
                     "vmadd.xyzw $vf6, $vf4, $vf12
"
                     "vmula.xyzw ACC, $vf1, $vf7
"
                     "vmadda.xyzw ACC, $vf2, $vf9
"
                     "vmadda.xyzw ACC, $vf3, $vf11
"
                     "vmadd.xyzw $vf7, $vf4, $vf13
"
                     "vmula.xyzw ACC, $vf1, $vf8
"
                     "vmadda.xyzw ACC, $vf2, $vf10
"
                     "vmadda.xyzw ACC, $vf3, $vf12
"
                     "vmadd.xyzw $vf8, $vf4, $vf14
"
                     "qmfc2.ni   $7, $vf5
"
                     "qmfc2.ni   $8, $vf6
"
                     "qmfc2.ni   $9, $vf7
"
                     "qmfc2.ni   $10, $vf8
"
                     "pextlw     $11, $8, $7
"
                     "pextuw     $8, $8, $7
"
                     "pextlw     $12, $10, $9
"
                     "pextuw     $10, $10, $9
"
                     "pcpyld     $7, $12, $11
"
                     "pcpyud     $9, $11, $12
"
                     "pcpyld     $11, $10, $8
"
                     "pcpyud     $12, $8, $10
"
                     "sq         $7, 0x0(%3)
"
                     "addiu      %0, %0, -0x1
"
                     "sq         $9, 0x10(%3)
"
                     "addiu      %1, %1, 0x10
"
                     "sq         $11, 0x20(%3)
"
                     "addiu      %2, %2, 0x10
"
                     "sq         $12, 0x30(%3)
"
                     "bnez       %0, 1b
"
                     "addiu      %3, %3, 0x40
"
                     ".set reorder
"
                     : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
                     :
                     : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window6);
#ifdef SKIP_ASM
// Windows one block for the DTS analysis filterbank with the 6-tap prototype filter (DTSENC_windowBlock6Tap in
// DevvyDont's decomp; name kept func_): sixteen passes, each forming four outputs out_j = sum over t < 6 of
// weights[t] * input[j + 2t] on VU0 (vmula/vmadda), moved out with qmfc2, transposed with MMI and stored with sq.
// One hand-written block: the counter and pointer steps are scheduled between the stores.
void DTSENC_window6(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n"
        "lqc2       $vf1, 0x0(%2)\n"
        "lqc2       $vf2, 0x100(%2)\n"
        "lqc2       $vf3, 0x200(%2)\n"
        "lqc2       $vf4, 0x300(%2)\n"
        "lqc2       $vf5, 0x400(%2)\n"
        "lqc2       $vf6, 0x500(%2)\n"
        "lqc2       $vf7, 0x0(%1)\n"
        "lqc2       $vf8, 0x80(%1)\n"
        "lqc2       $vf9, 0x100(%1)\n"
        "lqc2       $vf10, 0x180(%1)\n"
        "lqc2       $vf11, 0x200(%1)\n"
        "lqc2       $vf12, 0x280(%1)\n"
        "lqc2       $vf13, 0x300(%1)\n"
        "lqc2       $vf14, 0x380(%1)\n"
        "lqc2       $vf15, 0x400(%1)\n"
        "lqc2       $vf16, 0x480(%1)\n"
        "lqc2       $vf17, 0x500(%1)\n"
        "lqc2       $vf18, 0x580(%1)\n"
        "lqc2       $vf19, 0x600(%1)\n"
        "lqc2       $vf20, 0x680(%1)\n"
        "vmula.xyzw ACC, $vf1, $vf7\n"
        "vmadda.xyzw ACC, $vf2, $vf9\n"
        "vmadda.xyzw ACC, $vf3, $vf11\n"
        "vmadda.xyzw ACC, $vf4, $vf13\n"
        "vmadda.xyzw ACC, $vf5, $vf15\n"
        "vmadd.xyzw $vf7, $vf6, $vf17\n"
        "vmula.xyzw ACC, $vf1, $vf8\n"
        "vmadda.xyzw ACC, $vf2, $vf10\n"
        "vmadda.xyzw ACC, $vf3, $vf12\n"
        "vmadda.xyzw ACC, $vf4, $vf14\n"
        "vmadda.xyzw ACC, $vf5, $vf16\n"
        "vmadd.xyzw $vf8, $vf6, $vf18\n"
        "vmula.xyzw ACC, $vf1, $vf9\n"
        "vmadda.xyzw ACC, $vf2, $vf11\n"
        "vmadda.xyzw ACC, $vf3, $vf13\n"
        "vmadda.xyzw ACC, $vf4, $vf15\n"
        "vmadda.xyzw ACC, $vf5, $vf17\n"
        "vmadd.xyzw $vf9, $vf6, $vf19\n"
        "vmula.xyzw ACC, $vf1, $vf10\n"
        "vmadda.xyzw ACC, $vf2, $vf12\n"
        "vmadda.xyzw ACC, $vf3, $vf14\n"
        "vmadda.xyzw ACC, $vf4, $vf16\n"
        "vmadda.xyzw ACC, $vf5, $vf18\n"
        "vmadd.xyzw $vf10, $vf6, $vf20\n"
        "qmfc2.ni   $7, $vf7\n"
        "qmfc2.ni   $8, $vf8\n"
        "qmfc2.ni   $9, $vf9\n"
        "qmfc2.ni   $10, $vf10\n"
        "pextlw     $11, $8, $7\n"
        "pextuw     $8, $8, $7\n"
        "pextlw     $12, $10, $9\n"
        "pextuw     $10, $10, $9\n"
        "pcpyld     $7, $12, $11\n"
        "pcpyud     $9, $11, $12\n"
        "pcpyld     $11, $10, $8\n"
        "pcpyud     $12, $8, $10\n"
        "sq         $7, 0x0(%3)\n"
        "addiu      %0, %0, -0x1\n"
        "sq         $9, 0x10(%3)\n"
        "addiu      %1, %1, 0x10\n"
        "sq         $11, 0x20(%3)\n"
        "addiu      %2, %2, 0x10\n"
        "sq         $12, 0x30(%3)\n"
        "bnez       %0, 1b\n"
        "addiu      %3, %3, 0x40\n"
        ".set reorder\n"
        : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
        :
        : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_window8);
#ifdef SKIP_ASM
// Windows one block for the DTS analysis filterbank with the 8-tap prototype filter (DTSENC_windowBlock8Tap in the
// DevvyDont decomp; name kept func_), like DTSENC_window6 with eight taps. One hand-written VU0/MMI block.
void DTSENC_window8(void* input, void* weights, void* out)
{
    int i = 16; /* 16 passes, four outputs each */
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n"
        "lqc2       $vf1, 0x0(%2)\n"
        "lqc2       $vf2, 0x100(%2)\n"
        "lqc2       $vf3, 0x200(%2)\n"
        "lqc2       $vf4, 0x300(%2)\n"
        "lqc2       $vf5, 0x400(%2)\n"
        "lqc2       $vf6, 0x500(%2)\n"
        "lqc2       $vf7, 0x600(%2)\n"
        "lqc2       $vf8, 0x700(%2)\n"
        "lqc2       $vf9, 0x0(%1)\n"
        "lqc2       $vf10, 0x80(%1)\n"
        "lqc2       $vf11, 0x100(%1)\n"
        "lqc2       $vf12, 0x180(%1)\n"
        "lqc2       $vf13, 0x200(%1)\n"
        "lqc2       $vf14, 0x280(%1)\n"
        "lqc2       $vf15, 0x300(%1)\n"
        "lqc2       $vf16, 0x380(%1)\n"
        "lqc2       $vf17, 0x400(%1)\n"
        "lqc2       $vf18, 0x480(%1)\n"
        "lqc2       $vf19, 0x500(%1)\n"
        "lqc2       $vf20, 0x580(%1)\n"
        "lqc2       $vf21, 0x600(%1)\n"
        "lqc2       $vf22, 0x680(%1)\n"
        "lqc2       $vf23, 0x700(%1)\n"
        "lqc2       $vf24, 0x780(%1)\n"
        "lqc2       $vf25, 0x800(%1)\n"
        "lqc2       $vf26, 0x880(%1)\n"
        "vmula.xyzw ACC, $vf1, $vf9\n"
        "vmadda.xyzw ACC, $vf2, $vf11\n"
        "vmadda.xyzw ACC, $vf3, $vf13\n"
        "vmadda.xyzw ACC, $vf4, $vf15\n"
        "vmadda.xyzw ACC, $vf5, $vf17\n"
        "vmadda.xyzw ACC, $vf6, $vf19\n"
        "vmadda.xyzw ACC, $vf7, $vf21\n"
        "vmadd.xyzw $vf9, $vf8, $vf23\n"
        "vmula.xyzw ACC, $vf1, $vf10\n"
        "vmadda.xyzw ACC, $vf2, $vf12\n"
        "vmadda.xyzw ACC, $vf3, $vf14\n"
        "vmadda.xyzw ACC, $vf4, $vf16\n"
        "vmadda.xyzw ACC, $vf5, $vf18\n"
        "vmadda.xyzw ACC, $vf6, $vf20\n"
        "vmadda.xyzw ACC, $vf7, $vf22\n"
        "vmadd.xyzw $vf10, $vf8, $vf24\n"
        "vmula.xyzw ACC, $vf1, $vf11\n"
        "vmadda.xyzw ACC, $vf2, $vf13\n"
        "vmadda.xyzw ACC, $vf3, $vf15\n"
        "vmadda.xyzw ACC, $vf4, $vf17\n"
        "vmadda.xyzw ACC, $vf5, $vf19\n"
        "vmadda.xyzw ACC, $vf6, $vf21\n"
        "vmadda.xyzw ACC, $vf7, $vf23\n"
        "vmadd.xyzw $vf11, $vf8, $vf25\n"
        "vmula.xyzw ACC, $vf1, $vf12\n"
        "vmadda.xyzw ACC, $vf2, $vf14\n"
        "vmadda.xyzw ACC, $vf3, $vf16\n"
        "vmadda.xyzw ACC, $vf4, $vf18\n"
        "vmadda.xyzw ACC, $vf5, $vf20\n"
        "vmadda.xyzw ACC, $vf6, $vf22\n"
        "vmadda.xyzw ACC, $vf7, $vf24\n"
        "vmadd.xyzw $vf12, $vf8, $vf26\n"
        "qmfc2.ni   $7, $vf9\n"
        "qmfc2.ni   $8, $vf10\n"
        "qmfc2.ni   $9, $vf11\n"
        "qmfc2.ni   $10, $vf12\n"
        "pextlw     $11, $8, $7\n"
        "pextuw     $8, $8, $7\n"
        "pextlw     $12, $10, $9\n"
        "pextuw     $10, $10, $9\n"
        "pcpyld     $7, $12, $11\n"
        "pcpyud     $9, $11, $12\n"
        "pcpyld     $11, $10, $8\n"
        "pcpyud     $12, $8, $10\n"
        "sq         $7, 0x0(%3)\n"
        "addiu      %0, %0, -0x1\n"
        "sq         $9, 0x10(%3)\n"
        "addiu      %1, %1, 0x10\n"
        "sq         $11, 0x20(%3)\n"
        "addiu      %2, %2, 0x10\n"
        "sq         $12, 0x30(%3)\n"
        "bnez       %0, 1b\n"
        "addiu      %3, %3, 0x40\n"
        ".set reorder\n"
        : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
        :
        : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform1);
#ifdef SKIP_ASM
// First transform stage of the DTS filterbank on VU0 (DTSENC_transformStage1 in DevvyDont's decomp; name kept func_):
// four passes of a butterfly over mirrored rows (rows 0..3 / 32..35 against the back rows 28..31 / 60..63 of the
// 64-row block), the sums and differences stored back in place. One hand-written block with its own back pointer ($5)
// and counter ($2), as the retail loop keeps them in a1 and v0.
void DTSENC_transform1(void* src)
{
    __asm__ volatile(".set noreorder
"
                     "addiu      $2, $0, 4
"
                     "addiu      $5, %0, 0x1F0
"
                     "1:
"
                     "lqc2       $vf9, 0x200(%0)
"
                     "lqc2       $vf10, 0x210(%0)
"
                     "lqc2       $vf11, 0x220(%0)
"
                     "lqc2       $vf12, 0x230(%0)
"
                     "lqc2       $vf13, 0x1d0($5)
"
                     "lqc2       $vf14, 0x1e0($5)
"
                     "lqc2       $vf15, 0x1f0($5)
"
                     "lqc2       $vf16, 0x200($5)
"
                     "lqc2       $vf1, 0x0(%0)
"
                     "lqc2       $vf2, 0x10(%0)
"
                     "lqc2       $vf3, 0x20(%0)
"
                     "lqc2       $vf4, 0x30(%0)
"
                     "lqc2       $vf5, -0x30($5)
"
                     "lqc2       $vf6, -0x20($5)
"
                     "lqc2       $vf7, -0x10($5)
"
                     "lqc2       $vf8, 0x0($5)
"
                     "vadd.xyzw  $vf16, $vf9, $vf16
"
                     "vadd.xyzw  $vf15, $vf10, $vf15
"
                     "vadd.xyzw  $vf14, $vf11, $vf14
"
                     "vadd.xyzw  $vf13, $vf12, $vf13
"
                     "vsub.xyzw  $vf9, $vf1, $vf8
"
                     "vsub.xyzw  $vf10, $vf2, $vf7
"
                     "vsub.xyzw  $vf11, $vf3, $vf6
"
                     "vsub.xyzw  $vf12, $vf4, $vf5
"
                     "vsub.xyzw  $vf8, $vf8, $vf1
"
                     "vsub.xyzw  $vf7, $vf7, $vf2
"
                     "vsub.xyzw  $vf6, $vf6, $vf3
"
                     "vsub.xyzw  $vf5, $vf5, $vf4
"
                     "vsub.xyzw  $vf1, $vf9, $vf16
"
                     "vsub.xyzw  $vf2, $vf10, $vf15
"
                     "vsub.xyzw  $vf3, $vf11, $vf14
"
                     "vsub.xyzw  $vf4, $vf12, $vf13
"
                     "vsub.xyzw  $vf8, $vf8, $vf16
"
                     "vsub.xyzw  $vf7, $vf7, $vf15
"
                     "vsub.xyzw  $vf6, $vf6, $vf14
"
                     "vsub.xyzw  $vf5, $vf5, $vf13
"
                     "sqc2       $vf1, 0x0(%0)
"
                     "sqc2       $vf2, 0x10(%0)
"
                     "sqc2       $vf3, 0x20(%0)
"
                     "sqc2       $vf4, 0x30(%0)
"
                     "sqc2       $vf5, -0x30($5)
"
                     "sqc2       $vf6, -0x20($5)
"
                     "addiu      $2, $2, -1
"
                     "sqc2       $vf7, -0x10($5)
"
                     "addiu      %0, %0, 0x40
"
                     "sqc2       $vf8, 0x0($5)
"
                     "bnez       $2, 1b
"
                     "addiu      $5, $5, -0x40
"
                     ".set reorder
"
                     : "+r"(src)
                     :
                     : "$2", "$5", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform2);
#ifdef SKIP_ASM
// Four passes of eight vec4 rows on VU0 (DTSENC_transformStage2 in DevvyDont's decomp; name kept func_): each row is
// added to its successor, the last row carried into the next pass; the sums go out as dst[0..3] and dst[0x10..0x13]
// (in vec4s). One hand-written block, as the retail loop interleaves the counter and pointer updates.
void DTSENC_transform2(void* src, void* dst)
{
    int i = 4;
    __asm__ volatile(".set noreorder\n"
                     "vsub.xyzw  $vf1, $vf0, $vf0\n"
                     "1:\n"
                     "lqc2       $vf2, 0x0(%1)\n"
                     "lqc2       $vf3, 0x10(%1)\n"
                     "lqc2       $vf4, 0x20(%1)\n"
                     "lqc2       $vf5, 0x30(%1)\n"
                     "lqc2       $vf6, 0x40(%1)\n"
                     "lqc2       $vf7, 0x50(%1)\n"
                     "lqc2       $vf8, 0x60(%1)\n"
                     "lqc2       $vf9, 0x70(%1)\n"
                     "vadd.xyzw  $vf1, $vf1, $vf2\n"
                     "vadd.xyzw  $vf2, $vf2, $vf3\n"
                     "vadd.xyzw  $vf3, $vf3, $vf4\n"
                     "vadd.xyzw  $vf4, $vf4, $vf5\n"
                     "vadd.xyzw  $vf5, $vf5, $vf6\n"
                     "vadd.xyzw  $vf6, $vf6, $vf7\n"
                     "vadd.xyzw  $vf7, $vf7, $vf8\n"
                     "vadd.xyzw  $vf8, $vf8, $vf9\n"
                     "sqc2       $vf2, 0x0(%2)\n"
                     "sqc2       $vf4, 0x10(%2)\n"
                     "sqc2       $vf6, 0x20(%2)\n"
                     "sqc2       $vf8, 0x30(%2)\n"
                     "sqc2       $vf1, 0x100(%2)\n"
                     "sqc2       $vf3, 0x110(%2)\n"
                     "addiu      %0, %0, -1\n"
                     "sqc2       $vf5, 0x120(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf7, 0x130(%2)\n"
                     "vmove.xyzw $vf1, $vf9\n"
                     "bnez       %0, 1b\n"
                     "addiu      %2, %2, 0x40\n"
                     ".set reorder\n"
                     : "+r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform3);
#ifdef SKIP_ASM
// A stage of the DTS filterbank transform (DTSENC_transformStage3 in the DevvyDont decomp; name kept func_), in small
// VU0 inline-asm steps.
static inline void vu0LoadRows16(const tV4 *p) {
    __asm__ volatile(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x10(%0)\n"
        "lqc2       $vf3, 0x20(%0)\n"
        "lqc2       $vf4, 0x30(%0)\n"
        "lqc2       $vf5, 0x40(%0)\n"
        "lqc2       $vf6, 0x50(%0)\n"
        "lqc2       $vf7, 0x60(%0)\n"
        "lqc2       $vf8, 0x70(%0)\n"
        "lqc2       $vf9, 0x80(%0)\n"
        "lqc2       $vf10, 0x90(%0)\n"
        "lqc2       $vf11, 0xA0(%0)\n"
        "lqc2       $vf12, 0xB0(%0)\n"
        "lqc2       $vf13, 0xC0(%0)\n"
        "lqc2       $vf14, 0xD0(%0)\n"
        "lqc2       $vf15, 0xE0(%0)\n"
        "lqc2       $vf16, 0xF0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreFirstRow(tV4 *d) {
    __asm__ volatile("sqc2       $vf1, 0x80(%0)\n" : : "r"(d) : "memory");
}

static inline void vu0AddNext1to15(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf1, $vf1, $vf2\n"
        "vadd.xyzw  $vf2, $vf2, $vf3\n"
        "vadd.xyzw  $vf3, $vf3, $vf4\n"
        "vadd.xyzw  $vf4, $vf4, $vf5\n"
        "vadd.xyzw  $vf5, $vf5, $vf6\n"
        "vadd.xyzw  $vf6, $vf6, $vf7\n"
        "vadd.xyzw  $vf7, $vf7, $vf8\n"
        "vadd.xyzw  $vf8, $vf8, $vf9\n"
        "vadd.xyzw  $vf9, $vf9, $vf10\n"
        "vadd.xyzw  $vf10, $vf10, $vf11\n"
        "vadd.xyzw  $vf11, $vf11, $vf12\n"
        "vadd.xyzw  $vf12, $vf12, $vf13\n"
        "vadd.xyzw  $vf13, $vf13, $vf14\n"
        "vadd.xyzw  $vf14, $vf14, $vf15\n"
        "vadd.xyzw  $vf15, $vf15, $vf16\n");
}

static inline void vu0StoreOddSums(tV4 *d) {
    __asm__ volatile(
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf3, 0x10(%0)\n"
        "sqc2       $vf5, 0x20(%0)\n"
        "sqc2       $vf7, 0x30(%0)\n"
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf11, 0x50(%0)\n"
        "sqc2       $vf13, 0x60(%0)\n"
        "sqc2       $vf15, 0x70(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0StoreEvenSums(tV4 *d) {
    __asm__ volatile(
        "sqc2       $vf2, 0x90(%0)\n"
        "sqc2       $vf4, 0xA0(%0)\n"
        "sqc2       $vf6, 0xB0(%0)\n"
        "sqc2       $vf8, 0xC0(%0)\n"
        "sqc2       $vf10, 0xD0(%0)\n"
        "sqc2       $vf12, 0xE0(%0)\n"
        "sqc2       $vf14, 0xF0(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0LoadEvenRows(const tV4 *p) {
    __asm__ volatile(
        "lqc2       $vf1, 0x100(%0)\n"
        "lqc2       $vf2, 0x120(%0)\n"
        "lqc2       $vf3, 0x140(%0)\n"
        "lqc2       $vf4, 0x160(%0)\n"
        "lqc2       $vf5, 0x180(%0)\n"
        "lqc2       $vf6, 0x1A0(%0)\n"
        "lqc2       $vf7, 0x1C0(%0)\n"
        "lqc2       $vf8, 0x1E0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreCopy8(tV4 *d) {
    __asm__ volatile(
        "sqc2       $vf1, 0x100(%0)\n"
        "sqc2       $vf2, 0x110(%0)\n"
        "sqc2       $vf3, 0x120(%0)\n"
        "sqc2       $vf4, 0x130(%0)\n"
        "sqc2       $vf5, 0x140(%0)\n"
        "sqc2       $vf6, 0x150(%0)\n"
        "sqc2       $vf7, 0x160(%0)\n"
        "sqc2       $vf8, 0x170(%0)\n"
        : : "r"(d) : "memory");
}

static inline void vu0LoadOddRows(const tV4 *p) {
    __asm__ volatile(
        "lqc2       $vf1, 0x110(%0)\n"
        "lqc2       $vf2, 0x130(%0)\n"
        "lqc2       $vf3, 0x150(%0)\n"
        "lqc2       $vf4, 0x170(%0)\n"
        "lqc2       $vf5, 0x190(%0)\n"
        "lqc2       $vf6, 0x1B0(%0)\n"
        "lqc2       $vf7, 0x1D0(%0)\n"
        "lqc2       $vf8, 0x1F0(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreFirstRow2(tV4 *d) {
    __asm__ volatile("sqc2       $vf1, 0x180(%0)\n" : : "r"(d) : "memory");
}

static inline void vu0AddNext1to7(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf1, $vf1, $vf2\n"
        "vadd.xyzw  $vf2, $vf2, $vf3\n"
        "vadd.xyzw  $vf3, $vf3, $vf4\n"
        "vadd.xyzw  $vf4, $vf4, $vf5\n"
        "vadd.xyzw  $vf5, $vf5, $vf6\n"
        "vadd.xyzw  $vf6, $vf6, $vf7\n"
        "vadd.xyzw  $vf7, $vf7, $vf8\n");
}

static inline void vu0StoreSums7(tV4 *d) {
    __asm__ volatile(
        ".set noreorder\n"
        "sqc2       $vf1, 0x190(%0)\n"
        "sqc2       $vf2, 0x1A0(%0)\n"
        "sqc2       $vf3, 0x1B0(%0)\n"
        "sqc2       $vf4, 0x1C0(%0)\n"
        "sqc2       $vf5, 0x1D0(%0)\n"
        "sqc2       $vf6, 0x1E0(%0)\n"
        "sqc2       $vf7, 0x1F0(%0)\n"
        ".set reorder\n"
        : : "r"(d) : "memory");
}

void DTSENC_transform3(tV4 *src, tV4 *dst) {
    vu0LoadRows16(src);
    vu0StoreFirstRow(dst);
    vu0AddNext1to15();
    vu0StoreOddSums(dst);
    vu0StoreEvenSums(dst);
    vu0LoadEvenRows(src);
    vu0StoreCopy8(dst);
    vu0LoadOddRows(src);
    vu0StoreFirstRow2(dst);
    vu0AddNext1to7();
    vu0StoreSums7(dst);
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform4);
#ifdef SKIP_ASM
// Transform stage of the DTS filterbank on VU0 (DTSENC_transformStage4 in DevvyDont's decomp; name kept func_): the
// first block of eight vec4 rows adds each row to its successor, the next three blocks add the even rows pairwise
// (vf2+vf4, vf4+vf6, vf6+vf8), the odd rows passing through. One hand-written block (same style as DTSENC_transform5).
void DTSENC_transform4(void* src, void* dst)
{
    int i;
    __asm__ volatile(".set noreorder
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "sqc2       $vf1, 0x40(%2)
"
                     "vadd.xyzw  $vf1, $vf1, $vf2
"
                     "vadd.xyzw  $vf2, $vf2, $vf3
"
                     "vadd.xyzw  $vf3, $vf3, $vf4
"
                     "vadd.xyzw  $vf4, $vf4, $vf5
"
                     "vadd.xyzw  $vf5, $vf5, $vf6
"
                     "vadd.xyzw  $vf6, $vf6, $vf7
"
                     "vadd.xyzw  $vf7, $vf7, $vf8
"
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf5, 0x20(%2)
"
                     "sqc2       $vf7, 0x30(%2)
"
                     "sqc2       $vf2, 0x50(%2)
"
                     "addiu      %0, $0, 3
"
                     "sqc2       $vf4, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf6, 0x70(%2)
"
                     "addiu      %2, %2, 0x80
"
                     "1:
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf5, 0x20(%2)
"
                     "sqc2       $vf7, 0x30(%2)
"
                     "vadd.xyzw  $vf3, $vf2, $vf4
"
                     "vadd.xyzw  $vf4, $vf4, $vf6
"
                     "vadd.xyzw  $vf5, $vf6, $vf8
"
                     "sqc2       $vf2, 0x40(%2)
"
                     "sqc2       $vf3, 0x50(%2)
"
                     "addiu      %0, %0, -1
"
                     "sqc2       $vf4, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf5, 0x70(%2)
"
                     "bnez       %0, 1b
"
                     "addiu      %2, %2, 0x80
"
                     ".set reorder
"
                     : "=&r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform5);
#ifdef SKIP_ASM
// Transform stage of the DTS filterbank: pairwise row sums over four blocks of eight vec4 rows on VU0 (DTSENC_transformStage5
// in DevvyDont's decomp; name kept func_). The first block forms vf1+vf2, vf3+vf4, vf2+vf3 and vf6+vf8, the next three
// vf2+vf4 and vf6+vf8, the other rows passing through. One hand-written block, as the retail loop interleaves the
// counter and pointer updates with the stores (the same style as DTSENC_transform2).
void DTSENC_transform5(void* src, void* dst)
{
    int i;
    __asm__ volatile(".set noreorder
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "vadd.xyzw  $vf9, $vf1, $vf2
"
                     "vadd.xyzw  $vf10, $vf3, $vf4
"
                     "vadd.xyzw  $vf11, $vf2, $vf3
"
                     "vadd.xyzw  $vf12, $vf6, $vf8
"
                     "sqc2       $vf9, 0x0(%2)
"
                     "sqc2       $vf10, 0x10(%2)
"
                     "sqc2       $vf1, 0x20(%2)
"
                     "sqc2       $vf11, 0x30(%2)
"
                     "sqc2       $vf5, 0x40(%2)
"
                     "sqc2       $vf7, 0x50(%2)
"
                     "addiu      %0, $0, 3
"
                     "sqc2       $vf6, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf12, 0x70(%2)
"
                     "addiu      %2, %2, 0x80
"
                     "1:
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "vadd.xyzw  $vf9, $vf2, $vf4
"
                     "vadd.xyzw  $vf10, $vf6, $vf8
"
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf2, 0x20(%2)
"
                     "sqc2       $vf9, 0x30(%2)
"
                     "sqc2       $vf5, 0x40(%2)
"
                     "sqc2       $vf7, 0x50(%2)
"
                     "addiu      %0, %0, -1
"
                     "sqc2       $vf6, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf10, 0x70(%2)
"
                     "bnez       %0, 1b
"
                     "addiu      %2, %2, 0x80
"
                     ".set reorder
"
                     : "=&r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform6);
#ifdef SKIP_ASM
// The VU0 steps of the transform below, each a small inline-asm block (as in the DevvyDont decomp).
static inline void vu0LoadTwiddle(const tV4* p)
{
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0LoadRows1to8(const tV4* p)
{
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0ScaleHead()
{
    __asm__ volatile("vadd.xyzw $vf9, $vf1, $vf2\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n"
                     "vmulx.xyzw $vf9, $vf9, $vf16x\n");
}

static inline void vu0ButterflyHead()
{
    __asm__ volatile("vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0ScaleY2Z1()
{
    __asm__ volatile("vmuly.xyzw $vf2, $vf2, $vf16y\n"
                     "vmulz.xyzw $vf1, $vf1, $vf16z\n");
}

static inline void vu0StoreHeadInPlace(tV4* p)
{
    __asm__ volatile("sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     "sqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV2At10(tV4* p)
{
    __asm__ volatile("sqc2 $vf2, 0x10(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleEvenRows()
{
    __asm__ volatile("vmulx.xyzw $vf9, $vf2, $vf16x\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n");
}

static inline void vu0ButterflyPairs()
{
    __asm__ volatile("vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0StoreRows1to7(tV4* p)
{
    __asm__ volatile("sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV8At70(tV4* p)
{
    __asm__ volatile("sqc2 $vf8, 0x70(%0)\n" : : "r"(p) : "memory");
}

// One stage of the DTS filterbank's transform (DTSENC_transformStage6 in the DevvyDont decomp; name kept func_):
// twiddle-scaled butterflies done in place over four blocks of eight rows. The twiddle vector comes from the second
// argument.
void DTSENC_transform6(tV4* src, tV4* dst)
{
    int i;
    vu0LoadTwiddle(dst);
    vu0LoadRows1to8(src);
    vu0ScaleHead();
    vu0ButterflyHead();
    vu0ScaleY2Z1();
    vu0StoreHeadInPlace(src);
    i = 3;
    vu0StoreV2At10(src);
    src += 8;
top:
    vu0LoadRows1to8(src);
    vu0ScaleEvenRows();
    vu0ButterflyPairs();
    vu0StoreRows1to7(src);
    i--;
    vu0StoreV8At70(src);
    src += 8;
    if (i != 0)
        goto top;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform7);
#ifdef SKIP_ASM
// A stage of the DTS filterbank transform (DTSENC_transformStage7 in the DevvyDont decomp; name kept func_): sums and
// differences of row halves scaled by two twiddle vectors, four blocks of eight rows, in small VU0 inline-asm steps.
static inline void vu0LoadTwiddles15and16_FD60(const tV4 *p) {
    __asm__ volatile(
        "lqc2       $vf15, 0x0(%0)\n"
        "lqc2       $vf16, 0x10(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows1to4Head(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf4, $vf2\n"
        "vsub.xyzw  $vf12, $vf3, $vf1\n");
}

static inline void vu0ScaleHeadLanes(void) {
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0StoreResults4_FD60(void *p) {
    __asm__ volatile(
        "sqc2       $vf9, 0x0(%0)\n"
        "sqc2       $vf10, 0x10(%0)\n"
        "sqc2       $vf11, 0x20(%0)\n"
        "sqc2       $vf12, 0x30(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0AddSubRows5to8(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf5, $vf7\n"
        "vadd.xyzw  $vf10, $vf6, $vf8\n"
        "vsub.xyzw  $vf11, $vf6, $vf8\n"
        "vsub.xyzw  $vf12, $vf5, $vf7\n");
}

static inline void vu0StoreResults5and6_FD60(void *p) {
    __asm__ volatile(
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf10, 0x50(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreV11At60_FD60(void *p) {
    __asm__ volatile("sqc2       $vf11, 0x60(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0StoreV12At70Of_FD60(void *p) {
    __asm__ volatile("sqc2       $vf12, 0x70(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleLoopRows(void) {
    __asm__ volatile(
        "vmulx.xyzw $vf3, $vf3, $vf16x\n"
        "vmuly.xyzw $vf4, $vf4, $vf16y\n"
        "vmulx.xyzw $vf7, $vf7, $vf16x\n"
        "vmuly.xyzw $vf8, $vf8, $vf16y\n");
}

static inline void vu0AddSubRows1to4Loop(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf3\n"
        "vadd.xyzw  $vf10, $vf2, $vf4\n"
        "vsub.xyzw  $vf11, $vf2, $vf4\n"
        "vsub.xyzw  $vf12, $vf1, $vf3\n");
}

void DTSENC_transform7(tV4 *src, tV4 *dst, tV4 *output) {
    int i;
    vu0LoadTwiddles15and16_FD60(dst);
    vu0LoadRows1to8(src);
    vu0AddSubRows1to4Head();
    vu0ScaleHeadLanes();
    vu0StoreResults4_FD60(output);
    vu0AddSubRows5to8();
    vu0StoreResults5and6_FD60(output);
    i = 3;
    vu0StoreV11At60_FD60(output);
    src += 8;
    vu0StoreV12At70Of_FD60(output);
    output += 8;
top:
    vu0LoadRows1to8(src);
    vu0ScaleLoopRows();
    vu0AddSubRows1to4Loop();
    vu0StoreResults4_FD60(output);
    vu0AddSubRows5to8();
    vu0StoreResults5and6_FD60(output);
    i--;
    vu0StoreV11At60_FD60(output);
    src += 8;
    vu0StoreV12At70Of_FD60(output);
    output += 8;
    if (i != 0) goto top;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform8);
#ifdef SKIP_ASM
// A stage of the DTS filterbank transform (DTSENC_transformStage8 in the DevvyDont decomp; name kept func_), in small VU0 inline-asm steps.
static inline void vu0LoadTwiddles15and16(const tV4Int *p) {
    __asm__ volatile(
        "lqc2       $vf15, 0x0(%0)\n"
        "lqc2       $vf16, 0x10(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreResults4(void *p) {
    __asm__ volatile(
        "sqc2       $vf9, 0x0(%0)\n"
        "sqc2       $vf10, 0x10(%0)\n"
        "sqc2       $vf11, 0x20(%0)\n"
        "sqc2       $vf12, 0x30(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreResults5and6(void *p) {
    __asm__ volatile(
        "sqc2       $vf9, 0x40(%0)\n"
        "sqc2       $vf10, 0x50(%0)\n"
        : : "r"(p) : "memory");
}

static inline void vu0StoreV11At60(void *p) {
    __asm__ volatile("sqc2       $vf11, 0x60(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0StoreV12At70Of(void *p) {
    __asm__ volatile("sqc2       $vf12, 0x70(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0AddRowHalves(void) {
    __asm__ volatile(
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n");
}

static inline void vu0ScaleResultsBy15(void) {
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n");
}

static inline void vu0SubRowHalvesRev(void) {
    __asm__ volatile(
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n");
}

static inline void vu0ScaleResultsBy16(void) {
    __asm__ volatile(
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n");
}

static inline void vu0LoadTwiddle16At20(const tV4 *p) {
    __asm__ volatile("lqc2       $vf16, 0x20(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleRows5to8By16(void) {
    __asm__ volatile(
        "vmulx.xyzw $vf5, $vf5, $vf16x\n"
        "vmuly.xyzw $vf6, $vf6, $vf16y\n"
        "vmulz.xyzw $vf7, $vf7, $vf16z\n"
        "vmulw.xyzw $vf8, $vf8, $vf16w\n");
}

static inline void vu0SubRowHalves(void) {
    __asm__ volatile(
        "vsub.xyzw  $vf9, $vf4, $vf8\n"
        "vsub.xyzw  $vf10, $vf3, $vf7\n"
        "vsub.xyzw  $vf11, $vf2, $vf6\n"
        "vsub.xyzw  $vf12, $vf1, $vf5\n");
}

void DTSENC_transform8(tV4 *src, tV4 *dst, tV4 *output) {
    int i;
    vu0LoadTwiddles15and16(dst);
    vu0LoadRows1to8(src);
    vu0AddRowHalves();
    vu0ScaleResultsBy15();
    vu0StoreResults4(output);
    vu0SubRowHalvesRev();
    vu0ScaleResultsBy16();
    vu0StoreResults5and6(output);
    i = 3;
    vu0StoreV11At60(output);
    src += 8;
    vu0StoreV12At70Of(output);
    output += 8;
    vu0LoadTwiddle16At20(dst);
top:
    vu0LoadRows1to8(src);
    vu0ScaleRows5to8By16();
    vu0AddRowHalves();
    vu0StoreResults4(output);
    vu0SubRowHalves();
    vu0StoreResults5and6(output);
    i--;
    vu0StoreV11At60(output);
    src += 8;
    vu0StoreV12At70Of(output);
    output += 8;
    if (i != 0) goto top;
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform9);
#ifdef SKIP_ASM
// Transform stage of the DTS filterbank (DTSENC_transformStage9 in the DevvyDont decomp; name kept func_): butterfly add and subtract of matrix rows, scaled per lane, on VU0.
void DTSENC_transform9(void* in, void* scale, void* out)
{
    __asm__ volatile(
        ".set push\n"
        ".set noreorder\n"
        "lqc2       $vf15, 0x0(%1)\n"
        "lqc2       $vf16, 0x30(%1)\n"
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x10(%0)\n"
        "lqc2       $vf3, 0x20(%0)\n"
        "lqc2       $vf4, 0x30(%0)\n"
        "lqc2       $vf5, 0x80(%0)\n"
        "lqc2       $vf6, 0x90(%0)\n"
        "lqc2       $vf7, 0xA0(%0)\n"
        "lqc2       $vf8, 0xB0(%0)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "sqc2       $vf9, 0x0(%2)\n"
        "sqc2       $vf10, 0x10(%2)\n"
        "sqc2       $vf11, 0x20(%2)\n"
        "sqc2       $vf12, 0x30(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0xC0(%2)\n"
        "sqc2       $vf10, 0xD0(%2)\n"
        "sqc2       $vf11, 0xE0(%2)\n"
        "sqc2       $vf12, 0xF0(%2)\n"
        "lqc2       $vf15, 0x10(%1)\n"
        "lqc2       $vf16, 0x20(%1)\n"
        "lqc2       $vf1, 0x40(%0)\n"
        "lqc2       $vf2, 0x50(%0)\n"
        "lqc2       $vf3, 0x60(%0)\n"
        "lqc2       $vf4, 0x70(%0)\n"
        "lqc2       $vf5, 0xC0(%0)\n"
        "lqc2       $vf6, 0xD0(%0)\n"
        "lqc2       $vf7, 0xE0(%0)\n"
        "lqc2       $vf8, 0xF0(%0)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf15x\n"
        "vmuly.xyzw $vf10, $vf10, $vf15y\n"
        "vmulz.xyzw $vf11, $vf11, $vf15z\n"
        "vmulw.xyzw $vf12, $vf12, $vf15w\n"
        "sqc2       $vf9, 0x40(%2)\n"
        "sqc2       $vf10, 0x50(%2)\n"
        "sqc2       $vf11, 0x60(%2)\n"
        "sqc2       $vf12, 0x70(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x80(%2)\n"
        "sqc2       $vf10, 0x90(%2)\n"
        "sqc2       $vf11, 0xA0(%2)\n"
        "sqc2       $vf12, 0xB0(%2)\n"
        "lqc2       $vf1, 0x40(%1)\n"
        "lqc2       $vf2, 0x50(%1)\n"
        "lqc2       $vf9, 0x180(%0)\n"
        "lqc2       $vf10, 0x190(%0)\n"
        "lqc2       $vf11, 0x1A0(%0)\n"
        "lqc2       $vf12, 0x1B0(%0)\n"
        "lqc2       $vf13, 0x1C0(%0)\n"
        "lqc2       $vf14, 0x1D0(%0)\n"
        "lqc2       $vf15, 0x1E0(%0)\n"
        "lqc2       $vf16, 0x1F0(%0)\n"
        "vmulx.xyzw $vf9, $vf9, $vf1x\n"
        "vmuly.xyzw $vf10, $vf10, $vf1y\n"
        "vmulz.xyzw $vf11, $vf11, $vf1z\n"
        "vmulw.xyzw $vf12, $vf12, $vf1w\n"
        "vmulx.xyzw $vf13, $vf13, $vf2x\n"
        "vmuly.xyzw $vf14, $vf14, $vf2y\n"
        "vmulz.xyzw $vf15, $vf15, $vf2z\n"
        "vmulw.xyzw $vf16, $vf16, $vf2w\n"
        "lqc2       $vf4, 0x130(%0)\n"
        "lqc2       $vf3, 0x120(%0)\n"
        "lqc2       $vf2, 0x110(%0)\n"
        "lqc2       $vf1, 0x100(%0)\n"
        "vsub.xyzw  $vf5, $vf4, $vf12\n"
        "vsub.xyzw  $vf6, $vf3, $vf11\n"
        "vsub.xyzw  $vf7, $vf2, $vf10\n"
        "vsub.xyzw  $vf8, $vf1, $vf9\n"
        "vadd.xyzw  $vf1, $vf1, $vf9\n"
        "vadd.xyzw  $vf2, $vf2, $vf10\n"
        "vadd.xyzw  $vf3, $vf3, $vf11\n"
        "vadd.xyzw  $vf4, $vf4, $vf12\n"
        "sqc2       $vf1, 0x100(%2)\n"
        "sqc2       $vf2, 0x110(%2)\n"
        "sqc2       $vf3, 0x120(%2)\n"
        "sqc2       $vf4, 0x130(%2)\n"
        "sqc2       $vf5, 0x1C0(%2)\n"
        "sqc2       $vf6, 0x1D0(%2)\n"
        "sqc2       $vf7, 0x1E0(%2)\n"
        "sqc2       $vf8, 0x1F0(%2)\n"
        "lqc2       $vf4, 0x170(%0)\n"
        "lqc2       $vf3, 0x160(%0)\n"
        "lqc2       $vf2, 0x150(%0)\n"
        "lqc2       $vf1, 0x140(%0)\n"
        "vsub.xyzw  $vf5, $vf4, $vf16\n"
        "vsub.xyzw  $vf6, $vf3, $vf15\n"
        "vsub.xyzw  $vf7, $vf2, $vf14\n"
        "vsub.xyzw  $vf8, $vf1, $vf13\n"
        "vadd.xyzw  $vf1, $vf1, $vf13\n"
        "vadd.xyzw  $vf2, $vf2, $vf14\n"
        "vadd.xyzw  $vf3, $vf3, $vf15\n"
        "vadd.xyzw  $vf4, $vf4, $vf16\n"
        "sqc2       $vf1, 0x140(%2)\n"
        "sqc2       $vf2, 0x150(%2)\n"
        "sqc2       $vf3, 0x160(%2)\n"
        "sqc2       $vf4, 0x170(%2)\n"
        "sqc2       $vf5, 0x180(%2)\n"
        "sqc2       $vf6, 0x190(%2)\n"
        "sqc2       $vf7, 0x1A0(%2)\n"
        "sqc2       $vf8, 0x1B0(%2)\n"
        ".set pop\n"
        :
        : "r"(in), "r"(scale), "r"(out)
        : "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_transform10);
#ifdef SKIP_ASM
// Last stage of the DTS filterbank (DTSENC_transformStage10 in the DevvyDont decomp; name kept func_): scaled
// sums and differences of 8 vec4 pairs on VU0, stored with a stride.
void DTSENC_transform10(void* in, void* scale, void* out, int stride)
{
    __asm__ volatile(
        "lqc2       $vf16, 0x0(%2)\n"
        "lqc2       $vf1, 0x0(%1)\n"
        "lqc2       $vf2, 0x10(%1)\n"
        "lqc2       $vf3, 0x20(%1)\n"
        "lqc2       $vf4, 0x30(%1)\n"
        "lqc2       $vf5, 0x100(%1)\n"
        "lqc2       $vf6, 0x110(%1)\n"
        "lqc2       $vf7, 0x120(%1)\n"
        "lqc2       $vf8, 0x130(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x10(%2)\n"
        "lqc2       $vf1, 0x40(%1)\n"
        "lqc2       $vf2, 0x50(%1)\n"
        "lqc2       $vf3, 0x60(%1)\n"
        "lqc2       $vf4, 0x70(%1)\n"
        "lqc2       $vf5, 0x140(%1)\n"
        "lqc2       $vf6, 0x150(%1)\n"
        "lqc2       $vf7, 0x160(%1)\n"
        "lqc2       $vf8, 0x170(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x20(%2)\n"
        "lqc2       $vf1, 0x80(%1)\n"
        "lqc2       $vf2, 0x90(%1)\n"
        "lqc2       $vf3, 0xA0(%1)\n"
        "lqc2       $vf4, 0xB0(%1)\n"
        "lqc2       $vf5, 0x180(%1)\n"
        "lqc2       $vf6, 0x190(%1)\n"
        "lqc2       $vf7, 0x1A0(%1)\n"
        "lqc2       $vf8, 0x1B0(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x30(%2)\n"
        "lqc2       $vf1, 0xC0(%1)\n"
        "lqc2       $vf2, 0xD0(%1)\n"
        "lqc2       $vf3, 0xE0(%1)\n"
        "lqc2       $vf4, 0xF0(%1)\n"
        "lqc2       $vf5, 0x1C0(%1)\n"
        "lqc2       $vf6, 0x1D0(%1)\n"
        "lqc2       $vf7, 0x1E0(%1)\n"
        "lqc2       $vf8, 0x1F0(%1)\n"
        "vadd.xyzw  $vf9, $vf1, $vf5\n"
        "vadd.xyzw  $vf10, $vf2, $vf6\n"
        "vadd.xyzw  $vf11, $vf3, $vf7\n"
        "vadd.xyzw  $vf12, $vf4, $vf8\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x40(%2)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "lqc2       $vf16, 0x50(%2)\n"
        "lqc2       $vf8, 0x1B0(%1)\n"
        "lqc2       $vf7, 0x1A0(%1)\n"
        "lqc2       $vf6, 0x190(%1)\n"
        "lqc2       $vf5, 0x180(%1)\n"
        "lqc2       $vf4, 0xB0(%1)\n"
        "lqc2       $vf3, 0xA0(%1)\n"
        "lqc2       $vf2, 0x90(%1)\n"
        "lqc2       $vf1, 0x80(%1)\n"
        "vsub.xyzw  $vf9, $vf8, $vf4\n"
        "vsub.xyzw  $vf10, $vf7, $vf3\n"
        "vsub.xyzw  $vf11, $vf6, $vf2\n"
        "vsub.xyzw  $vf12, $vf5, $vf1\n"
        "vmulx.xyzw $vf9, $vf9, $vf16x\n"
        "vmuly.xyzw $vf10, $vf10, $vf16y\n"
        "vmulz.xyzw $vf11, $vf11, $vf16z\n"
        "vmulw.xyzw $vf12, $vf12, $vf16w\n"
        "sqc2       $vf9, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf10, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf11, 0x0(%0)\n"
        "addu       %0, %0, %3\n"
        "sqc2       $vf12, 0x0(%0)\n"
        ".set noreorder\n"
        ".set reorder\n"
        : "+r"(out)
        : "r"(in), "r"(scale), "r"(stride)
        : "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_bandpeaks);
#ifdef SKIP_ASM
// Finds the peak magnitude of each of the 24 subbands 16 samples (DTSENC_findBandPeaks in DevvyDont decomp; name kept func_): hand-written MMI over 6 blocks of 4 rows x 16 floats, storing the largest sign-masked integer of each row. One block.
void DTSENC_bandpeaks(void* src, float* dst)
{
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "pnor $14, $0, $0\n\t"
        "psrlw $14, $14, 1\n\t"
        "addiu $2, $0, 0x6\n\t"
        "1:\n\t"
        "lq $6, 0x0(%0)\n\t"
        "lq $7, 0x40(%0)\n\t"
        "lq $8, 0x80(%0)\n\t"
        "lq $9, 0xC0(%0)\n\t"
        "pand $6, $6, $14\n\t"
        "pand $7, $7, $14\n\t"
        "pand $8, $8, $14\n\t"
        "pand $9, $9, $14\n\t"
        "lq $10, 0x10(%0)\n\t"
        "lq $11, 0x50(%0)\n\t"
        "lq $12, 0x90(%0)\n\t"
        "lq $13, 0xD0(%0)\n\t"
        "pand $10, $10, $14\n\t"
        "pand $11, $11, $14\n\t"
        "pand $12, $12, $14\n\t"
        "pand $13, $13, $14\n\t"
        "pmaxw $6, $6, $10\n\t"
        "pmaxw $7, $7, $11\n\t"
        "pmaxw $8, $8, $12\n\t"
        "pmaxw $9, $9, $13\n\t"
        "lq $10, 0x20(%0)\n\t"
        "lq $11, 0x60(%0)\n\t"
        "lq $12, 0xA0(%0)\n\t"
        "lq $13, 0xE0(%0)\n\t"
        "pand $10, $10, $14\n\t"
        "pand $11, $11, $14\n\t"
        "pand $12, $12, $14\n\t"
        "pand $13, $13, $14\n\t"
        "pmaxw $6, $6, $10\n\t"
        "pmaxw $7, $7, $11\n\t"
        "pmaxw $8, $8, $12\n\t"
        "pmaxw $9, $9, $13\n\t"
        "lq $10, 0x30(%0)\n\t"
        "lq $11, 0x70(%0)\n\t"
        "lq $12, 0xB0(%0)\n\t"
        "lq $13, 0xF0(%0)\n\t"
        "pand $10, $10, $14\n\t"
        "pand $11, $11, $14\n\t"
        "pand $12, $12, $14\n\t"
        "pand $13, $13, $14\n\t"
        "pmaxw $6, $6, $10\n\t"
        "pmaxw $7, $7, $11\n\t"
        "pmaxw $8, $8, $12\n\t"
        "pmaxw $9, $9, $13\n\t"
        "pextlw $10, $7, $6\n\t"
        "pextuw $7, $7, $6\n\t"
        "pextlw $11, $9, $8\n\t"
        "pextuw $9, $9, $8\n\t"
        "pcpyld $6, $11, $10\n\t"
        "pcpyud $8, $10, $11\n\t"
        "pcpyld $10, $9, $7\n\t"
        "pcpyud $11, $7, $9\n\t"
        "pmaxw $6, $6, $8\n\t"
        "pmaxw $10, $10, $11\n\t"
        "addiu $2, $2, -0x1\n\t"
        "pmaxw $6, $6, $10\n\t"
        "addiu %0, %0, 0x100\n\t"
        "sq $6, 0x0(%1)\n\t"
        "bnez $2, 1b\n\t"
        "addiu %1, %1, 0x10\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst)
        :
        : "$2", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize12bit);
#ifdef SKIP_ASM
// Quantizes 16 floats to 12-bit codes: scales them, truncates and packs them as halfwords masked with 0xFFF (VU0 +
// MMI; DTSENC_quantize12Bit in DevvyDont's decomp, name kept func_). One hand-written block, as it is in retail.
void DTSENC_quantize12bit(void* in, void* out, float scale)
{
    __asm__ volatile("mfc1      $6, %2\n"
                     "qmtc2.ni  $6, $vf5\n"
                     "lqc2      $vf1, 0x0(%0)\n"
                     "addiu     $10, $0, 0xFFF\n"
                     "lqc2      $vf2, 0x10(%0)\n"
                     "pcpyh     $10, $10\n"
                     "lqc2      $vf3, 0x20(%0)\n"
                     "pcpyld    $10, $10, $10\n"
                     "lqc2      $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni  $6, $vf1\n"
                     "qmfc2.ni  $7, $vf2\n"
                     "qmfc2.ni  $8, $vf3\n"
                     "qmfc2.ni  $9, $vf4\n"
                     "ppach     $6, $7, $6\n"
                     "ppach     $8, $9, $8\n"
                     "pand      $6, $6, $10\n"
                     "pand      $8, $8, $10\n"
                     "sq        $6, 0x0(%1)\n"
                     "sq        $8, 0x10(%1)\n"
                     :
                     : "r"(in), "r"(out), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize10bit);
#ifdef SKIP_ASM
// Quantizes 16 floats to 10-bit codes: scales them, truncates and packs them as halfwords masked with 0x3FF (VU0 +
// MMI; DTSENC_quantize10Bit in DevvyDont's decomp, name kept func_). The same as DTSENC_quantize12bit with another mask.
void DTSENC_quantize10bit(void* in, void* out, float scale)
{
    __asm__ volatile("mfc1      $6, %2\n"
                     "qmtc2.ni  $6, $vf5\n"
                     "lqc2      $vf1, 0x0(%0)\n"
                     "addiu     $10, $0, 0x3FF\n"
                     "lqc2      $vf2, 0x10(%0)\n"
                     "pcpyh     $10, $10\n"
                     "lqc2      $vf3, 0x20(%0)\n"
                     "pcpyld    $10, $10, $10\n"
                     "lqc2      $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni  $6, $vf1\n"
                     "qmfc2.ni  $7, $vf2\n"
                     "qmfc2.ni  $8, $vf3\n"
                     "qmfc2.ni  $9, $vf4\n"
                     "ppach     $6, $7, $6\n"
                     "ppach     $8, $9, $8\n"
                     "pand      $6, $6, $10\n"
                     "pand      $8, $8, $10\n"
                     "sq        $6, 0x0(%1)\n"
                     "sq        $8, 0x10(%1)\n"
                     :
                     : "r"(in), "r"(out), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize8bit);
#ifdef SKIP_ASM
/* The DTS encoder's 8-bit quantizer (DevvyDont: DTSENC_quantize8Bit): scales 16 samples by scale on VU0,
   truncates them to integers and packs them to 16 bytes with MMI (ppach, ppacb). */
void DTSENC_quantize8bit(const float* samples, unsigned char* codes, float scale)
{
    __asm__ volatile("mfc1 $6, %2\n"
                     "qmtc2.ni $6, $vf5\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni $6, $vf1\n"
                     "qmfc2.ni $7, $vf2\n"
                     "qmfc2.ni $8, $vf3\n"
                     "qmfc2.ni $9, $vf4\n"
                     "ppach $6, $7, $6\n"
                     "ppach $8, $9, $8\n"
                     "ppacb $6, $8, $6\n"
                     "sq $6, 0x0(%1)\n"
                     :
                     : "r"(samples), "r"(codes), "f"(scale)
                     : "$6", "$7", "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_quantize5bit);
#ifdef SKIP_ASM
/* The DTS encoder's 5-bit quantizer (DevvyDont: DTSENC_quantize5Bit): as DTSENC_quantize8bit, with each packed byte
   masked to 0x1F. */
void DTSENC_quantize5bit(const float* samples, unsigned char* codes, float scale)
{
    __asm__ volatile("mfc1 $6, %2\n"
                     "qmtc2.ni $6, $vf5\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "addiu $10, $0, 0x1F1F\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "pcpyh $10, $10\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "pcpyld $10, $10, $10\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni $6, $vf1\n"
                     "qmfc2.ni $7, $vf2\n"
                     "qmfc2.ni $8, $vf3\n"
                     "qmfc2.ni $9, $vf4\n"
                     "ppach $6, $7, $6\n"
                     "ppach $8, $9, $8\n"
                     "ppacb $6, $8, $6\n"
                     "pand $6, $6, $10\n"
                     "sq $6, 0x0(%1)\n"
                     :
                     : "r"(samples), "r"(codes), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/dtsencoder", DTSENC_decimatelfe);
#ifdef SKIP_ASM
// Low-pass filters and decimates the LFE input into 8 samples for a DTS frame (DTSENC_decimateLfe in DevvyDont's decomp;
// name kept func_): for each of 8 outputs it runs 64 input samples through a three-stage filter with the coefficients in
// coef, keeping the filter state in state[0..5] across calls. Retail is hand-written FPU code (mula.s/madda.s/madd.s and
// trapping addi) that uses $f20..$f25 and $f31 without saving them, so the whole routine is one __asm__ volatile block
// and those registers are deliberately left out of the clobber list.
void DTSENC_decimatelfe(short* in, float* out, float* state, const float* coef)
{
    __asm__ volatile(".set noreorder
"
                     "addi       $8, %1, 0x20
"
                     "mtc1       $0, $f0
"
                     "lwc1       $f1, 0x0(%3)
"
                     "lwc1       $f2, 0x4(%3)
"
                     "lwc1       $f3, 0x8(%3)
"
                     "lwc1       $f4, 0xC(%3)
"
                     "lwc1       $f5, 0x10(%3)
"
                     "lwc1       $f6, 0x14(%3)
"
                     "lwc1       $f7, 0x18(%3)
"
                     "lwc1       $f8, 0x1C(%3)
"
                     "lwc1       $f9, 0x20(%3)
"
                     "lwc1       $f10, 0x24(%3)
"
                     "lwc1       $f11, 0x28(%3)
"
                     "lwc1       $f12, 0x2C(%3)
"
                     "lwc1       $f13, 0x30(%3)
"
                     "lwc1       $f20, 0x0(%2)
"
                     "lwc1       $f21, 0x4(%2)
"
                     "lwc1       $f22, 0x8(%2)
"
                     "lwc1       $f23, 0xC(%2)
"
                     "lwc1       $f24, 0x10(%2)
"
                     "lwc1       $f25, 0x14(%2)
"
                     "1:
"
                     "addi       $9, %0, 0x80
"
                     "2:
"
                     "lh         $12, 0x0(%0)
"
                     "mtc1       $12, $f31
"
                     "cvt.s.w    $f31, $f31
"
                     "mula.s     $f1, $f31
"
                     "madda.s    $f20, $f2
"
                     "madda.s    $f21, $f3
"
                     "addi       %0, %0, 0x2
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f20, $f4
"
                     "madda.s    $f21, $f5
"
                     "mov.s      $f20, $f21
"
                     "mov.s      $f21, $f31
"
                     "madda.s    $f22, $f6
"
                     "madda.s    $f23, $f7
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f22, $f8
"
                     "madda.s    $f23, $f9
"
                     "mov.s      $f22, $f23
"
                     "mov.s      $f23, $f31
"
                     "madda.s    $f24, $f10
"
                     "madda.s    $f25, $f11
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f24, $f12
"
                     "madda.s    $f25, $f13
"
                     "mov.s      $f24, $f25
"
                     "bne        $9, %0, 2b
"
                     "mov.s      $f25, $f31
"
                     "addi       %1, %1, 0x4
"
                     "madd.s     $f31, $f0, $f0
"
                     "bne        $8, %1, 1b
"
                     "swc1       $f31, -0x4(%1)
"
                     "swc1       $f20, 0x0(%2)
"
                     "swc1       $f21, 0x4(%2)
"
                     "swc1       $f22, 0x8(%2)
"
                     "swc1       $f23, 0xC(%2)
"
                     "swc1       $f24, 0x10(%2)
"
                     "swc1       $f25, 0x14(%2)
"
                     ".set reorder
"
                     : "+r"(in), "+r"(out)
                     : "r"(state), "r"(coef)
                     : "$8", "$9", "$12", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "memory");
}
#endif
