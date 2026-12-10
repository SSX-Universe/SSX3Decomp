#include "common.h"
#include "bx/memman.h"
#include "replay/frameptr.h"
#include "world/worldcache.h"
#include "world/world.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "object/instancenode.h"
#include "realmem.h"
#include "huff.h"
#include "main/crowdman2d.h"
#include "object/objnode.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "replay/frame.h"
#include "util/objectinterface.h"
#include "bx/bxutil.h"
#include "be/be.h"
#include "ai/ai.h"
#include "ai/focusbox.h"
#include "visualfx/avalanche.h"
#include "wscript/wscriptman.h"
#include "object/particlenode.h"
#include "worldpainter/worldpainterman.h"
#include "object/crowdman3d.h"
#include "object/debouncenode.h"
#include "object/animobject.h"
#include "object/animdelta.h"
#include "object/animcombo.h"
#include "object/animteeter.h"
#include "object/flexbridgenode.h"
#include "object/counternode.h"
#include "object/boostnode.h"
#include "object/fencenode.h"
#include "object/flagnode.h"
#include "object/meshanimnode.h"
#include "object/railmannode.h"
#include "object/floatingnode.h"
#include "object/conveyornode.h"
#include "object/movenode.h"
#include "object/floatrailnode.h"
#include "object/springrailnode.h"

INCLUDE_ASM("replay/frameptr", __15cReplayFramePtr);
#ifdef SKIP_ASM
cReplayFramePtr::cReplayFramePtr()
{
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/frameptr", initBlock__15cReplayFramePtri);
#ifdef SKIP_ASM
void cReplayFramePtr::initBlock(int size)
{
    Block = new ("Frame Block", 0, 0) char[size];
    Size = 0;
    WriteData = Block;
    ReadData = Block;
}
#endif

INCLUDE_ASM("replay/frameptr", setBlock__15cReplayFramePtrPci);
#ifdef SKIP_ASM
void cReplayFramePtr::setBlock(char* block, int size)
{
    Block = block;
    WriteData = Block + size;
    ReadData = Block;
    Size = size;
}
#endif

INCLUDE_ASM("replay/frameptr", purgeBlock__15cReplayFramePtr);
#ifdef SKIP_ASM
void cReplayFramePtr::purgeBlock()
{
    if (Block)
    {
        delete[] Block;
    }
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/frameptr", readRewind__15cReplayFramePtr);
#ifdef SKIP_ASM
// Restarts reading from the beginning of the block.
void cReplayFramePtr::readRewind()
{
    ReadData = Block;
}
#endif

INCLUDE_ASM("replay/frameptr", writeRewind__15cReplayFramePtr);
#ifdef SKIP_ASM
// Restarts writing at the beginning of the block.
void cReplayFramePtr::writeRewind()
{
    WriteData = Block;
    Size = 0;
}
#endif

INCLUDE_ASM("replay/frameptr", write__15cReplayFramePtrPCci);
#ifdef SKIP_ASM
void cReplayFramePtr::write(const char* data, int size)
{
    MEM_copy(WriteData, data, size);
    WriteData += size;
    Size += size;
}
#endif

INCLUDE_ASM("replay/frameptr", read__15cReplayFramePtrPci);
#ifdef SKIP_ASM
void cReplayFramePtr::read(char* data, int size)
{
    MEM_copy(data, ReadData, size);
    ReadData += size;
}
#endif

INCLUDE_ASM("replay/frameptr", peekObjNodeType__15cReplayFramePtr);
#ifdef SKIP_ASM
// The type of the next object node state, without moving the read cursor.
tObjNodeType cReplayFramePtr::peekObjNodeType()
{
    cTypeObjNodeState obj;
    char* save = ReadData;
    read(reinterpret_cast<char*>(&obj), sizeof(obj));
    ReadData = save;
    return (tObjNodeType)obj.ObjNodeType;
}
#endif

INCLUDE_ASM("replay/frameptr", loadBlock__15cReplayFramePtrPPcP13tFramePtrSave);
#ifdef SKIP_ASM
// Unpacks a saved block into this one and moves *data past it. The save's first word is only checked by an
// assert (compiled out).
bool cReplayFramePtr::loadBlock(char** data, tFramePtrSave* save)
{
    int type;
    MEM_copy(&type, save, sizeof(type));
    int packedSize;
    MEM_copy(&packedSize, *data, sizeof(packedSize));
    *data += sizeof(packedSize);
    int size = HUFF_decode(*data, 0, Block);
    *data += packedSize;
    WriteData = Block + size;
    readRewind();
    return true;
}
#endif

INCLUDE_ASM("replay/frameptr", readReplayInstance__15cReplayFramePtr);
#ifdef SKIP_ASM
tInstanceRecord* cReplayFramePtr::readReplayInstance()
{
    tInstanceRecord* instance = 0;
    tResourceID id;
    unsigned int invalid = 0xFFFFFFFF;
    id.m_ID = invalid;
    read(reinterpret_cast<char*>(&id), sizeof(id));
    if (id != tResourceID::Invalid()) {
        instance = SSXApp->Game->InstanceMan->getInstanceRecord(id);
        if (!instance) {
            instance = cWorld::m_pTheWorld->getInstanceResource(id);
        }
    }
    return instance;
}
#endif

INCLUDE_ASM("replay/frameptr", readReplayInstance__15cReplayFramePtrP13cInstanceNode);
#ifdef SKIP_ASM
// Also gives the instance back its node and its saved flags.
tInstanceRecord* cReplayFramePtr::readReplayInstance(cInstanceNode* node)
{
    tInstanceRecord* instance = 0;
    tUnknownReplayInstance save;
    unsigned int invalid = 0xFFFFFFFF;
    save.Id.m_ID = invalid;
    read(reinterpret_cast<char*>(&save), sizeof(save));
    if (save.Id != tResourceID::Invalid()) {
        instance = cWorld::m_pTheWorld->getInstanceResource(save.Id);
        instance->m_pActiveNode = node;
        instance->m_iFlags = (instance->m_iFlags & 0xFFFF0300) | (save.Flags & 0xFCFF);
    }
    return instance;
}
#endif

INCLUDE_ASM("replay/frameptr", writeReplayInstance__15cReplayFramePtrPC15tInstanceRecord);
#ifdef SKIP_ASM
void cReplayFramePtr::writeReplayInstance(const tInstanceRecord* record)
{
    tResourceID id;
    unsigned int invalid = 0xFFFFFFFF;
    id.m_ID = invalid;
    if (record) {
        id = record->m_RID;
    }
    write(reinterpret_cast<const char*>(&id), sizeof(id));
}
#endif

INCLUDE_ASM("replay/frameptr", writeReplayInstance__15cReplayFramePtrP13cInstanceNode);
#ifdef SKIP_ASM
void cReplayFramePtr::writeReplayInstance(cInstanceNode* node)
{
    tUnknownReplayInstance save;
    unsigned int invalid = 0xFFFFFFFF;
    save.Id.m_ID = invalid;
    tInstanceRecord* record = node->Instance;
    if (record) {
        save.Id = record->m_RID;
        save.Flags = record->m_iFlags;
    } else {
        save.Flags = 0;
    }
    write(reinterpret_cast<const char*>(&save), sizeof(save));
}
#endif

INCLUDE_ASM("replay/frameptr", putFrameBlock__15cReplayFramePtrb);
#ifdef SKIP_ASM
void cReplayFramePtr::putFrameBlock(bool) {}
#endif

INCLUDE_ASM("replay/frameptr", getFrameBlock__15cReplayFramePtrb);
#ifdef SKIP_ASM
void cReplayFramePtr::getFrameBlock(bool) {}
#endif

INCLUDE_RODATA("replay/frameptr", D_00481730);
