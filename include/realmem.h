#ifndef REALMEM_H
#define REALMEM_H

// Memory helpers from EA's RealCore library (C code, so unmangled names).
extern "C" {
void MEM_clear(void* dest, int count);
int MEM_free(void* ptr);
void MEM_fill(void* dest, unsigned int val, int count);
void MEM_move(void* d, const void* s, int c);
void MEM_copy(void* dest, const void* source, int count);
}

#endif /* REALMEM_H */
