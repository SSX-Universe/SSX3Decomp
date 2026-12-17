#include "common.h"
#include "render/graphicsman.h"
#include <string.h>
#include "world/chunkresolve.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "bx/appman.h"
#include "bx/bxstring.h"
#include "filesys.h"

tWorldBlockMemType cWorldMemoryMan::m_BlockMemType[kWBlockMem_Num] = {
    { kWBlockMem_16k, 2, 0x4000 },
    { kWBlockMem_32k, 0, 0x8000 },
    { kWBlockMem_128k, 0x35, 0x20000 },
};
float cWorldCache::m_SectionLoadPriority[3] = { 0.9f, 0.91f, 0.92f };

INCLUDE_ASM("world/worldcache", init__20cWorldBlockAllocatorUiUi);
#ifdef SKIP_ASM
// Makes the blocks and their memory and chains them all into the free list.
void cWorldBlockAllocator::init(unsigned int numBlock, unsigned int blockSize)
{
    m_uiTotalBlocks = numBlock;
    m_uiBlockSize = blockSize;
    m_uiNumFreeBlocks = numBlock;
    m_pBlockArray = new ("WORLD BLOCK ARRAY", 0x20000000, 0) tWorldMemBlock[m_uiTotalBlocks];
    for (unsigned int i = 0; i < m_uiTotalBlocks; i++) {
        m_pBlockArray[i].bActive = false;
        m_pBlockArray[i].iBaseSize = m_uiBlockSize;
        m_pBlockArray[i].iOffset = 0;
        m_pBlockArray[i].iPad = 0;
        m_pBlockArray[i].pBaseMem = new ("WORLD MEMBLOCK", 0x25000000, 0) char[m_uiBlockSize];
        m_pBlockArray[i].pNext = i < m_uiTotalBlocks - 1 ? &m_pBlockArray[i + 1] : 0;
    }
    m_pFreeBlocks = m_pBlockArray;
}
#endif

INCLUDE_ASM("world/worldcache", _$_20cWorldBlockAllocator);
#ifdef SKIP_ASM
// Frees every block's memory and the block array.
cWorldBlockAllocator::~cWorldBlockAllocator()
{
    for (unsigned int i = 0; i < m_uiTotalBlocks; i++) {
        delete[] m_pBlockArray[i].pBaseMem;
    }
    delete[] m_pBlockArray;
}
#endif

INCLUDE_ASM("world/worldcache", getFreeBlock__20cWorldBlockAllocator);
#ifdef SKIP_ASM
// Takes the first block off the free list.
tWorldMemBlock* cWorldBlockAllocator::getFreeBlock()
{
    tWorldMemBlock* block = m_pFreeBlocks;
    m_pFreeBlocks = block->pNext;
    m_uiNumFreeBlocks--;
    block->bActive = true;
    return block;
}
#endif

INCLUDE_ASM("world/worldcache", releaseBlock__20cWorldBlockAllocatorP14tWorldMemBlock);
#ifdef SKIP_ASM
void cWorldBlockAllocator::releaseBlock(tWorldMemBlock* block)
{
    block->bActive = false;
    block->pNext = m_pFreeBlocks;
    m_pFreeBlocks = block;
    m_uiNumFreeBlocks++;
}
#endif

INCLUDE_ASM("world/worldcache", __22cSectionBlockAllocatorP20cWorldBlockAllocatorUi);
#ifdef SKIP_ASM
cSectionBlockAllocator::cSectionBlockAllocator(cWorldBlockAllocator* blockAllocator, unsigned int section)
{
    m_uiSectionID = section;
    m_pBlockAllocator = blockAllocator;
    m_uiNumBlocks = 0;
    m_pAllocBlocks = 0;
    m_pMRUBlock = 0;
}
#endif

INCLUDE_ASM("world/worldcache", _$_22cSectionBlockAllocator);
#ifdef SKIP_ASM
cSectionBlockAllocator::~cSectionBlockAllocator()
{
    releaseBlocks();
}
#endif

INCLUDE_ASM("world/worldcache", releaseBlocks__22cSectionBlockAllocator);
#ifdef SKIP_ASM
// Returns every block of the section to the pool.
void cSectionBlockAllocator::releaseBlocks()
{
    while (m_pAllocBlocks != 0) {
        tWorldMemBlock* next = m_pAllocBlocks->pNext;
        m_pBlockAllocator->releaseBlock(m_pAllocBlocks);
        m_pAllocBlocks = next;
        m_uiNumBlocks--;
    }
}
#endif

INCLUDE_ASM("world/worldcache", allocate__22cSectionBlockAllocatorUii);
#ifdef SKIP_ASM
// Bump-allocates from the last used block, else from any other block of the section with room, else from a
// new one. Bits 24-27 of flags give the alignment, as a power of two times 4.
void* cSectionBlockAllocator::allocate(unsigned int size, int flags)
{
    if (m_uiNumBlocks == 0) {
        addNewBlock();
    }
    tWorldMemBlock* mru = m_pMRUBlock;
    int align = 4 << ((static_cast<unsigned int>(flags) >> 24) & 0xF);
    int pad = mru->getPad(align);
    if (mru->iOffset + pad + static_cast<int>(size) < mru->iBaseSize) {
        char* mem = mru->pBaseMem + mru->iOffset + pad;
        mru->iOffset += pad + size;
        m_pMRUBlock->iPad += pad;
        return mem;
    }
    if (m_uiNumBlocks > 1) {
        for (m_pMRUBlock = m_pAllocBlocks; m_pMRUBlock != 0; m_pMRUBlock = m_pMRUBlock->pNext) {
            if (m_pMRUBlock != mru) {
                pad = 0;
                int remainder = m_pMRUBlock->iOffset % align;
                if (remainder != 0) {
                    pad = align - remainder;
                }
                tWorldMemBlock* block = m_pMRUBlock;
                if (block->iOffset + pad + static_cast<int>(size) < block->iBaseSize) {
                    char* mem = block->pBaseMem + block->iOffset + pad;
                    block->iOffset += pad + size;
                    m_pMRUBlock->iPad += pad;
                    return mem;
                }
            }
        }

    }
    addNewBlock();
    m_pMRUBlock->iOffset += size;
    return m_pMRUBlock->pBaseMem;
}
#endif

INCLUDE_ASM("world/worldcache", __15cWorldMemoryMan);
#ifdef SKIP_ASM
cWorldMemoryMan::cWorldMemoryMan()
{
    m_BlockAllocator[kWBlockMem_16k].init(m_BlockMemType[kWBlockMem_16k].uiNumBlock,
                                          m_BlockMemType[kWBlockMem_16k].uiBlockSize);
    m_BlockAllocator[kWBlockMem_32k].init(m_BlockMemType[kWBlockMem_32k].uiNumBlock,
                                          m_BlockMemType[kWBlockMem_32k].uiBlockSize);
    m_BlockAllocator[kWBlockMem_128k].init(m_BlockMemType[kWBlockMem_128k].uiNumBlock,
                                           m_BlockMemType[kWBlockMem_128k].uiBlockSize);
    for (int i = 0; i < 64; i++) {
        m_pSectionAllocator[i] = 0;
    }
}
#endif

INCLUDE_ASM("world/worldcache", _$_15cWorldMemoryMan);
#ifdef SKIP_ASM
// Only the three block allocators are destroyed.
cWorldMemoryMan::~cWorldMemoryMan()
{
}
#endif

INCLUDE_ASM("world/worldcache", activateSectionMem__15cWorldMemoryManUi18eWorldBlockMemType);
#ifdef SKIP_ASM
void cWorldMemoryMan::activateSectionMem(unsigned int section, eWorldBlockMemType type)
{
    m_pSectionAllocator[section] =
        new ("Section Allocator", 0x20000000, 0) cSectionBlockAllocator(&m_BlockAllocator[type], section);
}
#endif

INCLUDE_ASM("world/worldcache", deactivateSectionMem__15cWorldMemoryManUi);
#ifdef SKIP_ASM
void cWorldMemoryMan::deactivateSectionMem(unsigned int section)
{
    delete m_pSectionAllocator[section];
    m_pSectionAllocator[section] = 0;
}
#endif

INCLUDE_ASM("world/worldcache", __9cHullPagePC10tBxBSPHull);
#ifdef SKIP_ASM
cHullPage::cHullPage(const tBxBSPHull* bspHull)
{
    m_pBSPHull = bspHull;
    m_uiNumPageEntry = bspHull->m_uiNumChunk;
    m_uiCurrentPageEntry = 0;
    m_pPageEntries = new ("cHullPage Entries", 0x20000000, 0) tPageEntry[m_uiNumPageEntry];
}
#endif

INCLUDE_ASM("world/worldcache", _$_9cHullPage);
#ifdef SKIP_ASM
cHullPage::~cHullPage()
{
    m_uiNumPageEntry = 0;
    delete[] m_pPageEntries;
}
#endif

INCLUDE_ASM("world/worldcache", __16cWorldCacheTablePs);
#ifdef SKIP_ASM
// table gives the number of tags of each data type; all the tags share one zeroed block.
cWorldCacheTable::cWorldCacheTable(short* table)
{
    m_piTable = table;
    memset(m_pCacheTable, 0, sizeof(m_pCacheTable));
    unsigned int total = 0;
    for (int i = 0; i < kBxStreamData_Num; i++) {
        m_pCacheTable[i].m_uiNumTag = m_piTable[i];
        total += m_pCacheTable[i].m_uiNumTag;
    }
    unsigned int size = total * sizeof(tWorldCacheDataTag);
    m_pCacheTableMem = new ("WorldCacheTableMem", 0, 0) char[size];
    memset(m_pCacheTableMem, 0, size);
    tWorldCacheDataTag* tags = reinterpret_cast<tWorldCacheDataTag*>(m_pCacheTableMem);
    unsigned int offset = 0;
    for (int j = 0; j < kBxStreamData_Num; j++) {
        if (m_pCacheTable[j].m_uiNumTag) {
            m_pCacheTable[j].m_pDataTag = tags + offset;
            offset += m_pCacheTable[j].m_uiNumTag;
        }
    }
}
#endif

INCLUDE_ASM("world/worldcache", _$_16cWorldCacheTable);
#ifdef SKIP_ASM
cWorldCacheTable::~cWorldCacheTable()
{
    if (m_pCacheTableMem) {
        delete[] m_pCacheTableMem;
    }
}
#endif

INCLUDE_ASM("world/worldcache", __11cWorldCache);
#ifdef SKIP_ASM
cWorldCache::cWorldCache()
{
    mp_DataHeader = 0;
    m_uiNumHullPage = 0;
    mp_ChunkResolve = 0;
    m_pWorldMemMan = 0;
    m_pSharedCacheTable = 0;
    m_pSectionCacheTable = 0;
    // A page untouched for a tenth of a second is stale.
    m_iTouchStaleAge = (int)(cAppMan::TheAppMan->TimerHz * 0.1f);
}
#endif

INCLUDE_ASM("world/worldcache", _$_11cWorldCache);
#ifdef SKIP_ASM
cWorldCache::~cWorldCache()
{
    purge();
}
#endif

INCLUDE_ASM("world/worldcache", purge__11cWorldCache);
#ifdef SKIP_ASM
// Frees everything loaded for the world.
void cWorldCache::purge()
{
    resetPageMap();
    delete mp_ChunkResolve;
    delete m_pSharedCacheTable;
    if (m_pSectionCacheTable != 0) {
        for (unsigned int i = 0; i < mp_DataHeader->m_uiNumSections; i++) {
            if (!m_WorldView.isSectionUnLoaded(i)) {
                deactivateSectionMem(i);
            }
        }
        delete[] m_pSectionCacheTable;
    }
    delete[] reinterpret_cast<char*>(mp_DataHeader);
    delete m_pWorldMemMan;
}
#endif

INCLUDE_ASM("world/worldcache", reset__11cWorldCache);
#ifdef SKIP_ASM
// Purges the cache and forgets the loaded data header, hull pages and chunk resolver.
void cWorldCache::reset()
{
    purge();
    mp_DataHeader = 0;
    m_uiNumHullPage = 0;
    mp_ChunkResolve = 0;
}
#endif

INCLUDE_ASM("world/worldcache", init__11cWorldCachePCcPQ24nash4Nash);
#ifdef SKIP_ASM
// Loads the world's stream data header ("|name.sdb"), sets up the cache tables and the chunk resolver, then
// starts the streaming and the world view.
bool cWorldCache::init(const char* name, nash::Nash* nash)
{
    m_pWorldMemMan = new ("WORLD MEMMAN", 0, 0) cWorldMemoryMan;
    mp_DataHeader = reinterpret_cast<tStreamDataHeader*>(FILE_load("|" + cBXString(name) + ".sdb", 0x2000000));
    // The section array and the shared table's counts follow the header in the file.
    mp_DataHeader->m_pSection = reinterpret_cast<tBxSection*>(reinterpret_cast<char*>(mp_DataHeader) + 0x50);
    m_pSharedCacheTable = new ("SharedTable", 0, 0)
        cWorldCacheTable(mp_DataHeader->m_iTable);
    m_pSectionCacheTable = new ("SectionTables", 0, 0) cWorldCacheTable*[mp_DataHeader->m_uiNumSections];
    for (unsigned int i = 0; i < mp_DataHeader->m_uiNumSections; i++) {
        m_pSectionCacheTable[i] = 0;
    }
    mp_ChunkResolve = cChunkResolve::construct();
    mp_ChunkResolve->init(nash);
    if (m_StreamMan.init(name, this)) {
        bool result = m_WorldView.init(mp_DataHeader, this);
        if (result) {
            initPageMap();
            return result;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("world/worldcache", activateSectionMem__11cWorldCacheUi18eWorldBlockMemType);
#ifdef SKIP_ASM
void cWorldCache::activateSectionMem(unsigned int section, eWorldBlockMemType type)
{
    m_pWorldMemMan->activateSectionMem(section, type);
    m_pSectionCacheTable[section] =
        new ("SectionTable", 0, 0) cWorldCacheTable(mp_DataHeader->m_pSection[section].m_iTable);
}
#endif

INCLUDE_ASM("world/worldcache", deactivateSectionMem__11cWorldCacheUi);
#ifdef SKIP_ASM
void cWorldCache::deactivateSectionMem(unsigned int section)
{
    m_pWorldMemMan->deactivateSectionMem(section);
    delete m_pSectionCacheTable[section];
    m_pSectionCacheTable[section] = 0;
}
#endif

INCLUDE_ASM("world/worldcache", update__11cWorldCache);
#ifdef SKIP_ASM
void cWorldCache::update()
{
    m_WorldView.update();
    updatePages();
    m_StreamMan.update();
}
#endif

INCLUDE_ASM("world/worldcache", initPageMap__11cWorldCache);
#ifdef SKIP_ASM
// One empty page slot for each hull of the world.
void cWorldCache::initPageMap()
{
    m_uiNumHullPage = m_WorldView.getNumHull();
    for (unsigned int i = 0; i < m_uiNumHullPage; i++) {
        m_HullPages[i].m_State = kHullPage_Empty;
        m_HullPages[i].m_bLock = false;
        m_HullPages[i].mp_Page = 0;
        m_HullPages[i].m_iTouchTick = 0;
        m_HullPages[i].m_iRenderTick = 0;
        m_HullPages[i].m_fPriority = 0.0f;
    }
}
#endif

INCLUDE_RODATA("world/worldcache", D_00494DC0);

INCLUDE_RODATA("world/worldcache", D_00494DD8);

INCLUDE_RODATA("world/worldcache", D_00494DE8);

INCLUDE_RODATA("world/worldcache", D_00494E00);

INCLUDE_RODATA("world/worldcache", D_00494E18);

INCLUDE_RODATA("world/worldcache", D_00494E30);

INCLUDE_RODATA("world/worldcache", D_00494E40);

INCLUDE_RODATA("world/worldcache", D_00494E50);

INCLUDE_RODATA("world/worldcache", D_00494E60);

INCLUDE_ASM("world/worldcache", resetPageMap__11cWorldCache);
#ifdef SKIP_ASM
// Purges every page (cancelling those still loading) and empties the page map.
void cWorldCache::resetPageMap()
{
    for (unsigned int i = 0; i < m_uiNumHullPage; i++) {
        switch (m_HullPages[i].m_State) {
        case kHullPage_Empty:
        case kHullPage_Queued:
            break;
        case kHullPage_Loading:
            m_StreamMan.cancelStreamRequest(i);
            m_HullPages[i].m_State = kHullPage_InActive;
            purgePage(i);
            break;
        case kHullPage_Active:
        case kHullPage_InActive:
            m_HullPages[i].m_State = kHullPage_InActive;
            purgePage(i);
            break;
        }
        m_HullPages[i].m_State = kHullPage_Empty;
        m_HullPages[i].mp_Page = 0;
        m_HullPages[i].m_bLock = false;
        m_HullPages[i].m_iTouchTick = 0;
        m_HullPages[i].m_iRenderTick = 0;
        m_HullPages[i].m_fPriority = 0.0f;
    }
}
#endif

INCLUDE_ASM("world/worldcache", touchPage__11cWorldCacheUif);
#ifdef SKIP_ASM
// Marks a hull page as wanted: an empty page is queued for loading, an inactive one becomes active again.
void cWorldCache::touchPage(unsigned int page, float priority)
{
    m_HullPages[page].m_iTouchTick = cAppMan::getAppMan()->getTick();
    m_HullPages[page].m_fPriority = priority;
    m_HullPages[page].m_bLock = false;
    switch (m_HullPages[page].m_State) {
    case kHullPage_Empty:
        m_HullPages[page].m_State = kHullPage_Queued;
        break;
    case kHullPage_Queued:
    case kHullPage_Loading:
    case kHullPage_Active:
        break;
    case kHullPage_InActive:
        m_HullPages[page].m_State = kHullPage_Active;
        break;
    }
}
#endif

INCLUDE_ASM("world/worldcache", flushPage__11cWorldCacheUi);
#ifdef SKIP_ASM
// Unlocks a hull page and ages it so that it counts as stale at once.
void cWorldCache::flushPage(unsigned int page)
{
    m_HullPages[page].m_bLock = false;
    m_HullPages[page].m_iTouchTick = cAppMan::TheAppMan->Tick - m_iTouchStaleAge;
}
#endif

INCLUDE_ASM("world/worldcache", setPageLock__11cWorldCacheUib);
#ifdef SKIP_ASM
void cWorldCache::setPageLock(unsigned int page, bool lock)
{
    m_HullPages[page].m_bLock = lock;
}
#endif

INCLUDE_ASM("world/worldcache", isPageLocked__11cWorldCacheUi);
#ifdef SKIP_ASM
bool cWorldCache::isPageLocked(unsigned int page)
{
    return m_HullPages[page].m_bLock;
}
#endif

INCLUDE_ASM("world/worldcache", purgePage__11cWorldCacheUi);
#ifdef SKIP_ASM
// Removes a hull page's resources from the cache, last first, then frees the page.
void cWorldCache::purgePage(unsigned int page)
{
    cHullPage* hullPage = m_HullPages[page].mp_Page;
    tResourceID id;
    unsigned int invalidID = 0xFFFFFFFF; // loaded unsigned, as retail does
    id.m_uiRID = invalidID;
    eBxStreamDataType type;
    for (int i = hullPage->getNumEntry() - 1; i >= 0; i--) {
        hullPage->getEntry(i, type, id);
        removeBxStreamData(page, type, id);
    }
    delete m_HullPages[page].mp_Page;
    m_HullPages[page].mp_Page = 0;
    m_HullPages[page].m_State = kHullPage_Empty;
}
#endif

INCLUDE_ASM("world/worldcache", isPageLoaded__11cWorldCacheUi);
#ifdef SKIP_ASM
bool cWorldCache::isPageLoaded(unsigned int page)
{
    return m_HullPages[page].m_State == kHullPage_Active;
}
#endif

INCLUDE_ASM("world/worldcache", isPageEmpty__11cWorldCacheUi);
#ifdef SKIP_ASM
bool cWorldCache::isPageEmpty(unsigned int page)
{
    return m_HullPages[page].m_State == kHullPage_Empty;
}
#endif

INCLUDE_ASM("world/worldcache", signalPageLoadComplete__11cWorldCacheUi);
#ifdef SKIP_ASM
// The streaming manager has finished loading a hull page.
void cWorldCache::signalPageLoadComplete(unsigned int uiPage)
{
    m_HullPages[uiPage].m_State = kHullPage_Active;
}
#endif

INCLUDE_ASM("world/worldcache", updatePages__11cWorldCache);
#ifdef SKIP_ASM
// A second graphics manager pointer (small data; see docs/unnamed_symbols.md).
extern cGraphicsMan* GrMan;

// Retires the hull pages nothing has touched lately, then loads the queued page that matters most once the
// stream is free.
void cWorldCache::updatePages()
{
    int tick = cAppMan::getAppMan()->getTick();
    int bestPage = -1;
    float bestPriority = -1.0f;

    for (unsigned int i = 0; i < m_uiNumHullPage; i++) {
        if (m_HullPages[i].m_State == kHullPage_Empty) {
            continue;
        }
        bool stale = !m_HullPages[i].m_bLock && tick - m_HullPages[i].m_iTouchTick >= m_iTouchStaleAge;
        switch (m_HullPages[i].m_State) {
        case kHullPage_Queued:
            if (stale) {
                m_HullPages[i].m_State = kHullPage_Empty;
            } else if (bestPriority < m_HullPages[i].m_fPriority) {
                bestPriority = m_HullPages[i].m_fPriority;
                bestPage = i;
            }
            break;
        case kHullPage_Loading:
            break;
        case kHullPage_Active:
            if (stale) {
                m_HullPages[i].m_State = kHullPage_InActive;
                m_HullPages[i].m_iRenderTick = GrMan->getCurrentFrameCount();
            }
            break;
        case kHullPage_InActive:
            // The page is kept until the frames that might still draw it are done.
            if (GrMan->getCurrentFrameCount() - m_HullPages[i].m_iRenderTick >= 5) {
                purgePage(i);
                m_HullPages[i].m_State = kHullPage_Empty;
            }
            break;
        }
    }

    if (bestPage >= 0 && !m_StreamMan.isActive()) {
        const tBxBSPHull* hull = m_WorldView.getHull(bestPage);
        m_HullPages[bestPage].mp_Page = new ("cHullPage", 0x20000000, 0) cHullPage(hull);
        m_StreamMan.addStreamRequest(bestPage, hull->m_uiNumChunk, hull->m_uiOffset);
        m_HullPages[bestPage].m_State = kHullPage_Loading;
    }
}
#endif

INCLUDE_ASM("world/worldcache", flushInActivePages__11cWorldCache);
#ifdef SKIP_ASM
// Drops every unlocked page that hasn't been touched this tick: queued ones are forgotten, loaded ones purged.
void cWorldCache::flushInActivePages()
{
    int tick = cAppMan::getAppMan()->getTick();
    for (unsigned int i = 0; i < m_uiNumHullPage; i++) {
        if (m_HullPages[i].m_State != kHullPage_Empty) {
            bool stale = false;
            if (!m_HullPages[i].m_bLock && m_HullPages[i].m_iTouchTick < tick) {
                stale = true;
            }
            switch (m_HullPages[i].m_State) {
            case kHullPage_Queued:
                if (stale) {
                    m_HullPages[i].m_State = kHullPage_Empty;
                }
                break;
            case kHullPage_Loading:
                break;
            case kHullPage_Active:
                if (stale) {
                    m_HullPages[i].m_State = kHullPage_InActive;
                    purgePage(i);
                    m_HullPages[i].m_State = kHullPage_Empty;
                }
                break;
            case kHullPage_InActive:
                purgePage(i);
                m_HullPages[i].m_State = kHullPage_Empty;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("world/worldcache", flushOnePage__11cWorldCache);
#ifdef SKIP_ASM
// Purges the unlocked loaded page with the lowest priority below 1.
void cWorldCache::flushOnePage()
{
    int bestPage = -1;
    float bestPriority = 1.0f;
    for (unsigned int i = 0; i < m_uiNumHullPage; i++) {
        if (m_HullPages[i].m_State != kHullPage_Empty) {
            switch (m_HullPages[i].m_State) {
            case kHullPage_Queued:
            case kHullPage_Loading:
                break;
            case kHullPage_Active:
            case kHullPage_InActive:
                if (!m_HullPages[i].m_bLock && m_HullPages[i].m_fPriority < bestPriority) {
                    bestPriority = m_HullPages[i].m_fPriority;
                    bestPage = i;
                }
                break;
            }
        }
    }
    if (bestPage >= 0) {
        m_HullPages[bestPage].m_State = kHullPage_InActive;
        purgePage(bestPage);
        m_HullPages[bestPage].m_State = kHullPage_Empty;
    }
}
#endif

INCLUDE_RODATA("world/worldcache", D_00494E88);

INCLUDE_RODATA("world/worldcache", D_00494E98);

INCLUDE_ASM("world/worldcache", addBxStreamDataTest__11cWorldCacheUi17eBxStreamDataTypeG11tResourceIDUi);
#ifdef SKIP_ASM
inline void* cWorldMemoryMan::allocate(unsigned int section, unsigned int size, int flags)
{
    if (section == 0xFF) {
        return new ("BxStream SHAREDMEM", flags, 0) char[size];
    }
    return m_pSectionAllocator[section]->allocate(size, flags);
}

// Adds a page's reference to a resource. If it was already loaded, the page just records it and 0 comes back.
// Otherwise memory for it is allocated (0 if no size is given) and returned, or 0xFFFFFFFF if that fails.
char* cWorldCache::addBxStreamDataTest(unsigned int page, eBxStreamDataType type, tResourceID id, unsigned int size)
{
    unsigned int section = id.m_bfRID.m_uiSectionID;
    unsigned int index = id.m_bfRID.m_uiUID;
    cWorldCacheTable* table;
    if (section == 0xFF) {
        table = m_pSharedCacheTable;
    } else {
        table = m_pSectionCacheTable[section];
    }
    if (table->testIncrement(type, index)) {
        m_HullPages[page].mp_Page->add(type, id);
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    char* data;
    switch (type) {
    case kBxStreamData_Image:
    case kBxStreamData_LightPage:
        data = static_cast<char*>(m_pWorldMemMan->allocate(section, size, 0x45000000));
        break;
    case kBxStreamData_Patch:
    case kBxStreamData_Model:
    case kBxStreamData_Instance:
    case kBxStreamData_VisCurtain:
    case kBxStreamData_CollideModel:
        data = static_cast<char*>(m_pWorldMemMan->allocate(section, size, 0x22000000));
        break;
    case kBxStreamData_AIPath:
        data = new ("BxStream AIPATH", 0, 0) char[size];
        break;
    default:
        data = static_cast<char*>(m_pWorldMemMan->allocate(section, size, 0));
        break;
    }
    if (data) {
        return data;
    }
    table->testDecrement(type, index, true);
    return reinterpret_cast<char*>(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("world/worldcache", addBxStreamDataSubmit__11cWorldCacheUi17eBxStreamDataTypeG11tResourceIDPc);
#ifdef SKIP_ASM
void cWorldCache::addBxStreamDataSubmit(unsigned int page, eBxStreamDataType type, tResourceID id, char* data)
{
    unsigned int index = id.m_bfRID.m_uiUID;
    cWorldCacheTable* table;
    if (id.m_bfRID.m_uiSectionID == 0xFF) {
        table = m_pSharedCacheTable;
    } else {
        table = m_pSectionCacheTable[id.m_bfRID.m_uiSectionID];
    }
    m_HullPages[page].mp_Page->add(type, id);

    if (data == cStreamMan::NULLCHUNK()) {
        mp_ChunkResolve->resolve(type, id, 0);
    } else {
        data = mp_ChunkResolve->resolve(type, id, data);
    }
    table->set(type, index, data);
}
#endif

INCLUDE_ASM("world/worldcache", removeBxStreamData__11cWorldCacheUi17eBxStreamDataTypeG11tResourceID);
#ifdef SKIP_ASM
// The PSP build reuses the data pointer for the memory unresolve hands back; that gives retail's registers.
// Releases one of a page's references to a resource; the last one unresolves it, and the memory it hands
// back is freed if the resource is a shared one (section 0xFF).
void cWorldCache::removeBxStreamData(unsigned int page, eBxStreamDataType type, tResourceID id)
{
    unsigned int section = id.m_bfRID.m_uiSectionID;
    unsigned int index = id.m_bfRID.m_uiUID;
    cWorldCacheTable* table;
    if (section == 0xFF) {
        table = m_pSharedCacheTable;
    } else {
        table = m_pSectionCacheTable[section];
    }
    char* data = static_cast<char*>(table->testDecrement(type, index, true));
    if (data) {
        if (data == cStreamMan::NULLCHUNK()) {
            data = mp_ChunkResolve->unresolve(type, id, 0);
        } else {
            data = mp_ChunkResolve->unresolve(type, id, data);
        }
        if (data && section == 0xFF) {
            delete[] data;
        }
    }
}
#endif

INCLUDE_ASM("world/worldcache", activateSectionPatches__11cWorldCacheUi);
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

