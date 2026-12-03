#ifndef NETCONN_H
#define NETCONN_H

// DirtySock network connection library (C).
// One saved network configuration. Size 0x100; only its size is used by decompiled code.
struct NetConfigRecT {
    char Unknown00[0x100];
};

extern "C" {
// Names placed by the PSP's calls in cCommSystem::update. NetConnStatus reads the item named by a
// four-character code.
int NetConnStatus(int kind, int data, void* buf);
int NetConnConnect(const NetConfigRecT* config, int param);
int NetConnDisconnect();
int NetConnIdle();
// Lists the network settings saved on a device ("mc0:"), up to size records; returns how many (Burnout 3 name).
int NetConnQuery(const char* device, NetConfigRecT* list, int size);
// Called by cCommSystem's constructor with "www.ea.com" (the PSP calls NetConnStartup there).
int func_003F3B18(const char* params);
}

#endif /* NETCONN_H */
