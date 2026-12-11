#ifndef UTIL_GAMELINKALLOC_H
#define UTIL_GAMELINKALLOC_H

// Allocator functions of the GAMELINK function table that other units' stubs call (0x002C28C0 on; unnamed).
void* gameLinkAlloc(const char* name, int size, int temporary);
bool gameLinkFree(void* block);

#endif /* UTIL_GAMELINKALLOC_H */
