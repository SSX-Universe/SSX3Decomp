#ifndef ONLINE_SETUPMAN_H
#define ONLINE_SETUPMAN_H

#pragma interface

#include "common.h"
#include "network/gamecomm.h"
#include "online/event.h"

// A 0x14-byte message the two machines exchange while they set a race up (no source name).
struct tSetupMsg {
    tSetupMsg() {}
    tSetupMsg(int type, unsigned int value1, unsigned int value2) : Type(type), Unknown04(value1), Unknown08(value2) {}

    /* 0x00 */ int Type;
    /* 0x04 */ unsigned int Unknown04;
    /* 0x08 */ unsigned int Unknown08;
    /* 0x0C */ unsigned char Attributes[7]; // the sending player's character attributes (type 0-3)
};

// The events cSetupMan posts that carry data (no source names; vtables 0x00481150, 0x00481130, 0x004813E0 and
// 0x004813C0, allocation tag "cSetupMan_Update").
struct tSetupRowEvent : public online::Event { // type 0xFB, size 0x10
    // Unknown08 first: clone() reads it before Row, as retail's argument order gives.
    tSetupRowEvent(int value08, int row) : online::Event(0xFB), Unknown08(value08), Row(row) {}
    virtual ~tSetupRowEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Row;
};

struct tSetupSettingEvent : public online::Event { // type 0xFC, size 0x14
    tSetupSettingEvent(int value08, int row, int value)
        : online::Event(0xFC), Unknown08(value08), Row(row), Value(value) {}
    virtual ~tSetupSettingEvent() {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Row;
    /* 0x10 */ int Value;
};

struct tSetupReadyEvent : public online::Event { // type 0xFD, size 0xC
    tSetupReadyEvent(int value08) : online::Event(0xFD), Unknown08(value08) {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
};

struct tSetupUnreadyEvent : public online::Event { // type 0xFE, size 0xC
    tSetupUnreadyEvent(int value08) : online::Event(0xFE), Unknown08(value08) {}
    virtual online::Event* clone() const;

    /* 0x08 */ int Unknown08;
};

// The online race setup manager: the two machines of a challenge pick their characters and the rules. The class
// name is its allocation tag ("cSetupMan"); the file and the instance's name are from the July 17 prototype's
// assert ("!mSetupMan", d:/ssx/code/source/online/setupman.cpp). The methods have no source names.
// update is the per-frame message handler. Size 0x12C.
class cSetupMan {
public:
    static void construct(int channel, bool isHost, bool isRanked); // creates the instance
    static void destroy();                                        // destroys it
    cSetupMan(int channel, bool isHost, bool isRanked);
    ~cSetupMan();
    tGameCommPacket* allocPacket();                 // allocates a packet
    void freePacket(tGameCommPacket* packet);      // frees one
    int readMessage(void* data, int size);          // takes the next received packet's data
    void receivePackets();                             // moves received packets into the read queue
    void sendPackets();                             // sends the queued packets
    bool sendMessage(const void* data, int size);   // sends data, or queues it
    void sendRank(const char* text);             // sends this player's rank (type 0x10)
    void setMyCharacter(int charID);                   // sets player 0's character
    void setOpponentCharacter(int charID, const unsigned char* attributes); // sets the other player's
    void sendCharacter(int type, int charID, int state);             // sends a character message
    void selectCharacter(void* character); // descriptive name
    void confirmCharacter(void* character); // descriptive name
    void cancelCharacter(); // descriptive name
    void opponentSelected(int charID, const unsigned char* attributes); // descriptive name
    void opponentConfirmed(int charID); // descriptive name
    void opponentCancelled(); // descriptive name
    void selectRow(int row); // descriptive name
    void setSetting(int row, int value); // a rules row's new setting
    void sendReady();                   // player 1 confirmed
    void sendUnready();                   // player 1 took it back
    void abort(int event); // descriptive name
    void update(); // descriptive name
    // The handlers of the other machine's messages (each in its own _Unknown unit for now).
    void selectAcknowledged(int charID, int state); // descriptive name
    void confirmAcknowledged(int charID, int state); // descriptive name
    void cancelAcknowledged(int state); // descriptive name
    void hostSelected(int charID, int state, const unsigned char* attributes); // descriptive name
    void hostConfirmed(int charID, int state); // descriptive name
    void hostCancelled(int state); // descriptive name
    void clientRowSelected(int row); // descriptive name
    void clientSettingChanged(int row, int value); // descriptive name
    void clientReady(); // descriptive name
    void clientUnready(); // descriptive name
    void hostRowSelected(int row); // descriptive name
    void rowAcknowledged(int row); // descriptive name
    void hostSettingChanged(int row, int value); // descriptive name
    void settingAcknowledged(int row, int value); // descriptive name
    void hostReady(int state); // descriptive name
    void readyAcknowledged(int state); // descriptive name
    void hostUnready(int state); // descriptive name
    void unreadyAcknowledged(int state); // descriptive name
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


// Out-of-line copies in inline/setupman_268658 (row, setting) and inline/setupman_269008 (ready, unready).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
inline online::Event* tSetupRowEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupRowEvent(Unknown08, Row);
}

inline online::Event* tSetupSettingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupSettingEvent(Unknown08, Row, Value);
}

inline online::Event* tSetupReadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupReadyEvent(Unknown08);
}

inline online::Event* tSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupUnreadyEvent(Unknown08);
}
#endif

#endif /* ONLINE_SETUPMAN_H */
