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
        setMap(source->getHashName(i), kAnimIDInvalid);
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

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it: defined above them, GCC sees the
// initialiser and compiles them differently (the linked build takes the data from the asm piece).
const char* const cGameAnimMap::GameAnimNames[kGAD_Num] = {"G_GATEROCK", "G_SIT_CYC", "G_SIT_INTO_CRUISE", "FL_STAND_CYC", "FL_CRUISE_INTO_STAND", "RNORM_FWD_CYC", "RNORM_TURN_TS_1_CYC", "RNORM_TURN_TS_2_CYC", "RNORM_TURN_HS_1_CYC", "RNORM_TURN_HS_2_CYC", "RCROUCH_FWD_CYC", "RCROUCH_TURN_TS_1_CYC", "RCROUCH_TURN_TS_2_CYC", "RCROUCH_TURN_HS_1_CYC", "RCROUCH_TURN_HS_2_CYC", "RCROUCHSLOW_FWD_CYC", "RCROUCHSLOW_TURN_TS_CYC", "RCROUCHSLOW_TURN_HS_CYC", "RFAST_FWD_CYC", "RFAST_TURN_TS_1_CYC", "RFAST_TURN_TS_2_CYC", "RFAST_TURN_HS_1_CYC", "RFAST_TURN_HS_2_CYC", "RAIR_CROUCH_CYC", "RAIR_NORM_CYC", "RAIR_TS_CYC", "RAIR_HS_CYC", "RICE_FWD_CYC", "RICECROUCH_FWD_CYC", "RICE_TS_1_CYC", "RICE_TS_2_CYC", "RICE_HS_1_CYC", "RICE_HS_2_CYC", "R_BRAKE_FWD_CYC", "R_BRAKE_TS2_CYC", "R_BRAKE_TS_STOP_CYC", "R_BRAKE_HS2_CYC", "R_BRAKE_HS_STOP_CYC", "R_SWITCH", "R_GET_GOING", "R_BUCKLEOFF", "RNORM_BOB_HS_1_CYC", "RNORM_BOB_TS_1_CYC", "BP_NOSE_SWITCH", "BP_NOSE_INTO", "BP_NOSE_LAND", "BP_NOSE_OLLIE", "BP_NOSE_OUTOF", "BP_NOSE_CYC", "BP_NOSE_BAL_FWD_CYC", "BP_NOSE_BAL_BWD_CYC", "BP_NOSE_PIVOT_L", "BP_NOSE_PIVOT_R", "BP_TAIL_SWITCH", "BP_TAIL_INTO", "BP_TAIL_LAND", "BP_TAIL_OLLIE", "BP_TAIL_OUTOF", "BP_TAIL_CYC", "BP_TAIL_BAL_FWD_CYC", "BP_TAIL_BAL_BWD_CYC", "BP_TAIL_PIVOT_L", "BP_TAIL_PIVOT_R", "RS_FWD_CYC", "RS_BAL_L_CYC", "RS_BAL_R_CYC", "RSFS_FWD_CYC", "RSFS_BAL_L_CYC", "RSFS_BAL_R_CYC", "RSBS_FWD_CYC", "RSBS_BAL_L_CYC", "RSBS_BAL_R_CYC", "RSREG_INTO_FS", "RSREG_INTO_BS", "RSFS_INTO_REG", "RSFAKIE_INTO_FS", "RSFAKIE_INTO_BS", "RSBS_INTO_REG", "B_FROM_BEHIND", "B_FROM_FRONT", "B_FROM_TS", "B_HARD_FROM_TS", "B_FROM_HS", "B_HARD_FROM_HS", "L_NORMAL", "L_MEDIUM", "L_MEDIUM_2", "L_HARD", "L_SWITCH", "L_SWITCH_HARD", "L_RS_NORMAL", "L_RSBS_NORMAL", "L_RSFS_NORMAL", "L_SPIN_180_CCW", "L_SPIN_180_CW", "PW_JUMP", "PW_SPIN_BS", "PW_SPIN_FS", "PW_FLIP_BWD", "PW_FLIP_FWD", "PW_MISTY_BS", "PW_MISTY_FS", "PW_RODEO_BS", "PW_RODEO_FS", "PW_RS_SPIN_BS", "PW_RS_SPIN_FS", "PW_RS_FLIP_BWD", "PW_RS_FLIP_FWD", "PW_RSBS", "PW_RSBS_SPIN_BS", "PW_RSBS_SPIN_FS", "PW_RSBS_FLIP_BWD", "PW_RSBS_FLIP_FWD", "PW_RSFS", "PW_RSFS_SPIN_BS", "PW_RSFS_SPIN_FS", "PW_RSFS_FLIP_BWD", "PW_RSFS_FLIP_FWD", "A_INTO_AIR", "A_INTO_SPIN_BS", "A_INTO_SPIN_FS", "A_INTO_FLIP_BWD", "A_INTO_FLIP_FWD", "A_INTO_MISTY_BS", "A_INTO_MISTY_FS", "A_INTO_RODEO_BS", "A_INTO_RODEO_FS", "A_INTO_RSBS_AIR", "A_INTO_RSBS_SPIN_BS", "A_INTO_RSBS_SPIN_FS", "A_INTO_RSBS_FLIP_BWD", "A_INTO_RSBS_FLIP_FWD", "A_INTO_RSFS_AIR", "A_INTO_RSFS_SPIN_BS", "A_INTO_RSFS_SPIN_FS", "A_INTO_RSFS_FLIP_BWD", "A_INTO_RSFS_FLIP_FWD", "A_CYC_1", "A_CYC_2", "A_SWITCH", "A_SPIN_BS_CYC", "A_SPIN_FS_CYC", "A_FLIP_BWD_CYC", "A_FLIP_FWD_CYC", "A_MISTY_BS_CYC", "A_MISTY_FS_CYC", "A_RODEO_BS_CYC", "A_RODEO_FS_CYC", "A_OUTOF_AIR", "A_OUTOF_SPIN_BS", "A_OUTOF_SPIN_FS", "A_OUTOF_FLIP_BWD", "A_OUTOF_FLIP_FWD", "A_OUTOF_MISTY_BS", "A_OUTOF_MISTY_FS", "A_OUTOF_RODEO_BS", "A_OUTOF_RODEO_FS", "AADJ_INTO_ROT_L", "AADJ_INTO_ROT_R", "AADJ_INTO_ROT_BWD", "AADJ_INTO_ROT_FWD", "AADJ_INTO_ROT_BWDL", "AADJ_INTO_ROT_BWDR", "AADJ_INTO_ROT_FWDL", "AADJ_INTO_ROT_FWDR", "AADJ_ROT_L_CYC", "AADJ_ROT_R_CYC", "AADJ_ROT_BWD_CYC", "AADJ_ROT_FWD_CYC", "AADJ_ROT_BWDL_CYC", "AADJ_ROT_BWDR_CYC", "AADJ_ROT_FWDL_CYC", "AADJ_ROT_FWDR_CYC", "G_CHICKEN_SALAD", "G_INDY", "G_LEIN", "G_MELANCHOLY", "G_METHOD", "G_MUTE", "G_NOSE_GRAB", "G_SEATBELT", "G_SHIFTY", "G_SPAGHETTI", "G_STALEFISH", "G_STALEMASKY", "G_STIFFY", "G_SWISS_CHEESE", "G_TAIL_GRAB", "G_INDY_CYC", "G_MUTE_CYC", "G_METHOD_CYC", "G_STALEFISH_CYC", "G_NOSE_GRAB_CYC", "G_TAIL_GRAB_CYC", "TW_CHICKEN_SALAD", "TW_INDY", "TW_LEIN", "TW_MELANCHOLY", "TW_METHOD", "TW_MUTE", "TW_NOSE_GRAB", "TW_SEATBELT", "TW_SHIFTY", "TW_SPAGHETTI", "TW_STALEFISH", "TW_STALEMASKY", "TW_STIFFY", "TW_SWISS_CHEESE", "TW_TAIL_GRAB", "TW_INDY_CYC", "TW_MUTE_CYC", "TW_METHOD_CYC", "TW_STALEFISH_CYC", "TW_NOSE_GRAB_CYC", "TW_TAIL_GRAB_CYC", "UBER_INDY_1_L1", "UBER_INDY_1_L2", "UBER_INDY_1_L3", "UBER_INDY_2_L1", "UBER_INDY_2_L2", "UBER_INDY_2_L3", "UBER_METHOD_1_L1", "UBER_METHOD_1_L2", "UBER_METHOD_1_L3", "UBER_METHOD_2_L1", "UBER_METHOD_2_L2", "UBER_METHOD_2_L3", "UBER_MUTE_1_L1", "UBER_MUTE_1_L2", "UBER_MUTE_1_L3", "UBER_MUTE_2_L1", "UBER_MUTE_2_L2", "UBER_MUTE_2_L3", "UBER_STALEFISH_1_L1", "UBER_STALEFISH_1_L2", "UBER_STALEFISH_1_L3", "UBER_STALEFISH_2_L1", "UBER_STALEFISH_2_L2", "UBER_STALEFISH_2_L3", "UBER_NOSEGRAB_1_L1", "UBER_NOSEGRAB_1_L2", "UBER_NOSEGRAB_1_L3", "UBER_NOSEGRAB_2_L1", "UBER_NOSEGRAB_2_L2", "UBER_NOSEGRAB_2_L3", "UBER_TAILGRAB_1_L1", "UBER_TAILGRAB_1_L2", "UBER_TAILGRAB_1_L3", "UBER_TAILGRAB_2_L1", "UBER_TAILGRAB_2_L2", "UBER_TAILGRAB_2_L3", "UBER_TAIL_MAC", "UBER_TAIL_GROMMET", "UBER_TAIL_ELISE", "UBER_TAIL_KAORI", "UBER_TAIL_PSYMON", "UBER_NOSE_DEITER", "UBER_NOSE_MOBY", "UBER_NOSE_AERIEL", "UBER_NOSE_ROCO", "UBER_NOSE_ZOE", "UBER_NOSE_SKELETON", "UBER_NOSE_STRETCH", "UBER_NOSE_BEAVER", "UBER_TAIL_SNOWMAN", "UBER_INDY_1_L1_CYC", "UBER_INDY_1_L2_CYC", "UBER_INDY_1_L3_CYC", "UBER_INDY_2_L1_CYC", "UBER_INDY_2_L2_CYC", "UBER_INDY_2_L3_CYC", "UBER_METHOD_1_L1_CYC", "UBER_METHOD_1_L2_CYC", "UBER_METHOD_1_L3_CYC", "UBER_METHOD_2_L1_CYC", "UBER_METHOD_2_L2_CYC", "UBER_METHOD_2_L3_CYC", "UBER_MUTE_1_L1_CYC", "UBER_MUTE_1_L2_CYC", "UBER_MUTE_1_L3_CYC", "UBER_MUTE_2_L1_CYC", "UBER_MUTE_2_L2_CYC", "UBER_MUTE_2_L3_CYC", "UBER_STALEFISH_1_L1_CYC", "UBER_STALEFISH_1_L2_CYC", "UBER_STALEFISH_1_L3_CYC", "UBER_STALEFISH_2_L1_CYC", "UBER_STALEFISH_2_L2_CYC", "UBER_STALEFISH_2_L3_CYC", "UBER_NOSEGRAB_1_L1_CYC", "UBER_NOSEGRAB_1_L2_CYC", "UBER_NOSEGRAB_1_L3_CYC", "UBER_NOSEGRAB_2_L1_CYC", "UBER_NOSEGRAB_2_L2_CYC", "UBER_NOSEGRAB_2_L3_CYC", "UBER_TAILGRAB_1_L1_CYC", "UBER_TAILGRAB_1_L2_CYC", "UBER_TAILGRAB_1_L3_CYC", "UBER_TAILGRAB_2_L1_CYC", "UBER_TAILGRAB_2_L2_CYC", "UBER_TAILGRAB_2_L3_CYC", "UBER_TAIL_MAC_CYC", "UBER_TAIL_GROMMET_CYC", "UBER_TAIL_ELISE_CYC", "UBER_TAIL_KAORI_CYC", "UBER_TAIL_PSYMON_CYC", "UBER_NOSE_DEITER_CYC", "UBER_NOSE_MOBY_CYC", "UBER_NOSE_AERIEL_CYC", "UBER_NOSE_ROCO_CYC", "UBER_NOSE_ZOE_CYC", "UBER_NOSE_SKELETON_CYC", "UBER_NOSE_STRETCH_CYC", "UBER_NOSE_BEAVER_CYC", "UBER_TAIL_SNOWMAN_CYC", "REACT_NEG", "REACT_NEG_2", "REACT_NEG_3", "REACT_NEG_4", "REACT_NEG_5", "REACT_POS", "REACT_POS_2", "REACT_POS_3", "REACT_POS_4", "REACT_POS_5", "HEADCHECK_HS", "HEADCHECK_TS", "BLOCK", "PUNCH_TS", "PUNCH_HS", "BLOCK_CYC", "PUNCH_TS_CYC", "PUNCH_HS_CYC", "TAUNT_BWD", "TAUNT_BWD_2", "TAUNT_BWD_3", "TAUNT_BWD_4", "TAUNT_HS", "TAUNT_HS_2", "TAUNT_HS_3", "TAUNT_HS_4", "TAUNT_TS", "TAUNT_TS_2", "TAUNT_TS_3", "TAUNT_TS_4", "HPTS_INTO", "HPTS_BAL_THROUGH", "HPTS_BAL_REFLECT", "HPTS_TRANS_REFLECT", "HPTS_EXITBAL_THROUGH", "HPTS_EXITBAL_REFLECT", "HPHS_INTO", "HPHS_BAL_THROUGH", "HPHS_BAL_REFLECT", "HPHS_TRANS_REFLECT", "HPHS_EXITBAL_THROUGH", "HPHS_EXITBAL_REFLECT", "RSBS_INTO_FS_GRIND1", "RSREG_INTO_FS_GRIND1", "RSFAKIE_INTO_FS_GRIND1", "RSFS_INTO_FS_GRIND1", "RSFS_GRIND1_CYC", "RSFS_GRIND1_BAL_L", "RSFS_GRIND1_BAL_R", "RSFS_GRIND1_LAND", "RSFS_OUTOF_GRIND1", "RSBS_INTO_FS_GRIND2", "RSREG_INTO_FS_GRIND2", "RSFAKIE_INTO_FS_GRIND2", "RSFS_INTO_FS_GRIND2", "RSFS_GRIND2_CYC", "RSFS_GRIND2_BAL_L", "RSFS_GRIND2_BAL_R", "RSFS_GRIND2_LAND", "RSFS_OUTOF_GRIND2", "RSBS_INTO_FS_GRIND3", "RSREG_INTO_FS_GRIND3", "RSFAKIE_INTO_FS_GRIND3", "RSFS_INTO_FS_GRIND3", "RSFS_GRIND3_CYC", "RSFS_GRIND3_BAL_L", "RSFS_GRIND3_BAL_R", "RSFS_GRIND3_LAND", "RSFS_OUTOF_GRIND3", "RSBS_INTO_FS_GRIND4", "RSREG_INTO_FS_GRIND4", "RSFAKIE_INTO_FS_GRIND4", "RSFS_INTO_FS_GRIND4", "RSFS_GRIND4_CYC", "RSFS_GRIND4_BAL_L", "RSFS_GRIND4_BAL_R", "RSFS_GRIND4_LAND", "RSFS_OUTOF_GRIND4", "WH_GRND_FROM_LEFT_TO_ROLL_RIGHT_SIDE", "WH_GRND_FROM_RIGHT_TO_ROLL_LEFT_SIDE", "WH_GRND_FROM_BACK_TO_ROLL_FWD", "WH_GRND_FROM_BACK_TO_FWD_FACE_DOWN", "WH_GRND_FROM_FRONT_LOW_TO_CARTWHEEL_FWD", "WH_GRND_FROM_FRONT_TO_CARTWHEEL_BWD", "WH_GRND_FROM_FRONT_TO_FWD_FACE_UP", "WH_GRND_FROM_FRONT_TO_BWD_FACE_UP", "WH_GRND_FROM_FRONT_TO_ROLL_BWD", "WH_GRND_FROM_FRONT_TO_BWD_FACE_DOWN", "WH_AIR_FROM_LEFT_TO_ROLL_RIGHT_SIDE", "WH_AIR_FROM_RIGHT_TO_ROLL_LEFT_SIDE", "WH_AIR_FROM_BACK_TO_ROLL_FWD", "WH_AIR_FROM_BACK_TO_FWD_FACE_DOWN", "WH_AIR_FROM_FRONT_LOW_TO_CARTWHEEL_FWD", "WH_AIR_FROM_FRONT_TO_BWD_FACE_UP", "WH_AIR_FROM_FRONT_TO_BWD_FACE_DOWN", "WH_AIR_FROM_FRONT_TO_ROLL_BWD", "WH_AIR_FROM_FRONT_TO_CARTWHEEL_BWD", "WH_AIR_FROM_FRONT_TO_FWD_FACE_UP", "WH_LAND_TILT_FWD_TO_FWD_FACE_DOWN", "WH_LAND_TILT_BWD_TO_BWD_FACE_DOWN", "WH_LAND_ON_HEAD_TO_ROLL_FWD", "WH_LAND_ON_FEET_TO_CARTWHEEL_FWD", "WH_LAND_ON_FEET_TO_BWD_FACE_UP", "WH_LAND_ON_FEET_TO_FWD_FACE_DOWN", "WH_LAND_ON_FACE_TO_FWD_FACE_DOWN", "WH_LAND_ON_BACK_TO_FWD_FACE_UP", "WH_LAND_ON_LEFT_TO_ROLL_LEFT_SIDE", "WH_LAND_ON_RIGHT_TO_ROLL_RIGHT_SIDE", "WH_BP_NOSE_FWD_TO_FWD_FACE_DOWN", "WH_BP_TAIL_BWD_TO_FWD_FACE_UP", "WH_LB_FROM_FRONT_LOW_TO_FWD_FACE_DOWN", "WH_NB_FWD_FACE_DOWN", "WG_ROLL_RIGHT_SIDE", "WG_ROLL_LEFT_SIDE", "WG_ROLL_FWD", "WG_ROLL_BWD", "WG_CARTWHEEL_FWD", "WG_CARTWHEEL_BWD", "WG_FWD_FACE_DOWN", "WG_BWD_FACE_DOWN", "WG_FWD_FACE_UP", "WG_BWD_FACE_UP", "WG_NB_FWD_FACE_DOWN", "WGI_FWD_FACE_DOWN", "WGI_BWD_FACE_DOWN", "WGI_FWD_FACE_UP", "WGI_BWD_FACE_UP", "WGI_NB_FWD_FACE_DOWN", "WA_ROLL_RIGHT_SIDE", "WA_ROLL_LEFT_SIDE", "WA_ROLL_FWD", "WA_ROLL_BWD", "WA_CARTWHEEL_FWD", "WA_CARTWHEEL_BWD", "WA_FWD_FACE_DOWN", "WA_FWD_FACE_UP", "WA_BWD_FACE_DOWN", "WA_BWD_FACE_UP", "WA_NB_FWD_FACE_DOWN", "WGR_FROM_ROLL_RIGHT_SIDE", "WGR_FROM_ROLL_LEFT_SIDE", "WGR_FROM_ROLL_FWD", "WGR_FROM_ROLL_BWD", "WGR_FROM_CARTWHEEL_FWD", "WGR_FROM_CARTWHEEL_BWD", "WGR_FROM_FWD_FACE_DOWN", "WGR_FROM_BWD_FACE_DOWN", "WGR_FROM_FWD_FACE_UP", "WGR_FROM_BWD_FACE_UP", "WAR_FROM_ROLL_RIGHT_SIDE", "WAR_FROM_ROLL_LEFT_SIDE", "WAR_FROM_ROLL_FWD", "WAR_FROM_ROLL_BWD", "WAR_FROM_CARTWHEEL_FWD", "WAR_FROM_CARTWHEEL_BWD", "WAR_FROM_FWD_FACE_DOWN", "WAR_FROM_FWD_FACE_UP", "WAR_FROM_BWD_FACE_DOWN", "WAR_FROM_BWD_FACE_UP", "WS_NB_FWD_FACE_DOWN", "WS_FWD_FACE_DOWN", "SH_STOP_CYC", "SH_UP_CYC", "SH_DOWN_CYC", "SH_LEFT_CYC", "SH_RIGHT_CYC", "SH_FWD_CYC", "SH_BWD_CYC", "ST_STOP_CYC", "ST_UP_CYC", "ST_DOWN_CYC", "ST_LEFT_CYC", "ST_RIGHT_CYC", "ST_FWD_CYC", "ST_BWD_CYC", "SL_STOP_CYC", "SL_UP_CYC", "SL_DOWN_CYC", "SL_LEFT_CYC", "SL_RIGHT_CYC", "SL_FWD_CYC", "SL_BWD_CYC", "FE_A_CYC", "FE_GEAR_ELISE_CYC", "FE_GEAR_MOBY_CYC", "FE_GEAR_MAC_CYC", "FE_GEAR_GROMMET_CYC", "FE_GEAR_ZOE_CYC", "FE_GEAR_KAORI_CYC", "FE_GEAR_ARIELLE_CYC", "FE_GEAR_PSYMON_CYC", "FE_GEAR_DEITER_CYC", "FE_GEAR_ROCCO_CYC", "FE_CHARSEL_ALLEGRA", "FE_CHARSEL_ELISE", "FE_CHARSEL_GRIFF", "FE_CHARSEL_KAORI", "FE_CHARSEL_MAC", "FE_CHARSEL_MOBY", "FE_CHARSEL_NATE", "FE_CHARSEL_PSYMON", "FE_CHARSEL_VIGGO", "FE_CHARSEL_ZOE"};
#endif

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it (the linked build takes it from the asm piece).
// The blend priority of each rider animation sequencer (tAIAnimSequencerID, kSEQR_Num of them).
extern const int kSequencerPriority[6] = {3, 2, 1, 0, 0, 0};
#endif
