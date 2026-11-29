#include "common.h"
#include "visualfx/renderstateman.h"
#include "bx/memman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/quadtree.h"

INCLUDE_ASM("worldpainter/worldpainterman", resolve__18cWorldPainterLayer);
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

INCLUDE_ASM("worldpainter/worldpainterman", getQuadTreeContents__C18cWorldPainterLayerff);
#ifdef SKIP_ASM
int cWorldPainterLayer::getQuadTreeContents(float x, float y) const
{
    return m_pQuadTree->getLeaf(x, y)->getKey();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BAFB0);

INCLUDE_ASM("worldpainter/worldpainterman", func_002BB0E0);

INCLUDE_ASM("worldpainter/worldpainterman", __ne__FRC12tWPNameFieldT0);
#ifdef SKIP_ASM
bool operator!=(const tWPNameField& a, const tWPNameField& b)
{
    return a.m_resolved.m_nameId != b.m_resolved.m_nameId || a.m_resolved.m_resolvedTag != b.m_resolved.m_resolvedTag;
}
#endif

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
#ifdef SKIP_ASM
void cWorldPainterMan::init(int numSections)
{
    delete[] m_pCache;
    m_uiNumSections = numSections;
    cWorldPainterSection*& cache = m_pCache;
    cache = new ("cWorldPainterMan", 0x20000000, 0) cWorldPainterSection[numSections];
}
#endif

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

INCLUDE_ASM("worldpainter/worldpainterman", load__20cWorldPainterSectionUiP9tWPHeader);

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
#ifdef SKIP_ASM
// Throws away data of the wrong version, then turns the layer offsets (from the header) into pointers.
void cWorldPainterSection::resolve()
{
    if (m_pWPHeader != 0 && m_pWPHeader->m_iVersion != 16) {
        if (m_iStreamed == 0) {
            delete[] m_pWPHeader;
        }
        m_pWPHeader = 0;
    }
    if (m_pWPHeader == 0) {
        m_iState = 3;
        return;
    }
    cWorldPainterLayer** layer = getWPLayers();
    for (int i = 0; i < getNumWPLayers(); i++, layer++) {
        if (reinterpret_cast<int>(*layer) == -1) {
            *layer = 0;
        } else {
            *layer = reinterpret_cast<cWorldPainterLayer*>(reinterpret_cast<char*>(m_pWPHeader) + reinterpret_cast<int>(*layer));
            (*layer)->resolve();
        }
    }
    m_iState = 3;
}
#endif

