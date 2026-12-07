#include "common.h"
#include "render/rendertoggles.h"

// File name from the prototype builds' file list. cRenderToggles::update matches the PSP's step for step (the PS2 build
// has no cStatsMan::resetStats); the unit sits directly before render/screentint, as does its .sdata.

INCLUDE_ASM("render/renderToggles", update__14cRenderToggles);
