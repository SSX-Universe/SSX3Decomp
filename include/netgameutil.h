#ifndef NETGAMEUTIL_H
#define NETGAMEUTIL_H

// DirtySock game-connection library (C).
struct NetGameUtilRefT;

extern "C" {
NetGameUtilRefT* NetGameUtilCreate();
int NetGameUtilConnect(NetGameUtilRefT* ref, int flags, const char* address);
}

#endif /* NETGAMEUTIL_H */
