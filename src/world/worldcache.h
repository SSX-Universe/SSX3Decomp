#ifndef WORLD_WORLDCACHE_H
#define WORLD_WORLDCACHE_H

#include "common.h"
#include "bx/memman.h"
#include "object/instancenode.h"
#include "world/world.h"
#include "world/worldview.h"
#include "world/streamman.h"

// tStreamMap is in object/instancenode.h.

// A loaded surface patch. Only the members decompiled code uses are declared (PSP _tPSPPatch names).
struct tPatchRecord {
    /* 0x0 */ char m_iIntersect[0x8]; // PSP name and place (int[2] there)
    /* 0x8 */ short m_sSurfaceType;
    /* 0xA */ short m_sSurfaceFlags;
    /* 0xC */ int m_iFlags; // PSP name; bits 3i..3i+2 give the kind of texture layer i (1 base, 5 light map)
    /* 0x10 */ t2Vector m_fMapScale[2]; // the PSP's float m_fMapScale[4]: a start and a size
    /* 0x20 */ t2Vector m_fUV0[4]; // the PSP's float m_fUV0[2][4]: the four corners
    // The patch's x, y, z and w control rows multiplied by the bicubic basis (PSP names; float[4][4] there).
    /* 0x40 */ t4Matrix m_fBm0;
    /* 0x80 */ t4Matrix m_fBm1;
    /* 0xC0 */ t4Matrix m_fBm2;
    /* 0x100 */ t4Matrix m_fBm3;
    /* 0x140 */ t4Vector m_fvBSphere; // PSP name: the bounding sphere (FrustumIntersector::insidepatch)
    /* 0x150 */ tResourceID m_RID;
    /* 0x154 */ tStreamMap m_SMap;
    /* 0x158 */ t3Vector m_fvMin;
    /* 0x164 */ t3Vector m_fvMax;
    /* 0x170 */ char Unknown170[0x30];
    /* 0x1A0 */ short m_sTextures[3]; // PSP name
    // The patch's entry in the bezier cache at each level, or -1 (July 17 assert "Patch->m_sCacheRecord[Size] < 0"
    // in render/beziercache.cpp); AddPatch copies it into the list entry.
    /* 0x1A6 */ unsigned short m_sCacheRecord[3];
};

// Streams the world's chunks. Only the members used by decompiled code are declared.
class tStreamDataHeader;
class cChunkResolve;
struct tMaterialRecord;
struct tSplineRecord;
struct tParticleModelRecord;

// A block of world memory (PSP layout, bool is 4 bytes on the PS2).
struct tWorldMemBlock {
    /* 0x00 */ char* pBaseMem;
    /* 0x04 */ int iBaseSize;
    /* 0x08 */ int iOffset;
    /* 0x0C */ int iPad;
    /* 0x10 */ bool bActive;
    /* 0x14 */ tWorldMemBlock* pNext;

    // Bytes to skip so that the next allocation is aligned.
    int getPad(int align) const
    {
        int pad = 0;
        int remainder = iOffset % align;
        if (remainder != 0) {
            pad = align - remainder;
        }
        return pad;
    }
};

// Owns a pool of world memory blocks. Only what decompiled code uses is declared.
class cWorldBlockAllocator {
public:
    ~cWorldBlockAllocator();
    tWorldMemBlock* getFreeBlock(); // PSP name
    void init(unsigned int uiNumBlocks, unsigned int uiBlockSize);
    void releaseBlock(tWorldMemBlock* pMemBlock);

    /* 0x00 */ unsigned int m_uiBlockSize;
    /* 0x04 */ unsigned int m_uiTotalBlocks;
    /* 0x08 */ unsigned int m_uiNumFreeBlocks;
    /* 0x0C */ tWorldMemBlock* m_pBlockArray;
    /* 0x10 */ tWorldMemBlock* m_pFreeBlocks;
};

// The block sizes the world memory comes in (PSP names).
enum eWorldBlockMemType {
    kWBlockMem_16k = 0,
    kWBlockMem_32k = 1,
    kWBlockMem_128k = 2,
    kWBlockMem_Num = 3,
};

// How many blocks of one size the world memory has (PSP layout).
struct tWorldBlockMemType {
    /* 0x0 */ eWorldBlockMemType type;
    /* 0x4 */ unsigned int uiNumBlock;
    /* 0x8 */ unsigned int uiBlockSize;
};

// The allocator for one loaded section's memory. Only the members used by decompiled code are declared.
class cSectionBlockAllocator {
public:
    cSectionBlockAllocator(cWorldBlockAllocator* pAllocator, unsigned int uiSectionID);
    ~cSectionBlockAllocator();
    void releaseBlocks();
    void* allocate(unsigned int uiSize, int type); // PSP name (0x3A7878)
    // Puts a fresh block at the head of the section's list and makes it the one to allocate from (the PSP has this
    // out of line as cSectionBlockAllocator::getNewBlock; the name below is descriptive).
    void addNewBlock()
    {
        tWorldMemBlock* block = m_pBlockAllocator->getFreeBlock();
        block->iOffset = 0;
        block->iPad = 0;
        block->pNext = m_pAllocBlocks;
        m_pAllocBlocks = block;
        m_pMRUBlock = block;
        m_uiNumBlocks++;
    }

    /* 0x00 */ cWorldBlockAllocator* m_pBlockAllocator;
    /* 0x04 */ unsigned int m_uiSectionID;
    /* 0x08 */ unsigned int m_uiNumBlocks;
    /* 0x0C */ tWorldMemBlock* m_pAllocBlocks;
    /* 0x10 */ tWorldMemBlock* m_pMRUBlock;
};

// The world's memory blocks. Only the destructor is needed so far.
class cWorldMemoryMan {
public:
    cWorldMemoryMan();
    ~cWorldMemoryMan();
    void activateSectionMem(unsigned int uiSectionID, eWorldBlockMemType blocktype);
    void deactivateSectionMem(unsigned int uiSectionID);
    // Inline on the PS2 (out of line in the PSP build): shared data comes from the heap, section data from the
    // section's block allocator.
    // Defined in worldcache.cpp: a string literal in an inline in this header would be emitted into every file
    // that includes it.
    inline void* allocate(unsigned int uiSize, unsigned int uiSectionID, int iType);

    /* 0x00 */ cWorldBlockAllocator m_BlockAllocator[3];
    /* 0x3C */ cSectionBlockAllocator* m_pSectionAllocator[64];

    static tWorldBlockMemType m_BlockMemType[kWBlockMem_Num];
};

// One cached resource: a reference count and the resource's address divided by 4 (0 if not loaded).
struct tWorldCacheDataTag {
    /* 0x0 */ unsigned int m_bfuiRefCnt : 8;
    /* 0x1 */ unsigned int m_bfuiMemLoc : 24;
};

// The tags of one kind of data.
struct tWorldCacheDataTable {
    /* 0x0 */ tWorldCacheDataTag* m_pDataTag;
    /* 0x4 */ unsigned int m_uiNumTag;
};

// The table of cached world data. Only the members used by decompiled code are declared.
class cWorldCacheTable {
public:
    cWorldCacheTable(short* piSectionTable);
    ~cWorldCacheTable();

    static void* TAG24toADD32(int a) { return reinterpret_cast<void*>(a << 2); }
    static int ADD32toTAG24(int a) { return a >> 2; }
    void set(eBxStreamDataType dataType, unsigned int uiUID, char* pData)
    {
        m_pCacheTable[dataType].m_pDataTag[uiUID].m_bfuiMemLoc = ADD32toTAG24(reinterpret_cast<int>(pData));
    }
    // True when the resource is loaded (PSP name and spelling).
    bool isValidResouce(eBxStreamDataType type, unsigned int uiUID)
    {
        if (m_pCacheTable[type].m_uiNumTag < uiUID) {
            return false;
        }
        return m_pCacheTable[type].m_pDataTag[uiUID].m_bfuiMemLoc != 0;
    }
    void* get(eBxStreamDataType dataType, unsigned int uiUID)
    {
        int iMemLoc = m_pCacheTable[dataType].m_pDataTag[uiUID].m_bfuiMemLoc;
        return iMemLoc ? TAG24toADD32(iMemLoc) : 0;
    }

    // Adds a reference; true if the resource already had one (it is loaded), false for the first. PSP name.
    bool testIncrement(eBxStreamDataType dataType, unsigned int uiUID)
    {
        if (m_pCacheTable[dataType].m_pDataTag[uiUID].m_bfuiRefCnt != 0) {
            m_pCacheTable[dataType].m_pDataTag[uiUID].m_bfuiRefCnt++;
            return true;
        }
        m_pCacheTable[dataType].m_pDataTag[uiUID].m_bfuiRefCnt++;
        return false;
    }

    // Drops a reference; the last one returns the resource's address and (with clear) forgets it.
    // The tags local indexed at each use is the PSP build's shape; a pointer to the tag swaps an address add.
    void* testDecrement(eBxStreamDataType dataType, unsigned int uiUID, bool bMemFail)
    {
        tWorldCacheDataTag* pDataCacheTags = m_pCacheTable[dataType].m_pDataTag;
        if (--pDataCacheTags[uiUID].m_bfuiRefCnt == 0) {
            int location = pDataCacheTags[uiUID].m_bfuiMemLoc;
            if (bMemFail) {
                pDataCacheTags[uiUID].m_bfuiMemLoc = 0;
            }
            return TAG24toADD32(location);
        }
        return 0;
    }

    /* 0x00 */ char* m_pCacheTableMem;
    /* 0x04 */ tWorldCacheDataTable m_pCacheTable[kBxStreamData_Num];
    /* 0xE4 */ short* m_piTable;
};

// One page entry: a stream data type and the resource that follows it. Size 4.
struct tPageEntry {
    /* 0x0 */ unsigned char m_uiType;
    /* 0x1 */ unsigned char m_uiSectionID;
    /* 0x2 */ unsigned short m_uiGUID;
};

// A BSP hull of the world data. Size 0x44.
struct tBxBSPHull {
    /* 0x00 */ unsigned short m_uiNumChunk;
    /* 0x02 */ unsigned short m_uiHullIndex;
    /* 0x04 */ unsigned int m_uiOffset; // of the hull's chunks in the stream file
    /* 0x08 */ unsigned int m_uiTotalDataSize;
    /* 0x0C */ unsigned short m_usNumData[28];
};

// The pages of streamed data that one hull needs. Size 0x14 in the PSP build.
class cHullPage {
public:
    cHullPage(const tBxBSPHull* pBSPHull);
    ~cHullPage();
    unsigned int getNumEntry() const { return m_uiCurrentPageEntry; }
    void add(eBxStreamDataType eType, tResourceID RID)
    {
        m_pPageEntries[m_uiCurrentPageEntry].m_uiType = eType;
        m_pPageEntries[m_uiCurrentPageEntry].m_uiSectionID = RID.m_bfRID.m_uiSectionID;
        m_pPageEntries[m_uiCurrentPageEntry].m_uiGUID = RID.m_bfRID.m_uiUID;
        m_uiCurrentPageEntry++;
    }
    void getEntry(unsigned int uiIndx, eBxStreamDataType& eType, tResourceID& RID)
    {
        eType = static_cast<eBxStreamDataType>(m_pPageEntries[uiIndx].m_uiType);
        RID.m_bfRID.m_uiSectionID = m_pPageEntries[uiIndx].m_uiSectionID;
        RID.m_bfRID.m_uiUID = m_pPageEntries[uiIndx].m_uiGUID;
    }

    /* 0x00 */ const tBxBSPHull* m_pBSPHull;
    /* 0x04 */ unsigned int m_uiNumPageEntry;
    /* 0x08 */ unsigned int m_uiCurrentPageEntry;
    /* 0x0C */ tPageEntry* m_pPageEntries;
};

class cWorldCache {
public:
    // The load priority for each tSectionMap::Priority (PSP name).
    static float m_SectionLoadPriority[3];
    // True when the resource is loaded; section 0xFF is the shared table (PSP name and spelling).
    bool isValidResouce(eBxStreamDataType type, tResourceID RID)
    {
        unsigned int section = RID.m_bfRID.m_uiSectionID;
        unsigned int index = RID.m_bfRID.m_uiUID;
        if (section == 0xFF) {
            return m_pSharedCacheTable->isValidResouce(type, index);
        }
        if (section < mp_DataHeader->m_uiNumSections && m_pSectionCacheTable[section] != 0) {
            return m_pSectionCacheTable[section]->isValidResouce(type, index);
        }
        return false;
    }
    tModelRecord* getModel(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tModelRecord*>(table->get(kBxStreamData_Model, RID.m_bfRID.m_uiUID));
    }
    tSplineRecord* getSpline(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tSplineRecord*>(table->get(kBxStreamData_Spline, RID.m_bfRID.m_uiUID));
    }
    tMaterialRecord* getMaterial(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tMaterialRecord*>(table->get(kBxStreamData_Material, RID.m_bfRID.m_uiUID));
    }
    tPatchRecord* getPatch(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tPatchRecord*>(table->get(kBxStreamData_Patch, RID.m_bfRID.m_uiUID));
    }
    tCollideModelRecord* getCollideModel(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tCollideModelRecord*>(table->get(kBxStreamData_CollideModel, RID.m_bfRID.m_uiUID));
    }
    unsigned int getWorldCheckSum() const { return mp_DataHeader->m_uiCheckSum; }
    tInstanceRecord* getInstance(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tInstanceRecord*>(table->get(kBxStreamData_Instance, RID.m_bfRID.m_uiUID));
    }
    tParticleModelRecord* getParticleModel(tResourceID RID) const
    {
        cWorldCacheTable* table = m_pSectionCacheTable[RID.m_bfRID.m_uiSectionID];
        if (table == 0) {
            return 0;
        }
        return static_cast<tParticleModelRecord*>(table->get(kBxStreamData_ParticleModel, RID.m_bfRID.m_uiUID));
    }
    int getNumInstances(unsigned int uiSection) const
    {
        return mp_DataHeader->m_pSection[uiSection].m_iTable[kBxStreamData_Instance];
    }
    bool isSectionLoaded(unsigned int section) { return m_WorldView.isSectionLoaded(section); }
    void activateSection(unsigned int id) { m_WorldView.activateSection(id); }
    unsigned int getNumPatches(unsigned int uiSection) const
    {
        return mp_DataHeader->m_pSection[uiSection].m_iTable[kBxStreamData_Patch];
    }
    void activateSectionPatches(unsigned int uiSectionID);
    bool init(const char* baseFileName, nash::Nash* pNash);
    unsigned int getNumSections() { return m_WorldView.getNumSections(); }
    const char* getSectionName(unsigned int id) { return m_WorldView.getSectionName(id); }
    void touchPage(unsigned int uiHullPage, float fPriority);

    enum eHullPageState {
        kHullPage_Empty = 0,
        kHullPage_Queued = 1,
        kHullPage_Loading = 2,
        kHullPage_Active = 3,
        kHullPage_InActive = 4,
    };

    // A loaded hull page. Size 0x18, same as the PSP build.
    struct tWorldCacheHullPage {
        /* 0x00 */ eHullPageState m_State;
        /* 0x04 */ bool m_bLock;
        /* 0x08 */ cHullPage* mp_Page;
        /* 0x0C */ float m_fPriority;
        /* 0x10 */ int m_iTouchTick;
        /* 0x14 */ int m_iRenderTick;
    };

    void initPageMap();
    bool isPageEmpty(unsigned int uiHullPage);
    bool isPageLoaded(unsigned int uiHullPage);
    bool isPageLocked(unsigned int page);
    void flushOnePage();
    void resetPageMap();
    void deactivateSectionMem(unsigned int uiSectionID);
    void activateSectionMem(unsigned int uiSectionID, eWorldBlockMemType blocktype);
    void purgePage(unsigned int uiHullPage);
    void removeBxStreamData(unsigned int uiHullPage, eBxStreamDataType dataType, tResourceID RID);
    // Records a streamed resource on its page and caches it, resolving it unless it is the null chunk.
    char* addBxStreamDataTest(unsigned int uiHullPage, eBxStreamDataType dataType, tResourceID RID, unsigned int uiDataSize);
    void addBxStreamDataSubmit(unsigned int uiHullPage, eBxStreamDataType dataType, tResourceID RID, char* pData);
    void flushPage(unsigned int uiHullPage);
    void signalPageLoadComplete(unsigned int uiHullPage);
    void setPageLock(unsigned int uiHullPage, bool bLock);
    void update();
    void updatePages();
    void flushInActivePages();
    void limitBandWidth(bool bVal) { m_StreamMan.limitBandWidth(bVal); } // PSP name, inline on the PS2
    cWorldCache();
    ~cWorldCache();
    void purge();
    void reset();

    /* 0x000 */ tStreamDataHeader* mp_DataHeader;
    /* 0x004 */ cWorldCacheTable* m_pSharedCacheTable;
    /* 0x008 */ cWorldCacheTable** m_pSectionCacheTable;
    /* 0x00C */ cWorldMemoryMan* m_pWorldMemMan;
    /* 0x010 */ cWorldView m_WorldView;
    /* 0x300 */ cStreamMan m_StreamMan;
    /* 0x3E8 */ cChunkResolve* mp_ChunkResolve;
    /* 0x3EC */ unsigned int m_uiNumHullPage;
    /* 0x3F0 */ tWorldCacheHullPage m_HullPages[256];
    /* 0x1BF0 */ int m_iTouchStaleAge; // in ticks
};

// True when the instance's section is active and its hull page is loaded (PSP name).
inline bool cWorld::isValid(tInstanceRecord* instance)
{
    cWorldCache* cache = m_pWorldCache;
    if (instance->m_SMap.m_uiSectionID == 0xFF) { // no section
        return true;
    }
    if (cache->m_WorldView.isSectionIDActive(instance->m_SMap.m_uiSectionID)) {
        return cache->m_HullPages[instance->m_SMap.m_iHullID].m_State == cWorldCache::kHullPage_Active;
    }
    return false;
}

// True when the patch has a hull page, its section is active and the page is loaded (PSP name).
inline bool cWorld::isValid(tPatchRecord* patch)
{
    cWorldCache* cache = m_pWorldCache;
    if (patch->m_SMap.m_iHullID < 0) {
        return false;
    }
    if (cache->m_WorldView.isSectionIDActive(patch->m_SMap.m_uiSectionID)) {
        return cache->m_HullPages[patch->m_SMap.m_iHullID].m_State == cWorldCache::kHullPage_Active;
    }
    return false;
}

inline bool cWorld::isValidResouce(eBxStreamDataType type, tResourceID RID)
{
    return m_pWorldCache->isValidResouce(type, RID);
}

inline tModelRecord* cWorld::getModelResource(tResourceID RID)
{
    return m_pWorldCache->getModel(RID);
}

inline tPatchRecord* cWorld::getPatchResource(tResourceID RID)
{
    return m_pWorldCache->getPatch(RID);
}

inline tInstanceRecord* cWorld::getInstanceResource(tResourceID RID)
{
    return m_pWorldCache->getInstance(RID);
}

inline tParticleModelRecord* cWorld::getParticleModelResource(tResourceID RID)
{
    return m_pWorldCache->getParticleModel(RID);
}

inline int cWorld::getNumInstances(unsigned int section) const
{
    return m_pWorldCache->getNumInstances(section);
}

inline void cWorld::enableStreamFocus(eStreamFocusID id, bool active)
{
    m_pWorldCache->m_WorldView.m_StreamFocus[id].m_bActive = active;
}

inline void cWorld::setStreamFocus(eStreamFocusID id, const t4Vector& position, float radius)
{
    m_pWorldCache->m_WorldView.setFocus(id, position, radius);
}

inline bool cWorld::getStreamFocus(eStreamFocusID id, t4Vector& pos, float& fsafeRadius)
{
    return m_pWorldCache->m_WorldView.getFocus(id, pos, fsafeRadius);
}

inline const char* cWorld::getSectionName(unsigned int section)
{
    return m_pWorldCache->getSectionName(section);
}

inline unsigned int cWorld::getNumSections()
{
    return m_pWorldCache->getNumSections();
}

inline void cWorld::activateSection(unsigned int id)
{
    m_pWorldCache->activateSection(id);
}

inline bool cWorld::isSectionLoaded(unsigned int section)
{
    return m_pWorldCache->isSectionLoaded(section);
}

inline tCollideModelRecord* cWorld::getCollideModelResource(tResourceID RID)
{
    return m_pWorldCache->getCollideModel(RID);
}

inline unsigned int cWorld::getWorldCheckSum() const
{
    return m_pWorldCache->getWorldCheckSum();
}

inline tSplineRecord* cWorld::getSplineResource(tResourceID RID)
{
    return m_pWorldCache->getSpline(RID);
}

inline tMaterialRecord* cWorld::getMaterialResource(tResourceID RID)
{
    return m_pWorldCache->getMaterial(RID);
}

inline void cWorld::limitBandWidth(bool bVal)
{
    m_pWorldCache->limitBandWidth(bVal);
}

inline void cWorld::flushInActivePages()
{
    m_pWorldCache->flushInActivePages();
}

#endif /* WORLD_WORLDCACHE_H */
