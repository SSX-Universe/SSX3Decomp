#include "common.h"
#include "world/worldcache.h"
#include "bx/appman.h"
#include "world/worldview.h"
#include "world/worldinterface.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include <string.h>

#ifdef SKIP_ASM
// The PSP build's tBoundBox::isOverlaping(const t4Vector&, const t4Vector&), touching included. It belongs in
// include/vector.h beside the t3Vector one, whose comparisons load the other way round.
static inline bool isOverlaping(const tBoundBox& box, const t4Vector& min, const t4Vector& max)
{
    return box.MinPoint.Vector.X <= max.Vector.X && box.MaxPoint.Vector.X >= min.Vector.X && box.MinPoint.Vector.Y <= max.Vector.Y && box.MaxPoint.Vector.Y >= min.Vector.Y
        && box.MinPoint.Vector.Z <= max.Vector.Z && box.MaxPoint.Vector.Z >= min.Vector.Z;
}
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A47E8[] = "ASKY";
char D_004A47F0[] = "BSKY";
char D_004A47F8[] = "CSKY";
char D_004A4800[] = "DSKY";
char D_004A4808[] = "ESKY";
#endif

INCLUDE_ASM("world/worldview", __10cWorldView);
#ifdef SKIP_ASM
cWorldView::cWorldView()
{
    reset();
}
#endif

INCLUDE_ASM("world/worldview", _$_10cWorldView);
#ifdef SKIP_ASM
cWorldView::~cWorldView()
{
    purge();
}
#endif

INCLUDE_ASM("world/worldview", init__10cWorldViewP17tStreamDataHeaderP11cWorldCache);
#ifdef SKIP_ASM
// Points the view at loaded stream data: the sections follow the header, then the BSP nodes (16-byte
// aligned), then the hulls. The file's node and hull indices are turned into pointers (-1 becomes null).
bool cWorldView::init(tStreamDataHeader* pHeader, cWorldCache* pWorldCache)
{
    mp_WorldCache = pWorldCache;
    mp_Hdr = pHeader;
    mp_Section = reinterpret_cast<tBxSection*>(pHeader + 1);
    char* data = reinterpret_cast<char*>(&mp_Section[pHeader->m_uiNumSections]);
    data = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(data) + 0xF) & 0xFFFFFFF0);
    tBxBSPNode* nodes = reinterpret_cast<tBxBSPNode*>(data);
    mp_Nodes = nodes;
    mp_Hulls = reinterpret_cast<tBxBSPHull*>(&nodes[pHeader->m_uiNumBSPNodes]);
    unsigned int i;
    for (i = 0; i < mp_Hdr->m_uiNumSections; i++) {
        mp_Section[i].m_pRootNode = &mp_Nodes[reinterpret_cast<int>(mp_Section[i].m_pRootNode)];
        mp_SectionState[i].state = kSection_Empty;
        mp_SectionState[i].priority = 0.0f;
    }
    for (i = 0; i < mp_Hdr->m_uiNumBSPNodes; i++) {
        int front = reinterpret_cast<int>(mp_Nodes[i].m_pFront);
        if (front >= 0) {
            mp_Nodes[i].m_pFront = &mp_Nodes[front];
        } else {
            mp_Nodes[i].m_pFront = 0;
        }
        int back = reinterpret_cast<int>(mp_Nodes[i].m_pBack);
        if (back >= 0) {
            mp_Nodes[i].m_pBack = &mp_Nodes[back];
        } else {
            mp_Nodes[i].m_pBack = 0;
        }
        int hull = reinterpret_cast<int>(mp_Nodes[i].m_pHull);
        if (hull >= 0) {
            mp_Nodes[i].m_pHull = &mp_Hulls[hull];
        } else {
            mp_Nodes[i].m_pHull = 0;
        }
    }
    m_WorldBoundBox.MinPoint = mp_Section[0].m_pRootNode->m_v4BoxMin;
    m_WorldBoundBox.MaxPoint = mp_Section[0].m_pRootNode->m_v4BoxMax;
    return true;
}
#endif

INCLUDE_ASM("world/worldview", purge__10cWorldView);
#ifdef SKIP_ASM
void cWorldView::purge() {}
#endif

INCLUDE_ASM("world/worldview", reset__10cWorldView);
#ifdef SKIP_ASM
// Forgets the loaded world: no sections, an empty bound box and both stream focuses at the origin.
void cWorldView::reset()
{
    mp_WorldCache = 0;
    mp_Hdr = 0;
    mp_Section = 0;
    mp_Nodes = 0;
    mp_Hulls = 0;
    m_WorldBoundBox.MinPoint = t4Vector::Origin;
    m_WorldBoundBox.MaxPoint = t4Vector::Origin;
    unsigned int i;
    for (i = 0; i < 64; i++) {
        mp_SectionState[i].state = kSection_Empty;
        mp_SectionState[i].priority = 0.0f;
    }
    for (i = 0; i < kStreamFocus_Num; i++) {
        m_StreamFocus[i].m_bActive = false;
        setFocus((eStreamFocusID)i, t4Vector::Origin, 0.0f);
    }
    m_uiNumSectionsLoaded = 0;
    m_uiNumSectionsActive = 0;
}
#endif

INCLUDE_ASM("world/worldview", update__10cWorldView);
#ifdef SKIP_ASM
// Moves every section on through its load states, then refreshes the stream focuses. The sky sections get the
// small memory blocks.
void cWorldView::update()
{
    if (!mp_Hdr) {
        return;
    }
    m_uiNumSectionsLoaded = 0;
    m_uiNumSectionsActive = 0;
    for (unsigned int i = 0; i < mp_Hdr->m_uiNumSections; i++) {
        switch (mp_SectionState[i].state) {
        case kSection_Empty:
            break;
        case kSection_LoadQueue:
            if (strncmp(mp_Section[i].m_sSectionName, "ASKY", 4) == 0
                || strncmp(mp_Section[i].m_sSectionName, "BSKY", 4) == 0
                || strncmp(mp_Section[i].m_sSectionName, "CSKY", 4) == 0
                || strncmp(mp_Section[i].m_sSectionName, "DSKY", 4) == 0
                || strncmp(mp_Section[i].m_sSectionName, "ESKY", 4) == 0) {
                mp_WorldCache->activateSectionMem(i, kWBlockMem_16k);
            } else {
                mp_WorldCache->activateSectionMem(i, kWBlockMem_128k);
            }
            mp_WorldCache->touchPage(mp_Section[i].m_iGlobalHull, mp_SectionState[i].priority);
            mp_WorldCache->setPageLock(mp_Section[i].m_iGlobalHull, true);
            mp_SectionState[i].state = kSection_Loading;
            break;
        case kSection_Loading:
            if (mp_WorldCache->isPageLoaded(mp_Section[i].m_iGlobalHull)) {
                mp_SectionState[i].state = kSection_Loaded;
                GrMan->SectionLoaded(i);
            }
            break;
        case kSection_UnLoading:
            if (mp_WorldCache->isPageEmpty(mp_Section[i].m_iGlobalHull)) {
                bool isEmpty = true;
                recursiveIsEmptyPages(mp_Section[i].m_pRootNode, isEmpty);
                if (isEmpty) {
                    mp_SectionState[i].state = kSection_Empty;
                    mp_WorldCache->deactivateSectionMem(i);
                    cWorldInterface::flushWorldLightCache();
                }
            }
            break;
        case kSection_Loaded:
            m_uiNumSectionsLoaded++;
            break;
        case kSection_Active:
            m_uiNumSectionsLoaded++;
            m_uiNumSectionsActive++;
            break;
        case kSection_UnLoadQueue:
            mp_WorldCache->flushPage(mp_Section[i].m_iGlobalHull);
            recursiveFlushPages(mp_Section[i].m_pRootNode);
            mp_SectionState[i].state = kSection_UnLoading;
            break;
        }
    }
    for (int focus = 0; focus < kStreamFocus_Num; focus++) {
        refreshStreamFocus(static_cast<eStreamFocusID>(focus));
    }
}
#endif

INCLUDE_ASM("world/worldview", recursiveFlushPages__10cWorldViewP10tBxBSPNode);
#ifdef SKIP_ASM
void cWorldView::recursiveFlushPages(tBxBSPNode* pNode)
{
    if (pNode->m_pHull) {
        mp_WorldCache->flushPage(pNode->m_pHull->m_uiHullIndex);
    }
    if (pNode->m_pFront) {
        recursiveFlushPages(pNode->m_pFront);
    }
    if (pNode->m_pBack) {
        recursiveFlushPages(pNode->m_pBack);
    }
}
#endif

INCLUDE_ASM("world/worldview", recursiveIsEmptyPages__10cWorldViewP10tBxBSPNodeRb);
#ifdef SKIP_ASM
// Clears isEmpty if any page under node still holds data.
void cWorldView::recursiveIsEmptyPages(tBxBSPNode* pNode, bool& bEmpty)
{
    if (!bEmpty) {
        return;
    }
    if (pNode->m_pHull) {
        if (!mp_WorldCache->isPageEmpty(pNode->m_pHull->m_uiHullIndex)) {
            bEmpty = false;
            return;
        }
    }
    if (pNode->m_pFront) {
        recursiveIsEmptyPages(pNode->m_pFront, bEmpty);
    }
    if (pNode->m_pBack && bEmpty) {
        recursiveIsEmptyPages(pNode->m_pBack, bEmpty);
    }
}
#endif

INCLUDE_ASM("world/worldview", setFocus__10cWorldView14eStreamFocusIDRC8t4Vectorf);
#ifdef SKIP_ASM
void cWorldView::setFocus(eStreamFocusID id, const t4Vector& pos, float fRadius)
{
    m_StreamFocus[id].m_v4LoadPos = pos;
    m_StreamFocus[id].m_fLoadRadius = fRadius >? 0.0f;
    m_StreamFocus[id].m_FocusBox = tBoundBox(pos);
    m_StreamFocus[id].m_FocusBox.expand(fRadius);
    m_StreamFocus[id].m_bFocusUpdate = true;
    m_StreamFocus[id].m_fSafeRadius = 0.0f;
    m_StreamFocus[id].m_fSafeTestRadius = 0.0f;
    m_StreamFocus[id].m_iFocusTick = 0;
}
#endif

INCLUDE_ASM("world/worldview", getFocus__10cWorldView14eStreamFocusIDR8t4VectorRf);
#ifdef SKIP_ASM
bool cWorldView::getFocus(eStreamFocusID id, t4Vector& pos, float& fsafeRadius)
{
    if (!m_StreamFocus[id].m_bActive)
    {
        return false;
    }
    refreshStreamFocus(id);
    pos = m_StreamFocus[id].m_v4LoadPos;
    fsafeRadius = m_StreamFocus[id].m_fSafeRadius - 0.5f;
    return fsafeRadius > 0.0f;
}
#endif

INCLUDE_ASM("world/worldview", getTestFocus__10cWorldView14eStreamFocusIDR8t4VectorRf);
#ifdef SKIP_ASM
bool cWorldView::getTestFocus(eStreamFocusID id, t4Vector& pos, float& fsafeRadius)
{
    if (!m_StreamFocus[id].m_bActive)
    {
        return false;
    }
    refreshStreamFocus(id);
    pos = m_StreamFocus[id].m_v4LoadPos;
    fsafeRadius = m_StreamFocus[id].m_fSafeTestRadius - 0.5f;
    return fsafeRadius > 0.0f;
}
#endif

INCLUDE_ASM("world/worldview", getNumSections__10cWorldView);
#ifdef SKIP_ASM
unsigned int cWorldView::getNumSections()
{
    if (!mp_Hdr)
    {
        return 0;
    }
    return mp_Hdr->m_uiNumSections;
}
#endif

INCLUDE_ASM("world/worldview", getSectionName__10cWorldViewUi);
#ifdef SKIP_ASM
const char* cWorldView::getSectionName(unsigned int id)
{
    if (mp_Hdr == 0 || id >= mp_Hdr->m_uiNumSections) {
        return 0;
    }
    return mp_Section[id].m_sSectionName;
}
#endif

INCLUDE_ASM("world/worldview", isSectionLoaded__10cWorldViewUi);
#ifdef SKIP_ASM
// Loaded or active.
bool cWorldView::isSectionLoaded(unsigned int id)
{
    if (mp_Hdr == 0 || id >= mp_Hdr->m_uiNumSections) {
        return false;
    }
    int state = mp_SectionState[id].state;
    return state == kSection_Loaded || state == kSection_Active;
}
#endif

INCLUDE_ASM("world/worldview", isSectionUnLoaded__10cWorldViewUi);
#ifdef SKIP_ASM
bool cWorldView::isSectionUnLoaded(unsigned int id)
{
    if (!mp_Hdr || id >= mp_Hdr->m_uiNumSections)
    {
        return false;
    }
    return mp_SectionState[id].state == kSection_Empty;
}
#endif

INCLUDE_ASM("world/worldview", loadSection__10cWorldViewUif);
#ifdef SKIP_ASM
// Queues a section for loading (or cancels a queued unload). Fails only while it's unloading.
bool cWorldView::loadSection(unsigned int id, float fPriority)
{
    if (mp_Hdr && id < mp_Hdr->m_uiNumSections)
    {
        mp_SectionState[id].priority = fPriority;
        switch (mp_SectionState[id].state)
        {
        case kSection_Empty:
            mp_SectionState[id].state = kSection_LoadQueue;
            break;
        case kSection_UnLoadQueue:
            mp_SectionState[id].state = kSection_Loaded;
            break;
        case kSection_UnLoading:
            return false;
        case kSection_LoadQueue:
        case kSection_Loading:
        case kSection_Loaded:
        case kSection_Active:
            break;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/worldview", unloadSection__10cWorldViewUi);
#ifdef SKIP_ASM
// Queues a section for unloading (or cancels a queued load). Fails only while it's loading.
bool cWorldView::unloadSection(unsigned int id)
{
    if (mp_Hdr && id < mp_Hdr->m_uiNumSections) {
        switch (mp_SectionState[id].state) {
        case kSection_Empty:
            break;
        case kSection_Loading:
            return false;
        case kSection_Loaded:
        case kSection_Active:
            mp_SectionState[id].state = kSection_UnLoadQueue;
            break;
        case kSection_LoadQueue:
            mp_SectionState[id].state = kSection_Empty;
            break;
        case kSection_UnLoadQueue:
        case kSection_UnLoading:
            break;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/worldview", activateSection__10cWorldViewUi);
#ifdef SKIP_ASM
// Makes a loaded section active. Returns true if it is active afterwards.
bool cWorldView::activateSection(unsigned int id)
{
    if (mp_Hdr != 0 && id < mp_Hdr->m_uiNumSections) {
        if (mp_SectionState[id].state == kSection_Loaded) {
            mp_SectionState[id].state = kSection_Active;
            mp_WorldCache->activateSectionPatches(id);
            return true;
        } else if (mp_SectionState[id].state == kSection_Active) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("world/worldview", deactivateSection__10cWorldViewUi);
#ifdef SKIP_ASM
// Makes an active section just loaded again. Fails for a section that doesn't exist.
bool cWorldView::deactivateSection(unsigned int section)
{
    if (mp_Hdr != 0 && section < mp_Hdr->m_uiNumSections) {
        if (mp_SectionState[section].state == kSection_Active) {
            mp_SectionState[section].state = kSection_Loaded;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("world/worldview", getWorldBoundBox__10cWorldView);
#ifdef SKIP_ASM
const tBoundBox* cWorldView::getWorldBoundBox()
{
    return &m_WorldBoundBox;
}
#endif

INCLUDE_ASM("world/worldview", getHull__C10cWorldViewUi);
#ifdef SKIP_ASM
const tBxBSPHull* cWorldView::getHull(unsigned int uiIdx) const
{
    return &mp_Hulls[uiIdx];
}
#endif

INCLUDE_ASM("world/worldview", getNumHull__C10cWorldView);
#ifdef SKIP_ASM
unsigned int cWorldView::getNumHull() const
{
    return mp_Hdr->m_uiNumBSPHulls;
}
#endif

INCLUDE_ASM("world/worldview", isBoxValid__10cWorldViewRC9tBoundBox);
#ifdef SKIP_ASM
// True when every page the box needs is loaded: the first section's global hull (if it has chunks) and the
// pages of each active section's tree.
bool cWorldView::isBoxValid(const tBoundBox& box)
{
    tBxSection* section = mp_Section;
    bool valid;
    // The hull as a byte offset scaled in its own statement (DevvyDont's form): mp_Hulls[index] gives 93.21%.
    int offset = section->m_iGlobalHull;
    offset *= sizeof(*mp_Hulls);
    if (reinterpret_cast<tBxBSPHull*>(offset + reinterpret_cast<int>(mp_Hulls))->m_uiNumChunk != 0) {
        if (!mp_WorldCache->isPageLoaded(section->m_iGlobalHull)) {
            return false;
        }
    }
    valid = true;
    for (unsigned int i = 0; i < mp_Hdr->m_uiNumSections; i++) {
        if (mp_SectionState[i].state == kSection_Active) {
            recursiveIsValid(mp_Section[i].m_pRootNode, box, valid);
        }
    }
    return valid;
}
#endif

INCLUDE_ASM("world/worldview", recursiveIsValid__10cWorldViewP10tBxBSPNodeRC9tBoundBoxRb);
#ifdef SKIP_ASM
// Clears valid if a page under node that the box touches isn't loaded.
void cWorldView::recursiveIsValid(tBxBSPNode* node, const tBoundBox& box, bool& valid)
{
    if (!valid) {
        return;
    }
    if (isOverlaping(box, node->m_v4BoxMin, node->m_v4BoxMax)) {
        if (node->m_pHull) {
            if (!mp_WorldCache->isPageLoaded(node->m_pHull->m_uiHullIndex)) {
                valid = false;
                return;
            }
        }
        if (node->m_pFront && node->m_v4SplitPlaneIn * box.MinPoint < 0.0f) {
            recursiveIsValid(node->m_pFront, box, valid);
            if (!valid) {
                return;
            }
        }
        if (node->m_pBack && node->m_v4SplitPlaneOut * box.MaxPoint < 0.0f) {
            recursiveIsValid(node->m_pBack, box, valid);
        }
    }
}
#endif

INCLUDE_ASM("world/worldview", refreshStreamFocus__10cWorldView14eStreamFocusID);
#ifdef SKIP_ASM
// Resets an active focus's safe radii to its load radius and refocuses every loaded section's tree.
void cWorldView::refreshStreamFocus(eStreamFocusID id)
{
    if (m_StreamFocus[id].m_bActive) {
        int tick = cAppMan::TheAppMan->TimerTick;
        m_StreamFocus[id].m_fSafeTestRadius = m_StreamFocus[id].m_fSafeRadius = m_StreamFocus[id].m_fLoadRadius;
        for (unsigned int i = 0; i < mp_Hdr->m_uiNumSections; i++) {
            int state = mp_SectionState[i].state;
            if (state == kSection_Loaded || state == kSection_Active) {
                recursiveTreeFocus(mp_Section[i].m_pRootNode, id, state == kSection_Active);
            }
        }
        m_StreamFocus[id].m_iFocusTick = tick;
        m_StreamFocus[id].m_bFocusUpdate = false;
    }
}
#endif

INCLUDE_ASM("world/worldview", getDistanceToBox__10cWorldViewRC8t4VectorN21);
#ifdef SKIP_ASM
// The distance from a point to a box, or -1 when the point is inside it. Outside along one axis only, it is
// that axis's difference; otherwise the length over the axes that are outside.
float cWorldView::getDistanceToBox(const t4Vector& pos, const t4Vector& boxMin, const t4Vector& boxMax)
{
    bool insideX = boxMin.Vector.X <= pos.Vector.X && pos.Vector.X <= boxMax.Vector.X;
    bool insideY = boxMin.Vector.Y <= pos.Vector.Y && pos.Vector.Y <= boxMax.Vector.Y;
    bool insideZ = boxMin.Vector.Z <= pos.Vector.Z && pos.Vector.Z <= boxMax.Vector.Z;
    if (insideX && insideY && insideZ) {
        return -1.0f;
    }
    float distance = 0.0f;
    bool useX = false;
    bool useY = false;
    bool useZ = false;
    bool square = false;
    if (insideX) {
        if (insideY) {
            useZ = true;
        } else if (insideZ) {
            useY = true;
        } else {
            useY = true;
            useZ = true;
            square = true;
        }
    } else if (insideY) {
        if (insideZ) {
            useX = true;
        } else {
            useX = true;
            useZ = true;
            square = true;
        }
    } else if (insideZ) {
        useX = true;
        useY = true;
        square = true;
    } else {
        useX = true;
        useY = true;
        useZ = true;
        square = true;
    }
    if (useX) {
        float delta = pos.Vector.X - boxMax.Vector.X;
        if (delta < 0.0f) {
            delta = boxMin.Vector.X - pos.Vector.X;
        }
        distance += square ? delta * delta : delta;
    }
    if (useY) {
        float delta = pos.Vector.Y - boxMax.Vector.Y;
        if (delta < 0.0f) {
            delta = boxMin.Vector.Y - pos.Vector.Y;
        }
        distance += square ? delta * delta : delta;
    }
    if (useZ) {
        float delta = pos.Vector.Z - boxMax.Vector.Z;
        if (delta < 0.0f) {
            delta = boxMin.Vector.Z - pos.Vector.Z;
        }
        distance += square ? delta * delta : delta;
    }
    if (square) {
        distance = EA::Math::fSqrt(distance);
    }
    return distance;
}
#endif

INCLUDE_ASM("world/worldview", recursiveTreeFocus__10cWorldViewP10tBxBSPNode14eStreamFocusIDb);
#ifdef SKIP_ASM
// Touches the pages near a stream focus (the nearer, the higher the priority) and shrinks the focus's safe
// radii to the nearest page that isn't loaded yet.
void cWorldView::recursiveTreeFocus(tBxBSPNode* pNode, eStreamFocusID id, const bool bSetSafeRadius)
{
    if (isOverlaping(m_StreamFocus[id].m_FocusBox, pNode->m_v4BoxMin, pNode->m_v4BoxMax)) {
        if (pNode->m_pHull) {
            float distance = getDistanceToBox(m_StreamFocus[id].m_v4LoadPos, pNode->m_v4BoxMin, pNode->m_v4BoxMax);
            float safeRadius = m_StreamFocus[id].m_fSafeRadius;
            float priority;
            if (distance < 0.0f) {
                priority = 0.8f;
                if (!mp_WorldCache->isPageLoaded(pNode->m_pHull->m_uiHullIndex)) {
                    safeRadius = 0.0f;
                }
            } else {
                if (m_StreamFocus[id].m_fLoadRadius < distance) {
                    return;
                }
                priority = (1.0f - distance / m_StreamFocus[id].m_fLoadRadius) * 0.8f;
                if (distance < safeRadius) {
                    if (!mp_WorldCache->isPageLoaded(pNode->m_pHull->m_uiHullIndex)) {
                        safeRadius = distance;
                    }
                }
            }
            if (bSetSafeRadius) {
                m_StreamFocus[id].m_fSafeRadius = safeRadius;
            }
            if (safeRadius < m_StreamFocus[id].m_fSafeTestRadius) {
                m_StreamFocus[id].m_fSafeTestRadius = safeRadius;
            }
            mp_WorldCache->touchPage(pNode->m_pHull->m_uiHullIndex, priority);
        }
        if (pNode->m_pFront && pNode->m_v4SplitPlaneIn * m_StreamFocus[id].m_FocusBox.MinPoint < 0.0f) {
            recursiveTreeFocus(pNode->m_pFront, id, bSetSafeRadius);
        }
        if (pNode->m_pBack && pNode->m_v4SplitPlaneOut * m_StreamFocus[id].m_FocusBox.MaxPoint < 0.0f) {
            recursiveTreeFocus(pNode->m_pBack, id, bSetSafeRadius);
        }
    }
}
#endif

INCLUDE_ASM("world/worldview", InitInvalidHandle__FPUi);
#ifdef SKIP_ASM
// Sets the third word to -1 and returns the pointer.
unsigned int* InitInvalidHandle(unsigned int* p)
{
    p[2] = 0xFFFFFFFF;
    return p;
}
#endif

INCLUDE_RODATA("world/worldview", D_00494F50);

