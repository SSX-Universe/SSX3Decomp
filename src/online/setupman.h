#ifndef ONLINE_SETUPMAN_H
#define ONLINE_SETUPMAN_H

#pragma interface

#include "common.h"
#include "network/gamecomm.h"
#include "online/event.h"

// A 0x14-byte message the two machines exchange while they set a race up (no source name).
struct tUnknownSetupMsg {
    tUnknownSetupMsg() {}
    tUnknownSetupMsg(int type, unsigned int value1, unsigned int value2) : Type(type), Unknown04(value1), Unknown08(value2) {}

    /* 0x00 */ int Type;
    /* 0x04 */ unsigned int Unknown04;
    /* 0x08 */ unsigned int Unknown08;
    /* 0x0C */ unsigned char Attributes[7]; // the sending player's character attributes (type 0-3)
};

// The events cSetupMan posts that carry data (no source names; vtables 0x00481150, 0x00481130, 0x004813E0 and
// 0x004813C0, allocation tag "cSetupMan_Update").
struct tUnknownSetupRowEvent : public online::Event { // type 0xFB, size 0x10
    tUnknownSetupRowEvent(int row, int value08 = 0) : online::Event(0xFB), Unknown08(value08), Row(row) {}
    virtual ~tUnknownSetupRowEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Row;
};

struct tUnknownSetupSettingEvent : public online::Event { // type 0xFC, size 0x14
    tUnknownSetupSettingEvent(int row, int value, int value08 = 0)
        : online::Event(0xFC), Unknown08(value08), Row(row), Value(value) {}
    virtual ~tUnknownSetupSettingEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Row;
    /* 0x10 */ int Value;
};

struct tUnknownSetupReadyEvent : public online::Event { // type 0xFD, size 0xC
    tUnknownSetupReadyEvent(int value08) : online::Event(0xFD), Unknown08(value08) {}
    virtual ~tUnknownSetupReadyEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
};

struct tUnknownSetupUnreadyEvent : public online::Event { // type 0xFE, size 0xC
    tUnknownSetupUnreadyEvent(int value08) : online::Event(0xFE), Unknown08(value08) {}
    virtual ~tUnknownSetupUnreadyEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
};

// The online race setup manager: the two machines of a challenge pick their characters and the rules. The class
// name is its allocation tag ("cSetupMan"); the file and the instance's name are from the July 17 prototype's
// assert ("!mSetupMan", d:/ssx/code/source/online/setupman.cpp). The methods have no source names.
// func_002642B8 is the per-frame message handler. Size 0x12C.
class cSetupMan {
public:
    static void func_00264030(int channel, bool isHost, bool isRanked); // creates the instance
    static void func_00264098();                                        // destroys it
    cSetupMan(int channel, bool isHost, bool isRanked);
    ~cSetupMan();
    tGameCommPacket* func_00264960();                 // allocates a packet
    void func_00264990(tGameCommPacket* packet);      // frees one
    int func_002649B0(void* data, int size);          // takes the next received packet's data
    void func_00264A58();                             // moves received packets into the read queue
    void func_00264B20();                             // sends the queued packets
    bool func_00264BE8(const void* data, int size);   // sends data, or queues it
    void func_00264CB8(const char* text);             // sends this player's rank (type 0x10)
    void func_00264CF0(int charID);                   // sets player 0's character
    void func_00264D80(int charID, const unsigned char* attributes); // sets the other player's
    void func_00264E50(int type, int charID, int state);             // sends a character message
    void func_00264F88(void* character);
    void func_00265018(void* character);
    void func_00265140();
    void func_00265190(int charID, const unsigned char* attributes);
    void func_00265290(int charID);
    void func_00265398();
    void func_00265458(int row);
    void func_00265568(int row, int value); // a rules row's new setting
    void func_00265688();                   // player 1 confirmed
    void func_00265700();                   // player 1 took it back
    void func_00265768(int event);
    void func_002642B8();
    // The handlers of the other machine's messages (each in its own _Unknown unit for now).
    void func_00269008(int charID, int state);
    void func_002690C8(int charID, int state);
    void func_00269188(int state);
    void func_00269240(int charID, int state, const unsigned char* attributes);
    void func_00269300(int charID, int state);
    void func_002693C0(int state);
    void func_00269478(int row);
    void func_00269538(int row, int value);
    void func_00269608();
    void func_002696F8();
    void func_002697D0(int row);
    void func_00269890(int row);
    void func_00269948(int row, int value);
    void func_00269A18(int row, int value);
    void func_00269AE0(int state);
    void func_00269B90(int state);
    void func_00269C40(int state);
    void func_00269CF0(int state);
    void func_unknownCancel(); // inline; the other machine gave up (types 0xF8 and 0xFA)

    static cSetupMan* mSetupMan;

    /* 0x000 */ int mState;
    /* 0x004 */ tGameCommPacket* mPacketCache; // received but not yet queued
    /* 0x008 */ tGameCommQueue mReadQueue;
    /* 0x090 */ tGameCommQueue mWriteQueue;
    /* 0x118 */ int Unknown118;
    /* 0x11C */ int Unknown11C;
    /* 0x120 */ int mChannel; // cCommSystem channel
    /* 0x124 */ bool mIsHost;
    /* 0x128 */ bool mIsRanked;
};


// Out-of-line copies in inline/setupman_268658 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
// 95%: the field loads land in other registers (see docs/problematic_functions.md).
inline online::Event* tUnknownSetupRowEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupRowEvent(Row, Unknown08);
}

// 95%: the field loads land in other registers (see docs/problematic_functions.md).
inline online::Event* tUnknownSetupSettingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownSetupSettingEvent(Row, Value, Unknown08);
}
#endif

#endif /* ONLINE_SETUPMAN_H */
