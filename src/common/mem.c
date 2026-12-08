#undef MEMCHECK
#include "mem.h"

inline void* mallocz(size_t size) {
    void* ptr = malloc(size);
    if (ptr) memset(ptr, 0, size);
    return ptr;
}

inline code mallocArray(void** ptr, size_t* cap, size_t num, size_t size) {
    if (num <= *cap) return RC_OK;
    void* newPtr = realloc(*ptr, num * size);
    if (!newPtr) return MSG(RC_ENOMEM);
    *ptr = newPtr;
    *cap = num;
    return RC_OK;
}
