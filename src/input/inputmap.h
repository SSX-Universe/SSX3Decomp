#ifndef INPUT_INPUTMAP_H
#define INPUT_INPUTMAP_H

#include "common.h"

class cInputMapParser;
class cInputPad;
union tInputOpCode;

// Maps pad input to game actions through compiled expressions. Layout from the PSP debug info. Size 0x18.
class cInputMap {
public:
    int getState(cInputPad* pad, int state); // PSP name
    void init(int maxMaps);
    void loadMapFile(const char* file, int length);
    void purgeMapFile();
    void func_00320D50(const char* fileName); // loads a map file and passes it to loadMapFile
    void compileMap(int map, const char* code);
    float getValue(cInputPad* pad, int state);

    /* 0x00 */ int MaxMaps;
    /* 0x04 */ int* MapOffset; // -1 for a map with no code
    /* 0x08 */ cInputMapParser* Parser;
    /* 0x0C */ int OpCodeLen;
    /* 0x10 */ int OpCodeTop;
    /* 0x14 */ tInputOpCode* OpCodeBuf;
};

#endif /* INPUT_INPUTMAP_H */
