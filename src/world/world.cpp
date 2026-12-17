#include "common.h"
#include "world/chunkresolve.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "world/wscriptcache.h"
#include "wscript/wscriptman.h"
#include "object/instancenode.h"
#include "worldpainter/worldpainterman.h"
#include "bx/bxstring.h"
#include "filesys.h"
#include <string.h>
#include "render/graphicsman.h"
#include "intersect/tree.h"
#include "bx/memman.h"

INCLUDE_ASM("world/world", __6cWorld);
#ifdef SKIP_ASM
cWorld::cWorld()
{
    m_pTheWorld = this;
    m_pWorldCache = new ("cWorldCache", 0, 0) cWorldCache;
    m_pWScriptCache = new ("cWScriptCache", 0, 0) cWScriptCache(this);
    m_pWorldPainterMan = new ("cWorldPainterMan", 0, 0) cWorldPainterMan;
    m_pHashMap = 0;
    m_pSphTrees = 0;
    SphereTree::initCache(10, 4, 2, 5);
}
#endif

INCLUDE_ASM("world/world", _$_6cWorld);
#ifdef SKIP_ASM
cWorld::~cWorld()
{
    GrMan->PurgeMeshData();
    delete m_pWorldCache;
    delete m_pWScriptCache;
    delete m_pWorldPainterMan;
    SphereTree::purgeCache();
    m_pTheWorld = 0;
}
#endif

INCLUDE_ASM("world/world", init__6cWorld);
#ifdef SKIP_ASM
void cWorld::init()
{
    resetMap();
}
#endif

INCLUDE_ASM("world/world", resetMap__6cWorld);
#ifdef SKIP_ASM
// Sets every instance of the loaded sections back to its starting flags (the high half) and marks it.
void cWorld::resetMap()
{
    tResourceID id;
    // The PSP build constructs the ID as invalid. tResourceID can't have a constructor here (it sits in unions),
    // and setting it through a reference gives the same code as one.
    unsigned int& raw = id.m_uiRID;
    raw = 0xFFFFFFFF;
    for (unsigned int section = 0; section < getNumSections(); section++) {
        if (isSectionLoaded(section)) {
            int numInstances = getNumInstances(section);
            id.m_bfRID.m_uiSectionID = section;
            for (int i = 0; i < numInstances; i++) {
                id.m_bfRID.m_uiUID = i;
                tInstanceRecord* instance = getInstanceResource(id);
                if (instance) {
                    instance->m_iFlags &= 0xFFFF0000;
                    instance->m_iFlags |= instance->m_iFlags >> 16;
                    instance->m_iFlags |= 2;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("world/world", update__6cWorld);
#ifdef SKIP_ASM
// The PSP build also times this with a cScopeTimer and updates the stream statistics.
void cWorld::update()
{
    m_pWorldCache->update();
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cWorld* cWorld::m_pTheWorld = 0;
#endif

INCLUDE_ASM("world/world", isValidMap__6cWorldPCciPQ26cWorld17tWorldSectionScan);
#ifdef SKIP_ASM
// Loads the map's stream data and marks which of the sections exist; true when it is valid and has any of them.
bool cWorld::isValidMap(const char* file, int count, tWorldSectionScan* sections)
{
    tStreamDataHeader* header =
        reinterpret_cast<tStreamDataHeader*>(FILE_loadz("|" + cBXString(file) + ".sdb", 0x3000000));
    bool valid = header && *reinterpret_cast<unsigned short*>(header->m_cCookie) == 0x3800;
    if (valid) {
        header->m_pSection = reinterpret_cast<tBxSection*>(reinterpret_cast<char*>(header) + 0x50);
        valid = false;
        for (int i = 0; i < count; i++) {
            sections[i].bFound = false;
            cBXString name(sections[i].sectionName);
            name.makeUpper();
            for (unsigned int j = 0; j < header->m_uiNumSections; j++) {
                if (strcmp(header->m_pSection[j].m_sSectionName, name) == 0) {
                    valid = true;
                    sections[i].bFound = true;
                    break;
                }
            }
        }
    }
    if (header) {
        delete[] reinterpret_cast<char*>(header);
    }
    return valid;
}
#endif

INCLUDE_ASM("world/world", load__6cWorldPCcPQ24nash4Nash);
#ifdef SKIP_ASM
void cWorld::load(const char* base, nash::Nash* nash)
{
    // Not used in the PS2 build (the PSP build goes on to make a hash map from it).
    cBXString fileName(base);
    m_pWorldCache->reset();
    m_pWorldCache->init(base, nash);
    m_pWScriptCache->init(m_pWorldCache->getNumSections());
    m_pWorldPainterMan->init(m_pWorldCache->getNumSections());
}
#endif

INCLUDE_ASM("world/world", getWScriptHeaderId__C6cWorldPC15tInstanceRecordi);
#ifdef SKIP_ASM
tResourceID cWorld::getWScriptHeaderId(const tInstanceRecord* inst, int entry) const
{
    return m_pWScriptCache->getWScriptHeaderId(inst, entry);
}
#endif

INCLUDE_ASM("world/world", getNumGlobalScripts__C6cWorldUi);
#ifdef SKIP_ASM
int cWorld::getNumGlobalScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getNumGlobalScripts();
}
#endif

INCLUDE_ASM("world/world", getGlobalScripts__C6cWorldUi);
#ifdef SKIP_ASM
const tWScriptGlobalData* cWorld::getGlobalScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getGlobalScripts();
}
#endif

INCLUDE_ASM("world/world", getNumProcessScripts__C6cWorldUi);
#ifdef SKIP_ASM
int cWorld::getNumProcessScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getNumProcessScripts();
}
#endif

INCLUDE_ASM("world/world", getProcessScripts__C6cWorldUi);
#ifdef SKIP_ASM
const tWScriptProcessData* cWorld::getProcessScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getProcessScripts();
}
#endif

INCLUDE_RODATA("world/world", D_00494D58);

INCLUDE_RODATA("world/world", D_00494D68);

INCLUDE_RODATA("world/world", D_00494D78);

INCLUDE_ASM("world/world", getNumMissionScripts__C6cWorldUi);
#ifdef SKIP_ASM
int cWorld::getNumMissionScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getNumMissionScripts();
}
#endif

INCLUDE_ASM("world/world", getMissionScripts__C6cWorldUi);
#ifdef SKIP_ASM
const tWScriptMissionData* cWorld::getMissionScripts(unsigned int sectionId) const
{
    return m_pWScriptCache->mpCache[sectionId].getMissionScripts();
}
#endif

INCLUDE_ASM("world/world", getPolyModelInfo__6cWorldPC15tInstanceRecord);
#ifdef SKIP_ASM
tPolyModelList* cWorld::getPolyModelInfo(const tInstanceRecord* pInst)
{
    return pInst->m_pCollideRecord->CollideModel->m_pPolyModelList;
}
#endif

INCLUDE_ASM("world/world", getSphereTreeInfo__6cWorldPC15tInstanceRecord);
#ifdef SKIP_ASM
tSphTreeList* cWorld::getSphereTreeInfo(const tInstanceRecord* pInst)
{
    return pInst->m_pCollideRecord->CollideModel->m_pSphTreeList;
}
#endif

INCLUDE_ASM("world/world", getMeshTree__12tSphTreeListi);
#ifdef SKIP_ASM
bxSphereTree* tSphTreeList::getMeshTree(int meshNum)
{
    return &MeshTree[meshNum];
}
#endif

INCLUDE_ASM("world/world", getMeshPolyModel__14tPolyModelListi);
#ifdef SKIP_ASM
tPolyModelMesh* tPolyModelList::getMeshPolyModel(int meshNum)
{
    return MeshPolyModel[meshNum];
}
#endif

INCLUDE_ASM("world/world", getWScriptScript__6cWorldRC11tResourceID);
#ifdef SKIP_ASM
// A resource id holds the section in its low byte and the script index above it.
const char* cWorld::getWScriptScript(const tResourceID& scriptId)
{
    return m_pWScriptCache->mpCache[scriptId.m_uiRID & 0xFF].getWScriptScript(scriptId.m_uiRID >> 8);
}
#endif

