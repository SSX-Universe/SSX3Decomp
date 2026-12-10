#include "common.h"
#include "bx/memman.h"
#include "realmem.h"
#include "input/inputmap.h"
#include "input/inputparse.h"
#include "filesys.h"

INCLUDE_ASM("input/inputmap", init__9cInputMapi);
#ifdef SKIP_ASM
void cInputMap::init(int maxMaps)
{
    MaxMaps = maxMaps;
    MapOffset = new ("InputMapTable", 0, 0) int[maxMaps];
    MEM_fill(MapOffset, 0xFFFFFFFF, MaxMaps * sizeof(int));
    OpCodeBuf = 0;
    OpCodeLen = 0;
    OpCodeTop = 0;
}
#endif

INCLUDE_ASM("input/inputmap", purge__9cInputMap);
#ifdef SKIP_ASM
void cInputMap::purge()
{
    if (MapOffset) {
        delete[] MapOffset;
    }
    if (OpCodeBuf) {
        delete[] OpCodeBuf;
    }
}
#endif

INCLUDE_ASM("input/inputmap", loadMapFile__9cInputMapPCc);
#ifdef SKIP_ASM
void cInputMap::loadMapFile(const char* fileName)
{
    int size;
    char* data = FILE_loadsize(fileName, &size, 0x100);
    loadMapFile(data, size);
    delete[] data;
}
#endif

INCLUDE_ASM("input/inputmap", loadMapFile__9cInputMapPCci);
#ifdef SKIP_ASM
void cInputMap::loadMapFile(const char* file, int length)
{
    Parser = new ("InputParser", 0x100, 0) cInputMapParser(file, length);
}
#endif

INCLUDE_ASM("input/inputmap", compileMap__9cInputMapiPCc);
#ifdef SKIP_ASM
// Appends the map's code to the op code buffer, growing the buffer when it gets short.
void cInputMap::compileMap(int map, const char* code)
{
    if (OpCodeLen - OpCodeTop < 0x100) {
        int newLen = OpCodeLen + 0x400;
        tInputOpCode* temp = new ("TempOpCodes", 0x100, 0) tInputOpCode[newLen];
        if (OpCodeBuf != 0) {
            MEM_copy(temp, OpCodeBuf, OpCodeLen * sizeof(tInputOpCode));
            delete[] OpCodeBuf;
        }
        OpCodeBuf = temp;
        OpCodeLen = newLen;
    }
    MapOffset[map] = OpCodeTop;
    OpCodeTop += Parser->compileStatement(code, &OpCodeBuf[OpCodeTop], OpCodeLen - OpCodeTop,
                                          kButtonModifier_Default);
}
#endif

INCLUDE_ASM("input/inputmap", purgeMapFile__9cInputMap);
#ifdef SKIP_ASM
// Drops the parser and trims the compiled code to the part in use.
void cInputMap::purgeMapFile()
{
    if (Parser) {
        delete Parser;
    }
    Parser = 0;
    tInputOpCode* code = new ("InputOpCodes", 0, 0) tInputOpCode[OpCodeTop];
    MEM_copy(code, OpCodeBuf, OpCodeTop * sizeof(tInputOpCode));
    delete[] OpCodeBuf;
    OpCodeBuf = code;
    OpCodeLen = OpCodeTop;
}
#endif

INCLUDE_RODATA("input/inputmap", D_0048DD00);

INCLUDE_RODATA("input/inputmap", D_0048DD10);

INCLUDE_RODATA("input/inputmap", D_0048DD20);

INCLUDE_RODATA("input/inputmap", D_0048DD30);

INCLUDE_ASM("input/inputmap", getValue__9cInputMapP9cInputPadi);
#ifdef SKIP_ASM
float cInputMap::getValue(cInputPad* pad, int state)
{
    cInputExec exec;
    return exec.execute(pad, &OpCodeBuf[MapOffset[state]]);
}
#endif

INCLUDE_ASM("input/inputmap", func_00321010__9cInputMapP9cInputPadi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
float cInputMap::func_00321010(cInputPad* pad, int state, eButtonModifiers modifier, float c1, float c2, float c3,
                               float c4, float c5, float c6, float c7, float c8)
{
    cInputExec exec;
    exec.DefaultButtonModifier = modifier;
    exec.Config[1] = c1;
    exec.Config[2] = c2;
    exec.Config[3] = c3;
    exec.Config[4] = c4;
    exec.Config[5] = c5;
    exec.Config[6] = c6;
    exec.Config[7] = c7;
    exec.Config[8] = c8;
    return exec.execute(pad, &OpCodeBuf[MapOffset[state]]);
}
#endif

INCLUDE_ASM("input/inputmap", getState__9cInputMapP9cInputPadi);
#ifdef SKIP_ASM
bool cInputMap::getState(cInputPad* pad, int state)
{
    cInputExec exec;
    return exec.execute(pad, &OpCodeBuf[MapOffset[state]]) != 0.0f;
}
#endif

INCLUDE_ASM("input/inputmap", func_00321188__9cInputMapP9cInputPadi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
// Whether the map's expression for the state is nonzero, with a button modifier and eight config values (Config[1-8])
// (devvy: cInputMap::getState1; func_00321010 compared with 0.0).
bool cInputMap::func_00321188(cInputPad* pad, int state, eButtonModifiers modifier, float c1, float c2, float c3,
                              float c4, float c5, float c6, float c7, float c8)
{
    cInputExec exec;
    exec.DefaultButtonModifier = modifier;
    exec.Config[1] = c1;
    exec.Config[2] = c2;
    exec.Config[3] = c3;
    exec.Config[4] = c4;
    exec.Config[5] = c5;
    exec.Config[6] = c6;
    exec.Config[7] = c7;
    exec.Config[8] = c8;
    return exec.execute(pad, &OpCodeBuf[MapOffset[state]]) != 0.0f;
}
#endif
