#ifndef NETCONN_H
#define NETCONN_H

// DirtySock network connection library (C).
// One saved network configuration. Size 0x100; only its size is used by decompiled code.
typedef struct NetConfigRecT {
    /* 0x000 */ int iIdent;
    /* 0x004 */ char strDev[62];
    /* 0x042 */ char strIsp[62];
    /* 0x080 */ char strLoad[127];
    /* 0x0FF */ unsigned char uFlags;
} NetConfigRecT;

#ifdef __cplusplus
extern "C" {
#endif
// Names placed by the PSP's calls in cCommSystem::update. NetConnStatus reads the item named by a
// four-character code.
int NetConnStatus(int kind, int data, void* buf);
int NetConnConnect(const NetConfigRecT* config, const char* param);
int NetConnDisconnect(void);
// Runs the idle callbacks (and, once started, the rpc layer at most every 5 ms).
void NetConnIdle(void);
// Lists the network settings saved on a device ("mc0:"), up to size records; returns how many (Burnout 3 name).
int NetConnQuery(const char* device, NetConfigRecT* list, int size);
// Names from the Burnout 3 symbols (libdirtysock.a netconn.o): same function order as ours.
// cCommSystem's constructor calls it with "www.ea.com".
int NetConnStartup(const char* params);
int NetConnShutdown(void);
// The MAC address as a string; DNASMan copies it into the DNAS parameters.
char* NetConnMAC(void);
// Waits ms milliseconds (5 when ms is 0).
void NetConnSleep(int ms);
// Set once NetConnStartup has run (dirtysock/netconnps2).
extern int _NetConn_bStarted;
#ifdef __cplusplus
}
#endif

#endif /* NETCONN_H */
