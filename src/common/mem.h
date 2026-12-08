#ifndef BASE_MEM_H
#define BASE_MEM_H

// Included for simplicity
#include <stdlib.h>

#include "error.h"
#include "math.h"

// Malloc zeroed
void* mallocz(size_t size);

// General purpose malloc / realloc for arrays
// Allocating memory to satisfy num * size
NODISCARD code mallocArray(void** ptr, size_t* cap, size_t num, size_t size);

#define MALLOC_ARRAY(ptr, cap, num) mallocArray((void**)(ptr), (cap), nextPow2(num), sizeof(**(ptr)))

#endif
