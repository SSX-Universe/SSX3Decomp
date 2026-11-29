#ifndef NETGAMEUTIL_H
#define NETGAMEUTIL_H

// DirtySock game-connection library (C).
struct NetGameUtilRefT;
struct NetGameLinkRefT;

extern "C" {
NetGameUtilRefT* NetGameUtilCreate();
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address);
void NetGameUtilDestroy(NetGameUtilRefT* ref);
// DirtySock's game link (netgamelink); declared here until it has its own header.
void NetGameLinkDestroy(NetGameLinkRefT* ref);
}

#endif /* NETGAMEUTIL_H */
