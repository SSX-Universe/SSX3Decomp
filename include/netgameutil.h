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
// DirtySock's game link (netgamelink); declared here until it has its own header.
void NetGameLinkDestroy(NetGameLinkRefT* ref);
#ifdef __cplusplus
}
#endif

#endif /* NETGAMEUTIL_H */
