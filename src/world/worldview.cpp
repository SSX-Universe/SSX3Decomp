#include "common.h"
#include "world/worldcache.h"
#include "bx/appman.h"
#include "world/worldview.h"

INCLUDE_ASM("world/worldview", activateSectionPatches__11cWorldCacheUi);
#ifdef SKIP_ASM
void cWorldCache::activateSectionPatches(unsigned int section)
{
    unsigned int numPatches = getNumPatches(section);
    cWorldCacheTable* table = m_pSectionCacheTable[section];
    for (unsigned int i = 0; i < numPatches; i++) {
        static_cast<tPatchRecord*>(table->get(kBxStreamData_Patch, i))->m_sSurfaceFlags |= 0x40;
    }
}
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

INCLUDE_ASM("world/worldview", recursiveFlushPages__10cWorldViewP10tBxBSPNode);
#ifdef SKIP_ASM
void cWorldView::recursiveFlushPages(tBxBSPNode* node)
{
    if (node->m_pHull) {
        mp_WorldCache->flushPage(node->m_pHull->m_uiHullIndex);
    }
    if (node->m_pFront) {
        recursiveFlushPages(node->m_pFront);
    }
    if (node->m_pBack) {
        recursiveFlushPages(node->m_pBack);
    }
}
#endif

INCLUDE_ASM("world/worldview", recursiveIsEmptyPages__10cWorldViewP10tBxBSPNodeRb);
#ifdef SKIP_ASM
// Clears isEmpty if any page under node still holds data.
void cWorldView::recursiveIsEmptyPages(tBxBSPNode* node, bool& isEmpty)
{
    if (!isEmpty) {
        return;
    }
    if (node->m_pHull) {
        if (!mp_WorldCache->isPageEmpty(node->m_pHull->m_uiHullIndex)) {
            isEmpty = false;
            return;
        }
    }
    if (node->m_pFront) {
        recursiveIsEmptyPages(node->m_pFront, isEmpty);
    }
    if (node->m_pBack && isEmpty) {
        recursiveIsEmptyPages(node->m_pBack, isEmpty);
    }
}
#endif

INCLUDE_ASM("world/worldview", setFocus__10cWorldView14eStreamFocusIDRC8t4Vectorf);
#ifdef SKIP_ASM
void cWorldView::setFocus(eStreamFocusID id, const t4Vector& pos, float radius)
{
    m_StreamFocus[id].m_v4LoadPos = pos;
    m_StreamFocus[id].m_fLoadRadius = radius >? 0.0f;
    m_StreamFocus[id].m_FocusBox = tBoundBox(pos);
    m_StreamFocus[id].m_FocusBox.expand(radius);
    m_StreamFocus[id].m_bFocusUpdate = true;
    m_StreamFocus[id].m_fSafeRadius = 0.0f;
    m_StreamFocus[id].m_fSafeTestRadius = 0.0f;
    m_StreamFocus[id].m_iFocusTick = 0;
}
#endif

INCLUDE_ASM("world/worldview", getFocus__10cWorldView14eStreamFocusIDR8t4VectorRf);
#ifdef SKIP_ASM
bool cWorldView::getFocus(eStreamFocusID id, t4Vector& pos, float& radius)
{
    if (!m_StreamFocus[id].m_bActive)
    {
        return false;
    }
    refreshStreamFocus(id);
    pos = m_StreamFocus[id].m_v4LoadPos;
    radius = m_StreamFocus[id].m_fSafeRadius - 0.5f;
    return radius > 0.0f;
}
#endif

INCLUDE_ASM("world/worldview", getTestFocus__10cWorldView14eStreamFocusIDR8t4VectorRf);
#ifdef SKIP_ASM
bool cWorldView::getTestFocus(eStreamFocusID id, t4Vector& pos, float& radius)
{
    if (!m_StreamFocus[id].m_bActive)
    {
        return false;
    }
    refreshStreamFocus(id);
    pos = m_StreamFocus[id].m_v4LoadPos;
    radius = m_StreamFocus[id].m_fSafeTestRadius - 0.5f;
    return radius > 0.0f;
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
bool cWorldView::isSectionLoaded(unsigned int section)
{
    if (mp_Hdr == 0 || section >= mp_Hdr->m_uiNumSections) {
        return false;
    }
    int state = mp_SectionState[section].state;
    return state == kSection_Loaded || state == kSection_Active;
}
#endif

INCLUDE_ASM("world/worldview", isSectionUnLoaded__10cWorldViewUi);
#ifdef SKIP_ASM
bool cWorldView::isSectionUnLoaded(unsigned int section)
{
    if (!mp_Hdr || section >= mp_Hdr->m_uiNumSections)
    {
        return false;
    }
    return mp_SectionState[section].state == kSection_Empty;
}
#endif

INCLUDE_ASM("world/worldview", loadSection__10cWorldViewUif);
#ifdef SKIP_ASM
// Queues a section for loading (or cancels a queued unload). Fails only while it's unloading.
bool cWorldView::loadSection(unsigned int section, float priority)
{
    if (mp_Hdr && section < mp_Hdr->m_uiNumSections)
    {
        mp_SectionState[section].priority = priority;
        switch (mp_SectionState[section].state)
        {
        case kSection_Empty:
            mp_SectionState[section].state = kSection_LoadQueue;
            break;
        case kSection_UnLoadQueue:
            mp_SectionState[section].state = kSection_Loaded;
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
bool cWorldView::unloadSection(unsigned int section)
{
    if (mp_Hdr && section < mp_Hdr->m_uiNumSections) {
        switch (mp_SectionState[section].state) {
        case kSection_Empty:
            break;
        case kSection_Loading:
            return false;
        case kSection_Loaded:
        case kSection_Active:
            mp_SectionState[section].state = kSection_UnLoadQueue;
            break;
        case kSection_LoadQueue:
            mp_SectionState[section].state = kSection_Empty;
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
bool cWorldView::activateSection(unsigned int section)
{
    if (mp_Hdr != 0 && section < mp_Hdr->m_uiNumSections) {
        if (mp_SectionState[section].state == kSection_Loaded) {
            mp_SectionState[section].state = kSection_Active;
            mp_WorldCache->activateSectionPatches(section);
            return true;
        } else if (mp_SectionState[section].state == kSection_Active) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("world/worldview", func_003A9A48);

INCLUDE_ASM("world/worldview", func_003A9A90);

INCLUDE_ASM("world/worldview", getHull__C10cWorldViewUi);
#ifdef SKIP_ASM
const tBxBSPHull* cWorldView::getHull(unsigned int index) const
{
    return &mp_Hulls[index];
}
#endif

INCLUDE_ASM("world/worldview", getNumHull__C10cWorldView);
#ifdef SKIP_ASM
unsigned int cWorldView::getNumHull() const
{
    return mp_Hdr->m_uiNumBSPHulls;
}
#endif

INCLUDE_ASM("world/worldview", func_003A9AC0);

INCLUDE_ASM("world/worldview", func_003A9BB8);

INCLUDE_ASM("world/worldview", refreshStreamFocus__10cWorldView14eStreamFocusID);
#ifdef SKIP_ASM
// Resets an active focus's safe radii to its load radius and refocuses every loaded section's tree.
void cWorldView::refreshStreamFocus(eStreamFocusID id)
{
    if (m_StreamFocus[id].m_bActive) {
        int tick = TheAppMan->TimerTick;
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

INCLUDE_ASM("world/worldview", func_003A9E50);

INCLUDE_ASM("world/worldview", recursiveTreeFocus__10cWorldViewP10tBxBSPNode14eStreamFocusIDb);

