#ifndef NETCONN_H
#define NETCONN_H

// DirtySock network connection library (C).
extern "C" {
int NetConnDisconnect();
// Called by cCommSystem's constructor with "www.ea.com" (the PSP calls NetConnStartup there).
int func_003F3B18(const char* params);
}

#endif /* NETCONN_H */
