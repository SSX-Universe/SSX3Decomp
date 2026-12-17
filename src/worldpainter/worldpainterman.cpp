#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/player.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "world/world.h"
#include "visualfx/renderstateman.h"
#include "bx/memman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterlayer.h"
#include "worldpainter/quadtree.h"
#include "asyncfile.h"
#include "bx/bxstring.h"
#include "realmem.h"
#include "refpack.h"
#include "ui/uivector.h"
#include "render/visualeffectstest.h"
#include "render/graphicsman.h"
#include "worldpainter/worldpainterquery.h"
#include "confman/cfm_sav.h"

unsigned int cWorldPainterMan::m_iCurrSection = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3868[] = "WPFile";
char D_004A3870[] = "|";
char D_004A3878[] = ".swp";
#endif

INCLUDE_ASM("worldpainter/worldpainterman", __ne__FRC12tWPNameFieldT0);
#ifdef SKIP_ASM
bool operator!=(const tWPNameField& lhs, const tWPNameField& rhs)
{
    return lhs.m_nameId.m_id[0] != rhs.m_nameId.m_id[0] || lhs.m_nameId.m_id[1] != rhs.m_nameId.m_id[1];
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
void cWorldPainterMan::init(int iNumSections)
{
    delete[] m_pCache;
    m_uiNumSections = iNumSections;
    cWorldPainterSection*& cache = m_pCache;
    cache = new ("cWorldPainterMan", 0x20000000, 0) cWorldPainterSection[iNumSections];
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", update__16cWorldPainterMan);
#ifdef SKIP_ASM
void cWorldPainterMan::update()
{
    for (unsigned int i = 0; i < m_uiNumSections; i++) {
        m_pCache[i].update();
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", loadSection__16cWorldPainterManUiRC9cBXString);
#ifdef SKIP_ASM
void cWorldPainterMan::loadSection(unsigned int section, const cBXString& name)
{
    m_pCache[section].load(name);
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", load__16cWorldPainterManUiP9tWPHeader);
#ifdef SKIP_ASM
void cWorldPainterMan::load(unsigned int uiSectionID, tWPHeader* pData)
{
    m_pCache[uiSectionID].load(uiSectionID, pData);
}
#endif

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

INCLUDE_ASM("worldpainter/worldpainterman", update__20cWorldPainterSection);
#ifdef SKIP_ASM
// Once the section's file has loaded, takes it over, unpacking it if it is packed.
void cWorldPainterSection::update()
{
    if (m_iState == 1 && ASYNCFILE_getstatus(m_iAsyncHandle) == 1) {
        void* data = 0;
        int size = 0;
        ASYNCFILE_release(m_iAsyncHandle, &data, &size);
        if (data != 0 && size > 0) {
            int unpackedSize = unpacksizez(data);
            if (unpackedSize > 0) {
                m_pWPHeader = reinterpret_cast<tWPHeader*>(new ("WPFile", 0x20000000, 0) char[unpackedSize]);
                unpack(data, m_pWPHeader);
            } else {
                m_pWPHeader = reinterpret_cast<tWPHeader*>(new ("WPFile", 0x20000000, 0) char[size]);
                MEM_copy(m_pWPHeader, data, size);
            }
            MEM_free(data);
        }
        m_iState = 2;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", load__20cWorldPainterSectionRC9cBXString);
#ifdef SKIP_ASM
// Starts loading the section's data from its own file.
void cWorldPainterSection::load(const cBXString& name)
{
    m_iStreamed = 0;
    m_iAsyncHandle = ASYNCFILE_load("|" + name + ".swp", 0);
    if (m_iAsyncHandle > 0) {
        m_iState = 1;
    } else {
        m_iState = 2;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", load__20cWorldPainterSectionUiP9tWPHeader);
#ifdef SKIP_ASM
// Takes data that is already in memory; the section does not own it.
void cWorldPainterSection::load(unsigned int uiSectionID, tWPHeader* pData)
{
    m_iStreamed = 1;
    m_iState = 2;
    m_pWPHeader = pData;
    resolve();
}
#endif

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

INCLUDE_RODATA("worldpainter/worldpainterman", D_00483C68);

INCLUDE_ASM("worldpainter/worldpainterman", cWorldPainterManRender__Fv);
#ifdef SKIP_ASM
void cWorldPainterManRender()
{
    SSXApp->getGame()->getWorld()->m_pWorldPainterMan->render();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", render__16cWorldPainterMan);
#ifdef SKIP_ASM
#define WP_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WP_MAX(a, b) ((a) > (b) ? (a) : (b))

// The debug view (cVisualEffectsTest): draws the quad tree of the current section's selected layer in green.
void cWorldPainterMan::render()
{
    if (cVisualEffectsTest::Enable()) {
        cWorldPainterSection* section = &m_pCache[m_iCurrSection];
        if (section) {
            cWorldPainterLayer** layers = section->getWPLayers();
            if (layers) {
                // The layer ID clamped to the section's layers (min/max macros: each operand read again).
                cWorldPainterLayer* layer =
                    layers[WP_MIN(WP_MAX(cVisualEffectsTest::LayerId(), 0), section->getNumWPLayers() - 1)];
                if (layer) {
                    cQuadTree* tree = layer->m_pQuadTree;
                    if (tree) {
                        cGraphicsMan* graphics = GrMan;
                        graphics->PushDrawState();
                        graphics->SetDefaultDrawState();
                        tBxVertex verts[5];
                        for (int i = 0; i < 5; i++) {
                            tBxVertex* vert = &verts[i];
                            vert->a = 255;
                            vert->r = 0;
                            vert->g = 255;
                            vert->b = 0;
                            vert->one = 1.0f;
                            vert->pad = 0.0f;
                            vert->u = 0.0f;
                            vert->v = 0.0f;
                        }
                        t4Vector lo((int)tree->m_offsetX, (int)tree->m_offsetY, 0.0f, 1.0f);
                        t4Vector hi((int)(32768.0f / tree->m_scale + tree->m_offsetX),
                                    (int)(32768.0f / tree->m_scale + tree->m_offsetY), 0.0f, 1.0f);
                        render(tree, &tree->m_nodes[tree->m_root], verts, lo, hi);
                        graphics->PopDrawState();
                    }
                }
            }
        }
    }
}

#undef WP_MIN
#undef WP_MAX
#endif

INCLUDE_ASM("worldpainter/worldpainterman", render__16cWorldPainterManP9cQuadTreePC13tQuadTreeNodeP9tBxVertexR8t4VectorT4);
#ifdef SKIP_ASM
void cWorldPainterMan::render(cQuadTree* tree, const tQuadTreeNode* node, tBxVertex* vertlist, t4Vector& mincorner, t4Vector& maxcorner)
{
    if (node->isSubNode()) {
        t4Vector mid = (mincorner + maxcorner) / 2.0f;
        t4Vector left(mincorner.Vector.X, mid.Vector.Y, 0.0f, 1.0f);
        t4Vector right(maxcorner.Vector.X, mid.Vector.Y, 0.0f, 1.0f);
        t4Vector bottom(mid.Vector.X, mincorner.Vector.Y, 0.0f, 1.0f);
        t4Vector top(mid.Vector.X, maxcorner.Vector.Y, 0.0f, 1.0f);
        render(tree, &tree->m_nodes[node->getSubNode(0)], vertlist, mincorner, mid);
        render(tree, &tree->m_nodes[node->getSubNode(1)], vertlist, left, top);
        render(tree, &tree->m_nodes[node->getSubNode(2)], vertlist, bottom, right);
        render(tree, &tree->m_nodes[node->getSubNode(3)], vertlist, mid, maxcorner);
    } else {
        cGraphicsMan* graphics = GrMan;
        t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->getPosition();
        vertlist[0].p = t4Vector(mincorner.Vector.X, mincorner.Vector.Y, pos.Vector.Z, 1.0f);
        vertlist[1].p = t4Vector(maxcorner.Vector.X, mincorner.Vector.Y, pos.Vector.Z, 1.0f);
        vertlist[2].p = t4Vector(maxcorner.Vector.X, maxcorner.Vector.Y, pos.Vector.Z, 1.0f);
        vertlist[3].p = t4Vector(mincorner.Vector.X, maxcorner.Vector.Y, pos.Vector.Z, 1.0f);
        vertlist[4].p = t4Vector(mincorner.Vector.X, mincorner.Vector.Y, pos.Vector.Z, 1.0f);
        graphics->RenderLineStrip(5, reinterpret_cast<const tBxVertex*>(vertlist), 0);
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BBBF8__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_002BBBF8(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BBC38);
#ifdef SKIP_ASM
// A static initialiser that GCC builds from worldpainterquery.h's and cfm_sav.h's statics, in that order. Its
// symbol gets this name through config/static_inits.txt; its $I stub func_002BC4E0 is another _Unknown file.
#endif

INCLUDE_ASM("worldpainter/worldpainterman", func_002BC4E0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser above (named through config/static_inits.txt).
#endif
