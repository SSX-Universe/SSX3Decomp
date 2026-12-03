#include "common.h"
#include "visualfx/renderstateman.h"
#include "bx/memman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/quadtree.h"
#include "asyncfile.h"
#include "bx/bxstring.h"
#include "realmem.h"
#include "refpack.h"
#include "worldpainter/worldpainterquery.h"

INCLUDE_ASM("worldpainter/worldpainterlayer", resolve__18cWorldPainterLayer);
#ifdef SKIP_ASM
// Turns the saved offsets (from the layer) into pointers.
void cWorldPainterLayer::resolve()
{
    m_pQuadTree = reinterpret_cast<cQuadTree*>(reinterpret_cast<char*>(this) + reinterpret_cast<int>(m_pQuadTree));
    m_pQuadTree->resolve();
    m_pRegions = reinterpret_cast<tWPRegion*>(reinterpret_cast<char*>(this) + reinterpret_cast<int>(m_pRegions));
    tWPRegion* region = m_pRegions;
    for (int i = 0; i < m_iNumRegions; i++, region++) {
        if (reinterpret_cast<int>(region->Unknown4) != -1) {
            region->Unknown4 = reinterpret_cast<char*>(this) + reinterpret_cast<int>(region->Unknown4);
        } else {
            region->Unknown4 = 0;
        }
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterlayer", getQuadTreeContents__C18cWorldPainterLayerff);
#ifdef SKIP_ASM
int cWorldPainterLayer::getQuadTreeContents(float x, float y) const
{
    return m_pQuadTree->getLeaf(x, y)->getKey();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterlayer", func_002BAFB0);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from worldpainterquery.h's statics. Its symbol and its $I stub
// (func_002BB0E0) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("worldpainter/worldpainterlayer", func_002BB0E0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
