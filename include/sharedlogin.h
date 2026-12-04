#ifndef SHAREDLOGIN_H
#define SHAREDLOGIN_H

// EA SharedLogin (libSharedLogin.a): saves and loads the shared online account (name and password) on the
// memory card through TagFile and SharedFileIO. Names come from Burnout 3's PS2 symbols.

#ifdef __cplusplus
extern "C" {
#endif

int SLoginInit(const void* config);
int SLoginShutdown(void);
int SLoginLoadStart(void* work);
int SLoginCreateStart(const void* config, void* work);
int SLoginSaveStart(void* work);
int SLoginDeleteStart(void);
int SLoginProcess(int* status); // polls the request; writes its status

// Memory callbacks the game supplies (online/sharedloginman); TagFile, Checksum and the other EA save
// libraries call them directly.
void* TibExtMemAlloc(void* context, int size, int alignment);
void TibExtMemFree(void* context, char* memory, int size, int alignment);

#ifdef __cplusplus
}
#endif

#endif
