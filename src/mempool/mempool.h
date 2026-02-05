#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <stddef.h>

typedef struct MemoryPool MemoryPool;

MemoryPool* pool_create(size_t block_size, size_t num_blocks);

void* pool_alloc(MemoryPool* pool);

void* pool_free(MemoryPool* pool, void* ptr);

void pool_destroy(MemoryPool* pool);

#endif
