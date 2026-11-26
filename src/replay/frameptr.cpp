#include "common.h"
#include "bx/memman.h"
#include "replay/frameptr.h"
#include "realmem.h"
#include "huff.h"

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

INCLUDE_ASM("replay/frameptr", func_0026EB48);

INCLUDE_ASM("replay/frameptr", func_0026EC08);

INCLUDE_ASM("replay/frameptr", func_0026ECD8);

INCLUDE_ASM("replay/frameptr", func_0026ED28);

INCLUDE_ASM("replay/frameptr", putFrameBlock__15cReplayFramePtrb);
#ifdef SKIP_ASM
void cReplayFramePtr::putFrameBlock(bool) {}
#endif

INCLUDE_ASM("replay/frameptr", getFrameBlock__15cReplayFramePtrb);
#ifdef SKIP_ASM
void cReplayFramePtr::getFrameBlock(bool) {}
#endif

INCLUDE_RODATA("replay/frameptr", D_00481730);

