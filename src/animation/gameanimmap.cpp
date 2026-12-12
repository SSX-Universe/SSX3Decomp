#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "rideranim.h"
#endif
#include "animation/gameanimmap.h"
#include "bx/hashname.h"
#include <stdlib.h>
#include <string.h>
#include "ai/rideranim.h"
#include "animation/animdatabase.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// The unit's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF), the same as
// online/lobbyman's, but written with a layer of -1 (retail loads -1 and masks it). No source name; a
// descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(-1, 0xFFFFFF);
#endif

#include "confman/cfm_sav.h"

// .sdata
unsigned int* gameanimcmphack = 0;
cGameAnimMap* cGameAnimMap::TheGameAnimMap = 0;

// The game animation names that GameAnimNames points at.
INCLUDE_RODATA("animation/gameanimmap", D_0048A5E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A5F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A600);
INCLUDE_RODATA("animation/gameanimmap", D_0048A618);
INCLUDE_RODATA("animation/gameanimmap", D_0048A628);
INCLUDE_RODATA("animation/gameanimmap", D_0048A640);
INCLUDE_RODATA("animation/gameanimmap", D_0048A650);
INCLUDE_RODATA("animation/gameanimmap", D_0048A668);
INCLUDE_RODATA("animation/gameanimmap", D_0048A680);
INCLUDE_RODATA("animation/gameanimmap", D_0048A698);
INCLUDE_RODATA("animation/gameanimmap", D_0048A6B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A6C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A6D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A6F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A708);
INCLUDE_RODATA("animation/gameanimmap", D_0048A720);
INCLUDE_RODATA("animation/gameanimmap", D_0048A738);
INCLUDE_RODATA("animation/gameanimmap", D_0048A750);
INCLUDE_RODATA("animation/gameanimmap", D_0048A768);
INCLUDE_RODATA("animation/gameanimmap", D_0048A778);
INCLUDE_RODATA("animation/gameanimmap", D_0048A790);
INCLUDE_RODATA("animation/gameanimmap", D_0048A7A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A7C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A7D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A7E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A7F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A808);
INCLUDE_RODATA("animation/gameanimmap", D_0048A818);
INCLUDE_RODATA("animation/gameanimmap", D_0048A828);
INCLUDE_RODATA("animation/gameanimmap", D_0048A840);
INCLUDE_RODATA("animation/gameanimmap", D_0048A850);
INCLUDE_RODATA("animation/gameanimmap", D_0048A860);
INCLUDE_RODATA("animation/gameanimmap", D_0048A870);
INCLUDE_RODATA("animation/gameanimmap", D_0048A880);
INCLUDE_RODATA("animation/gameanimmap", D_0048A890);
INCLUDE_RODATA("animation/gameanimmap", D_0048A8A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A8B8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A8C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A8E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A8F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A900);
INCLUDE_RODATA("animation/gameanimmap", D_0048A910);
INCLUDE_RODATA("animation/gameanimmap", D_0048A928);
INCLUDE_RODATA("animation/gameanimmap", D_0048A940);
INCLUDE_RODATA("animation/gameanimmap", D_0048A950);
INCLUDE_RODATA("animation/gameanimmap", D_0048A960);
INCLUDE_RODATA("animation/gameanimmap", D_0048A970);
INCLUDE_RODATA("animation/gameanimmap", D_0048A980);
INCLUDE_RODATA("animation/gameanimmap", D_0048A990);
INCLUDE_RODATA("animation/gameanimmap", D_0048A9A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A9B8);
INCLUDE_RODATA("animation/gameanimmap", D_0048A9D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A9E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048A9F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA10);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA20);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA40);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA50);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA68);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA80);
INCLUDE_RODATA("animation/gameanimmap", D_0048AA90);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AAF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB10);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB20);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB40);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB50);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB60);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB70);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB80);
INCLUDE_RODATA("animation/gameanimmap", D_0048AB90);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ABF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC10);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC20);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC40);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC50);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC60);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC70);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC80);
INCLUDE_RODATA("animation/gameanimmap", D_0048AC90);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ACF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD10);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD20);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD40);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD50);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD60);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD70);
INCLUDE_RODATA("animation/gameanimmap", D_0048AD88);
INCLUDE_RODATA("animation/gameanimmap", D_0048ADA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ADB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ADC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048ADD8);
INCLUDE_RODATA("animation/gameanimmap", D_0048ADF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE10);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE20);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE40);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE50);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE60);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE70);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE80);
INCLUDE_RODATA("animation/gameanimmap", D_0048AE90);
INCLUDE_RODATA("animation/gameanimmap", D_0048AEA8);
INCLUDE_RODATA("animation/gameanimmap", D_0048AEC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AED8);
INCLUDE_RODATA("animation/gameanimmap", D_0048AEF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF00);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF18);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF30);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF48);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF60);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF70);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF80);
INCLUDE_RODATA("animation/gameanimmap", D_0048AF90);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048AFF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B000);
INCLUDE_RODATA("animation/gameanimmap", D_0048B010);
INCLUDE_RODATA("animation/gameanimmap", D_0048B020);
INCLUDE_RODATA("animation/gameanimmap", D_0048B038);
INCLUDE_RODATA("animation/gameanimmap", D_0048B050);
INCLUDE_RODATA("animation/gameanimmap", D_0048B068);
INCLUDE_RODATA("animation/gameanimmap", D_0048B080);
INCLUDE_RODATA("animation/gameanimmap", D_0048B098);
INCLUDE_RODATA("animation/gameanimmap", D_0048B0B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B0C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B0D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B0E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B100);
INCLUDE_RODATA("animation/gameanimmap", D_0048B118);
INCLUDE_RODATA("animation/gameanimmap", D_0048B130);
INCLUDE_RODATA("animation/gameanimmap", D_0048B148);
INCLUDE_RODATA("animation/gameanimmap", D_0048B160);
INCLUDE_RODATA("animation/gameanimmap", D_0048B170);
INCLUDE_RODATA("animation/gameanimmap", D_0048B180);
INCLUDE_RODATA("animation/gameanimmap", D_0048B198);
INCLUDE_RODATA("animation/gameanimmap", D_0048B1B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B1C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B1E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B1F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B210);
INCLUDE_RODATA("animation/gameanimmap", D_0048B220);
INCLUDE_RODATA("animation/gameanimmap", D_0048B230);
INCLUDE_RODATA("animation/gameanimmap", D_0048B240);
INCLUDE_RODATA("animation/gameanimmap", D_0048B250);
INCLUDE_RODATA("animation/gameanimmap", D_0048B260);
INCLUDE_RODATA("animation/gameanimmap", D_0048B270);
INCLUDE_RODATA("animation/gameanimmap", D_0048B280);
INCLUDE_RODATA("animation/gameanimmap", D_0048B290);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B2F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B300);
INCLUDE_RODATA("animation/gameanimmap", D_0048B310);
INCLUDE_RODATA("animation/gameanimmap", D_0048B320);
INCLUDE_RODATA("animation/gameanimmap", D_0048B330);
INCLUDE_RODATA("animation/gameanimmap", D_0048B348);
INCLUDE_RODATA("animation/gameanimmap", D_0048B358);
INCLUDE_RODATA("animation/gameanimmap", D_0048B368);
INCLUDE_RODATA("animation/gameanimmap", D_0048B378);
INCLUDE_RODATA("animation/gameanimmap", D_0048B388);
INCLUDE_RODATA("animation/gameanimmap", D_0048B398);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3B8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B3F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B408);
INCLUDE_RODATA("animation/gameanimmap", D_0048B418);
INCLUDE_RODATA("animation/gameanimmap", D_0048B428);
INCLUDE_RODATA("animation/gameanimmap", D_0048B440);
INCLUDE_RODATA("animation/gameanimmap", D_0048B458);
INCLUDE_RODATA("animation/gameanimmap", D_0048B470);
INCLUDE_RODATA("animation/gameanimmap", D_0048B480);
INCLUDE_RODATA("animation/gameanimmap", D_0048B490);
INCLUDE_RODATA("animation/gameanimmap", D_0048B4A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B4B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B4C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B4D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B4E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B500);
INCLUDE_RODATA("animation/gameanimmap", D_0048B518);
INCLUDE_RODATA("animation/gameanimmap", D_0048B530);
INCLUDE_RODATA("animation/gameanimmap", D_0048B548);
INCLUDE_RODATA("animation/gameanimmap", D_0048B560);
INCLUDE_RODATA("animation/gameanimmap", D_0048B570);
INCLUDE_RODATA("animation/gameanimmap", D_0048B580);
INCLUDE_RODATA("animation/gameanimmap", D_0048B590);
INCLUDE_RODATA("animation/gameanimmap", D_0048B5A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B5B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B5C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B5D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B5F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B608);
INCLUDE_RODATA("animation/gameanimmap", D_0048B620);
INCLUDE_RODATA("animation/gameanimmap", D_0048B638);
INCLUDE_RODATA("animation/gameanimmap", D_0048B650);
INCLUDE_RODATA("animation/gameanimmap", D_0048B668);
INCLUDE_RODATA("animation/gameanimmap", D_0048B680);
INCLUDE_RODATA("animation/gameanimmap", D_0048B698);
INCLUDE_RODATA("animation/gameanimmap", D_0048B6B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B6C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B6E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B6F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B710);
INCLUDE_RODATA("animation/gameanimmap", D_0048B728);
INCLUDE_RODATA("animation/gameanimmap", D_0048B740);
INCLUDE_RODATA("animation/gameanimmap", D_0048B758);
INCLUDE_RODATA("animation/gameanimmap", D_0048B770);
INCLUDE_RODATA("animation/gameanimmap", D_0048B780);
INCLUDE_RODATA("animation/gameanimmap", D_0048B798);
INCLUDE_RODATA("animation/gameanimmap", D_0048B7A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B7B8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B7D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B7E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B7F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B810);
INCLUDE_RODATA("animation/gameanimmap", D_0048B820);
INCLUDE_RODATA("animation/gameanimmap", D_0048B830);
INCLUDE_RODATA("animation/gameanimmap", D_0048B848);
INCLUDE_RODATA("animation/gameanimmap", D_0048B860);
INCLUDE_RODATA("animation/gameanimmap", D_0048B878);
INCLUDE_RODATA("animation/gameanimmap", D_0048B890);
INCLUDE_RODATA("animation/gameanimmap", D_0048B8A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B8C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B8D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B8F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B908);
INCLUDE_RODATA("animation/gameanimmap", D_0048B920);
INCLUDE_RODATA("animation/gameanimmap", D_0048B938);
INCLUDE_RODATA("animation/gameanimmap", D_0048B950);
INCLUDE_RODATA("animation/gameanimmap", D_0048B968);
INCLUDE_RODATA("animation/gameanimmap", D_0048B980);
INCLUDE_RODATA("animation/gameanimmap", D_0048B998);
INCLUDE_RODATA("animation/gameanimmap", D_0048B9B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B9C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048B9E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048B9F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA10);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA28);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA40);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA58);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA70);
INCLUDE_RODATA("animation/gameanimmap", D_0048BA88);
INCLUDE_RODATA("animation/gameanimmap", D_0048BAA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BAB8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BAD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BAE8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB00);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB18);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB30);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB48);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB60);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB78);
INCLUDE_RODATA("animation/gameanimmap", D_0048BB90);
INCLUDE_RODATA("animation/gameanimmap", D_0048BBA8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BBC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BBD8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BBF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC08);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC20);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC38);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC50);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC68);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC80);
INCLUDE_RODATA("animation/gameanimmap", D_0048BC98);
INCLUDE_RODATA("animation/gameanimmap", D_0048BCB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BCC8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BCE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BCF8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD10);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD28);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD40);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD50);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD60);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD70);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD80);
INCLUDE_RODATA("animation/gameanimmap", D_0048BD90);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BDF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE00);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE10);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE20);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE30);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE40);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE50);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE60);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE70);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE80);
INCLUDE_RODATA("animation/gameanimmap", D_0048BE90);
INCLUDE_RODATA("animation/gameanimmap", D_0048BEA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BEB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BEC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BED0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BEE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BEF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF00);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF10);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF20);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF38);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF50);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF68);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF80);
INCLUDE_RODATA("animation/gameanimmap", D_0048BF98);
INCLUDE_RODATA("animation/gameanimmap", D_0048BFA8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BFC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048BFD8);
INCLUDE_RODATA("animation/gameanimmap", D_0048BFF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C008);
INCLUDE_RODATA("animation/gameanimmap", D_0048C020);
INCLUDE_RODATA("animation/gameanimmap", D_0048C038);
INCLUDE_RODATA("animation/gameanimmap", D_0048C050);
INCLUDE_RODATA("animation/gameanimmap", D_0048C068);
INCLUDE_RODATA("animation/gameanimmap", D_0048C080);
INCLUDE_RODATA("animation/gameanimmap", D_0048C090);
INCLUDE_RODATA("animation/gameanimmap", D_0048C0A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C0C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C0D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C0F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C108);
INCLUDE_RODATA("animation/gameanimmap", D_0048C120);
INCLUDE_RODATA("animation/gameanimmap", D_0048C138);
INCLUDE_RODATA("animation/gameanimmap", D_0048C150);
INCLUDE_RODATA("animation/gameanimmap", D_0048C160);
INCLUDE_RODATA("animation/gameanimmap", D_0048C178);
INCLUDE_RODATA("animation/gameanimmap", D_0048C190);
INCLUDE_RODATA("animation/gameanimmap", D_0048C1A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C1C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C1D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C1F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C208);
INCLUDE_RODATA("animation/gameanimmap", D_0048C220);
INCLUDE_RODATA("animation/gameanimmap", D_0048C230);
INCLUDE_RODATA("animation/gameanimmap", D_0048C248);
INCLUDE_RODATA("animation/gameanimmap", D_0048C260);
INCLUDE_RODATA("animation/gameanimmap", D_0048C278);
INCLUDE_RODATA("animation/gameanimmap", D_0048C290);
INCLUDE_RODATA("animation/gameanimmap", D_0048C2A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C2C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C2D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C2F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C300);
INCLUDE_RODATA("animation/gameanimmap", D_0048C318);
INCLUDE_RODATA("animation/gameanimmap", D_0048C330);
INCLUDE_RODATA("animation/gameanimmap", D_0048C348);
INCLUDE_RODATA("animation/gameanimmap", D_0048C360);
INCLUDE_RODATA("animation/gameanimmap", D_0048C388);
INCLUDE_RODATA("animation/gameanimmap", D_0048C3B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C3D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C3F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C420);
INCLUDE_RODATA("animation/gameanimmap", D_0048C448);
INCLUDE_RODATA("animation/gameanimmap", D_0048C470);
INCLUDE_RODATA("animation/gameanimmap", D_0048C498);
INCLUDE_RODATA("animation/gameanimmap", D_0048C4B8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C4E0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C508);
INCLUDE_RODATA("animation/gameanimmap", D_0048C530);
INCLUDE_RODATA("animation/gameanimmap", D_0048C550);
INCLUDE_RODATA("animation/gameanimmap", D_0048C578);
INCLUDE_RODATA("animation/gameanimmap", D_0048C5A0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C5C8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C5F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C610);
INCLUDE_RODATA("animation/gameanimmap", D_0048C638);
INCLUDE_RODATA("animation/gameanimmap", D_0048C660);
INCLUDE_RODATA("animation/gameanimmap", D_0048C688);
INCLUDE_RODATA("animation/gameanimmap", D_0048C6B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C6D0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C6F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C718);
INCLUDE_RODATA("animation/gameanimmap", D_0048C740);
INCLUDE_RODATA("animation/gameanimmap", D_0048C768);
INCLUDE_RODATA("animation/gameanimmap", D_0048C788);
INCLUDE_RODATA("animation/gameanimmap", D_0048C7B0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C7D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C7F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C818);
INCLUDE_RODATA("animation/gameanimmap", D_0048C840);
INCLUDE_RODATA("animation/gameanimmap", D_0048C858);
INCLUDE_RODATA("animation/gameanimmap", D_0048C870);
INCLUDE_RODATA("animation/gameanimmap", D_0048C888);
INCLUDE_RODATA("animation/gameanimmap", D_0048C898);
INCLUDE_RODATA("animation/gameanimmap", D_0048C8A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C8C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C8D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C8F0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C908);
INCLUDE_RODATA("animation/gameanimmap", D_0048C918);
INCLUDE_RODATA("animation/gameanimmap", D_0048C928);
INCLUDE_RODATA("animation/gameanimmap", D_0048C940);
INCLUDE_RODATA("animation/gameanimmap", D_0048C958);
INCLUDE_RODATA("animation/gameanimmap", D_0048C970);
INCLUDE_RODATA("animation/gameanimmap", D_0048C980);
INCLUDE_RODATA("animation/gameanimmap", D_0048C990);
INCLUDE_RODATA("animation/gameanimmap", D_0048C9A8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C9C0);
INCLUDE_RODATA("animation/gameanimmap", D_0048C9D8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C9E8);
INCLUDE_RODATA("animation/gameanimmap", D_0048C9F8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA10);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA28);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA40);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA50);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA68);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA78);
INCLUDE_RODATA("animation/gameanimmap", D_0048CA90);
INCLUDE_RODATA("animation/gameanimmap", D_0048CAB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CAC8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CAE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CAF8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB10);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB28);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB40);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB58);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB70);
INCLUDE_RODATA("animation/gameanimmap", D_0048CB88);
INCLUDE_RODATA("animation/gameanimmap", D_0048CBA8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CBC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CBD8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CBF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC08);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC20);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC38);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC50);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC68);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC80);
INCLUDE_RODATA("animation/gameanimmap", D_0048CC98);
INCLUDE_RODATA("animation/gameanimmap", D_0048CCB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CCC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CCD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CCE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CCF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD00);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD10);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD20);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD30);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD40);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD50);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD60);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD70);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD80);
INCLUDE_RODATA("animation/gameanimmap", D_0048CD90);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDA0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDB0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDD0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDE0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CDF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE00);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE10);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE28);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE40);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE50);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE68);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE78);
INCLUDE_RODATA("animation/gameanimmap", D_0048CE90);
INCLUDE_RODATA("animation/gameanimmap", D_0048CEA8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CEC0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CED8);
INCLUDE_RODATA("animation/gameanimmap", D_0048CEF0);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF08);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF20);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF38);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF50);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF60);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF70);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF80);
INCLUDE_RODATA("animation/gameanimmap", D_0048CF98);
INCLUDE_RODATA("animation/gameanimmap", D_0048CFB0);

INCLUDE_ASM("animation/gameanimmap", compareAnimSlots__FPCvT0);
#ifdef SKIP_ASM
int compareAnimSlots(const void* a, const void* b)
{
    int slotA = *static_cast<const int*>(a);
    int slotB = *static_cast<const int*>(b);
    return gameanimcmphack[slotA] < gameanimcmphack[slotB] ? -1 : 1;
}
#endif

INCLUDE_ASM("animation/gameanimmap", __12cGameAnimMap);
#ifdef SKIP_ASM
cGameAnimMap::cGameAnimMap()
{
    TheGameAnimMap = this;
}
#endif

INCLUDE_ASM("animation/gameanimmap", _$_12cGameAnimMap);
#ifdef SKIP_ASM
cGameAnimMap::~cGameAnimMap()
{
    TheGameAnimMap = 0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", initMap__12cGameAnimMap);
#ifdef SKIP_ASM
void cGameAnimMap::initMap()
{
    for (int i = 0; i < kGAD_Num; i++) {
        GameAnimHashes[i] = GetHashValue32(GameAnimNames[i]);
        GameAnimSort[i] = i;
    }
    gameanimcmphack = GameAnimHashes;
    qsort(GameAnimSort, kGAD_Num, sizeof(GameAnimSort[0]), compareAnimSlots);
    gameanimcmphack = 0;
    memset(GameAnimMap, -1, sizeof(GameAnimMap));
}
#endif

INCLUDE_ASM("animation/gameanimmap", lookupGAD__12cGameAnimMapUi);
#ifdef SKIP_ASM
int cGameAnimMap::lookupGAD(unsigned int hash)
{
    int low = 0;
    int high = kGAD_Num;
    while (low < high) {
        int middle = (low + high) / 2;
        int slot = GameAnimSort[middle];
        unsigned int slotHash = GameAnimHashes[slot];
        if (hash == slotHash) {
            return slot;
        }
        if (hash < slotHash) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setMap__12cGameAnimMapUiG7tAnimID);
#ifdef SKIP_ASM
void cGameAnimMap::setMap(unsigned int hash, tAnimID anim)
{
    int slot = lookupGAD(hash);
    if (slot >= 0) {
        GameAnimMap[slot] = anim;
    }
}
#endif

INCLUDE_ASM("animation/gameanimmap", addSource__12cGameAnimMapiP14cAdfDataSource);
#ifdef SKIP_ASM
// Filling the ID through a reference gives retail's read-modify-write of both bit-fields.
static inline void setAnimID(tAnimID& id, int sourceID, int animID)
{
    id.SourceID = sourceID;
    id.AnimID = animID;
}

void cGameAnimMap::addSource(int sourceID, cAdfDataSource* source)
{
    for (int i = 0; i < source->getNumAnims(); i++) {
        tAnimID anim;
        setAnimID(anim, sourceID, i);
        setMap(source->getHashName(i), anim);
    }
}
#endif

INCLUDE_ASM("animation/gameanimmap", remSource__12cGameAnimMapP14cAdfDataSource);
#ifdef SKIP_ASM
void cGameAnimMap::remSource(cAdfDataSource* source)
{
    for (int i = 0; i < source->getNumAnims(); i++) {
        setMap(source->getHashName(i), D_004A5950);
    }
}
#endif

INCLUDE_ASM("animation/gameanimmap", getAnimName__12cGameAnimMapG7tAnimID);
#ifdef SKIP_ASM
const char* cGameAnimMap::getAnimName(tAnimID anim)
{
    for (int i = 0; i < kGAD_Num; i++) {
        if (anim == GameAnimMap[i]) {
            return GameAnimNames[i];
        }
    }
    return D_0048A4C0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", testResolve__12cGameAnimMap);
#ifdef SKIP_ASM
// PSP name: the PSP class has a void testResolve() after remSource; it is empty on the PS2.
void cGameAnimMap::testResolve() {}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150B8__FPce);
#ifdef SKIP_ASM
char* func_003150B8(char* buffer, ...)
{
    return buffer;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150F8);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the region type above and cfm_sav.h's colours. Its symbol
// and its $I stub (func_00315A00) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("animation/gameanimmap", getFrameRateFactor__C14cRiderAnimBase);
#ifdef SKIP_ASM
float cRiderAnimBase::getFrameRateFactor() const
{
    return FrameRateFactor;
}
#endif

INCLUDE_ASM("animation/gameanimmap", getGraftingMask__C14cRiderAnimBase);
#ifdef SKIP_ASM
unsigned long cRiderAnimBase::getGraftingMask() const
{
    return GraftingMask;
}
#endif

INCLUDE_ASM("animation/gameanimmap", getOrientationOffset__C14cRiderAnimBase);
#ifdef SKIP_ASM
const tPose& cRiderAnimBase::getOrientationOffset() const
{
    return OrientationOffset;
}
#endif

INCLUDE_ASM("animation/gameanimmap", isFlipped__C14cRiderAnimBase);
#ifdef SKIP_ASM
bool cRiderAnimBase::isFlipped() const
{
    return IsFlipped;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setIsFlipped__14cRiderAnimBaseb);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setIsFlipped (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setFrameRateFactor__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setFrameRateFactor (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setHeadingOffset__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setHeadingOffset (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setOrientationOffset__14cRiderAnimBaseRC5tPose);
#ifdef SKIP_ASM
void cRiderAnimBase::setOrientationOffset(const tPose& offset)
{
    OrientationOffset = offset;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setGraftingMask__14cRiderAnimBaseUl);
#ifdef SKIP_ASM
void cRiderAnimBase::setGraftingMask(unsigned long mask)
{
    GraftingMask = mask;
}
#endif

INCLUDE_ASM("animation/gameanimmap", clearGraftingMask__14cRiderAnimBase);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::clearGraftingMask (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", moveFlag__14tAnimChanFlagsi);
#ifdef SKIP_ASM
void tAnimChanFlags::moveFlag(int bit)
{
    unsigned long mask = 1ul << bit;
    unsigned long moved = mask & Unknown0;
    Unknown0 &= ~mask;
    Unknown8 |= moved;
}
#endif

INCLUDE_ASM("animation/gameanimmap", isSet__C14tAnimChanFlagsi);
#ifdef SKIP_ASM
bool tAnimChanFlags::isSet(int bit) const
{
    unsigned long mask = 1ul << bit;
    return (Unknown0 & mask) != 0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_00315A00);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("animation/gameanimmap", _12cGameAnimMap$GameAnimNames);

INCLUDE_RODATA("animation/gameanimmap", _vt$14cRiderAnimBase);

INCLUDE_RODATA("animation/gameanimmap", kSequencerPriority);

