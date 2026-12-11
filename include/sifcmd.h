#ifndef SIFCMD_H
#define SIFCMD_H

// Sony's EE SIF command functions (sifcmd.h, C). Only what decompiled code calls is declared.

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*sceSifCmdHandler)(void* packet, void* data);
// Gives the SIF command layer its handler table (count entries).
void* sceSifSetCmdBuffer(void* buffer, int count);
// Installs the handler for a command number; data is passed to it.
void sceSifAddCmdHandler(unsigned int command, sceSifCmdHandler handler, void* data);

// Sends a SIF command packet to the IOP (the i-variant from an interrupt handler).
unsigned int sceSifSendCmd(unsigned int command, void* packet, int packetSize, void* srcAddr, void* destAddr, int size);
unsigned int isceSifSendCmd(unsigned int command, void* packet, int packetSize, void* srcAddr, void* destAddr, int size);

// Shuts the SIF command layer down.
void sceSifExitCmd(void);

#ifdef __cplusplus
}
#endif

#endif /* SIFCMD_H */
