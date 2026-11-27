#include "common.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/quadtree.h"

INCLUDE_ASM("worldpainter/worldpainterman", func_002BAF08);

INCLUDE_ASM("worldpainter/worldpainterman", getQuadTreeContents__C18cWorldPainterLayerff);
#ifdef SKIP_ASM
int cWorldPainterLayer::getQuadTreeContents(float x, float y) const
{
    return m_pQuadTree->getLeaf(x, y)->getKey();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BAFB0);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB0E0);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB100);

INCLUDE_ASM("worldpainter/worldpainterman", __16cWorldPainterMan);
#ifdef SKIP_ASM
cWorldPainterMan::cWorldPainterMan()
{
    m_pCache = 0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", _$_16cWorldPainterMan);
#ifdef SKIP_ASM
cWorldPainterMan::~cWorldPainterMan()
{
    delete[] m_pCache;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", init__16cWorldPainterMani);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB2B8);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB318);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB348);

INCLUDE_ASM("worldpainter/worldpainterman", __20cWorldPainterSection);
#ifdef SKIP_ASM
cWorldPainterSection::cWorldPainterSection()
{
    m_iAsyncHandle = -1;
    m_pWPHeader = 0;
    m_iState = 0;
    m_iStreamed = 0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", _$_20cWorldPainterSection);
#ifdef SKIP_ASM
cWorldPainterSection::~cWorldPainterSection()
{
    if (m_pWPHeader != 0 && m_iStreamed == 0) {
        delete[] m_pWPHeader;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB3F0);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB4D8);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB570);

INCLUDE_ASM("worldpainter/worldpainterman", unload__20cWorldPainterSection);
#ifdef SKIP_ASM
// Frees the section's data (streamed data is not owned here).
void cWorldPainterSection::unload()
{
    if (m_pWPHeader != 0) {
        if (m_iStreamed == 0) {
            delete[] m_pWPHeader;
        }
        m_pWPHeader = 0;
    }
    m_iState = 0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", resolve__20cWorldPainterSection);

