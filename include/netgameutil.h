#ifndef NETGAMEUTIL_H
#define NETGAMEUTIL_H

// DirtySock game-connection library (C).
typedef struct NetGameUtilRefT NetGameUtilRefT;
typedef struct NetGameLinkRefT NetGameLinkRefT;

// The link status NetGameLinkStatus returns. Only the fields cDSockChannel reads are named, after DirtySDK's
// NetGameLinkStatT (offsets from the PS2 asm).
typedef struct NetGameLinkStatT {
    /* 0x00 */ unsigned int tick;     // the current time
    /* 0x04 */ int unk04[2];
    /* 0x0C */ unsigned int late;     // the latency in milliseconds
    /* 0x10 */ int unk10[4];
    /* 0x20 */ unsigned int rcvdlast; // when the last packet arrived
    /* 0x24 */ char unk24[0x21];
    /* 0x45 */ unsigned char isconn;  // nonzero while the link is connected
} NetGameLinkStatT;

#ifdef __cplusplus
extern "C" {
#endif
NetGameUtilRefT* NetGameUtilCreate(void);
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address);
void NetGameUtilDestroy(NetGameUtilRefT* ref);
void NetGameUtilReset(NetGameUtilRefT* ref);
// The comm ref of the finished connection, or 0 while it is still being made ('gmut' 'comp').
void* NetGameUtilComplete(NetGameUtilRefT* ref);
// Unnamed (0x3E7120): advertises name under a game kind. DirtySDK's NetGameUtilAdvert has this shape.
void NetGameUtilAdvert(NetGameUtilRefT* ref, const char* kind, const char* name);
// Unnamed (0x3E7218): the address of the machine advertising name under kind, or 0. DirtySDK's NetGameUtilLocate
// has this shape.
unsigned int NetGameUtilLocate(NetGameUtilRefT* ref, const char* kind, const char* name);
// DirtySock's game link (netgamelink); declared here until it has its own header.
NetGameLinkRefT* NetGameLinkCreate(void* comm, int owner, int bufLen); // 'gmlk' 'crea'
void NetGameLinkDestroy(NetGameLinkRefT* ref);
NetGameLinkStatT* NetGameLinkStatus(NetGameLinkRefT* ref);
#ifdef __cplusplus
}
#endif

#endif /* NETGAMEUTIL_H */
