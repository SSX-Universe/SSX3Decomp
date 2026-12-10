#ifndef INPUT_INPUTMAP_H
#define INPUT_INPUTMAP_H

#include "common.h"
#include "input/inputparse.h"

class cInputMapParser;
class cInputPad;
union tInputOpCode;

// Maps pad input to game actions through compiled expressions. Layout from the PSP debug info. Size 0x18.
class cInputMap {
public:
    bool getState(cInputPad* pad, int state); // PSP name; bool like cFEInput::isStart, which passes it on
    void init(int maxMaps);
    void loadMapFile(const char* file, int length);
    void purgeMapFile();
    void loadMapFile(const char* fileName); // loads a map file and passes it to loadMapFile
    void compileMap(int map, const char* code);
    float getValue(cInputPad* pad, int state);
    void purge(); // frees the map table and the op code buffer
    // getValue with a button modifier and eight config values (Config[1-8]) for the expression
    float func_00321010(cInputPad* pad, int state, eButtonModifiers modifier, float c1, float c2, float c3,
                        float c4, float c5, float c6, float c7, float c8);
    // func_00321010 compared with 0.0 (unnamed; devvy: getState1).
    bool func_00321188(cInputPad* pad, int state, eButtonModifiers modifier, float c1, float c2, float c3, float c4,
                       float c5, float c6, float c7, float c8);

    /* 0x00 */ int MaxMaps;
    /* 0x04 */ int* MapOffset; // -1 for a map with no code
    /* 0x08 */ cInputMapParser* Parser;
    /* 0x0C */ int OpCodeLen;
    /* 0x10 */ int OpCodeTop;
    /* 0x14 */ tInputOpCode* OpCodeBuf;
};

#endif /* INPUT_INPUTMAP_H */
