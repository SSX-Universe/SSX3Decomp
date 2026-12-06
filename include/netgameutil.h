#ifndef NETGAMEUTIL_H
#define NETGAMEUTIL_H

// DirtySock game-connection library (C).
typedef struct NetGameUtilRefT NetGameUtilRefT;
typedef struct NetGameLinkRefT NetGameLinkRefT;

#ifdef __cplusplus
extern "C" {
#endif
NetGameUtilRefT* NetGameUtilCreate(void);
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address);
void NetGameUtilDestroy(NetGameUtilRefT* ref);
void NetGameUtilReset(NetGameUtilRefT* ref);
// Unnamed (0x3E7120): advertises name under a game kind. DirtySDK's NetGameUtilAdvert has this shape.
void func_003E7120(NetGameUtilRefT* ref, const char* kind, const char* name);
// Unnamed (0x3E7218): the address of the machine advertising name under kind, or 0. DirtySDK's NetGameUtilLocate
// has this shape.
unsigned int func_003E7218(NetGameUtilRefT* ref, const char* kind, const char* name);
// DirtySock's game link (netgamelink); declared here until it has its own header.
void NetGameLinkDestroy(NetGameLinkRefT* ref);
#ifdef __cplusplus
}
#endif

#endif /* NETGAMEUTIL_H */
