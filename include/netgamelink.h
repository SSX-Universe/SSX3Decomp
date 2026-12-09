#ifndef NETGAMELINK_H
#define NETGAMELINK_H

// Declared before dirtysock.h, whose prototypes take it.
typedef struct NetGameLinkRefT NetGameLinkRefT;


// DirtySock's game link: a ref kept on the EE that talks to the IOP side through rpc calls. Fields named from use.
typedef struct NetGameLinkStatusT {
    int data[0x54];
} NetGameLinkStatusT;

typedef struct NetGamePacketHeadT {
    short len;  // the whole packet, header included, rounded up to 4
    char kind;
    unsigned char size; // the payload
} NetGamePacketHeadT;

typedef struct NetGamePacketT {
    NetGamePacketHeadT head;
} NetGamePacketT;

struct NetGameLinkRefT {
    int handle;                  // 0x0 the IOP side's ref
    int statusBusy;              // 0x4 1 while a status call is out, -1 to force a synchronous one
    NetGameLinkStatusT status;   // 0x8
    NetGameLinkStatusT* statusBuf; // 0x158 where the IOP writes the status
    int recvId;                  // 0x15C
    int recvPos;                 // 0x160
    int recvLen;                 // 0x164 -1 while waiting for a buffer
    int unk168;                  // 0x168
    char* recvBuf;               // 0x16C
    unsigned int recvTime;       // 0x170
    int sendSize;                // 0x174
    int sendPos;                 // 0x178
    int* sendAck;                // 0x17C how far the IOP has sent
};

// The uncached alias of an EE address, for buffers the IOP writes.
#define UNCACHED(p) ((void*)(((unsigned int)(p) & 0x0FFFFFFF) | 0x20000000))

#endif /* NETGAMELINK_H */
