
#include "mempool.h"
#include <stdlib.h>

/*
    This struct exists ONLY when a block is free.

    When a block is allocated, the memory is handed
    directly to the user and treated as raw bytes.

    This is a classic allocator trick:
    - Free block → contains metadata
    - Used block → contains user data
*/
typedef struct FreeBlock {
    struct FreeBlock* next;  // Pointer to next free block
} FreeBlock;

/*
    MemoryPool holds ALL allocator state.
*/
struct MemoryPool {
    size_t block_size;       // Size of each block
    size_t num_blocks;       // Total number of blocks
    void* memory;            // Pointer to raw memory region



/*
    “Free” does NOT mean “zeroed” or “empty.”
    It just means “not currently owned by the program.”

    Head of singly-linked free list
*/
    FreeBlock* free_list;    
};

MemoryPool* pool_create(size_t block_size, size_t num_blocks) {
    /*
        Allocate the MemoryPool structure itself.
        This is small metadata, NOT part of the pool memory.
    */
    MemoryPool* pool = malloc(sizeof(MemoryPool));
    if (!pool)
        return NULL;

    /*
        Each free block must be able to store a FreeBlock struct,
        which contains a pointer.

        If block_size is smaller than a pointer,
        we silently bump it up.

        This prevents memory corruption later.
    */
    if (block_size < sizeof(FreeBlock))
        block_size = sizeof(FreeBlock);

    pool->block_size = block_size;
    pool->num_blocks = num_blocks;

    /*
        Allocate ONE big contiguous memory region.

        Layout in memory:
        [ block ][ block ][ block ] ... [ block ]
    */
    pool->memory = malloc(block_size * num_blocks);
    if (!pool->memory) {
        free(pool);
        return NULL;
    }

    /*
        Initialize the free list.

        We will walk through the big memory region
        and turn each block into a FreeBlock node.
    */
    pool->free_list = NULL;

    /*
        We use char* for pointer arithmetic,
        because pointer math on void* is illegal in C.
    */
    char* block = (char*)pool->memory;

    for (size_t i = 0; i < num_blocks; i++) {
        /*
            Calculate address of the i-th byte,
            where block is an address point.

            Interpret the bytes at this address as a FreeBlock. (A typical init of a struct)
        */
        FreeBlock* fb = (FreeBlock*)(block + i * block_size);
        
        /*
            Push this block onto the front of the free list.
            This is LIFO (stack-style).
        */
        fb->next = pool->free_list;
        pool->free_list = fb;
    }

    return pool;
}

// free_list is just the most recent empty block
void* pool_alloc(MemoryPool* pool){
    if (!pool || !pool->free_list)
        return NULL;

    /*
        Take the first free block from the list.
    */
    FreeBlock* block = pool->free_list;

    /*
        Advance free_list to the next available block.
    */
    pool->free_list = block->next;

    /*
        Return the block as raw memory.
        The caller sees NONE of the allocator metadata.
    */
    return (void*)block;
}

/*  No safety checks, for learning 
    Double free → free list corruption
    Invalid pointer → undefined behavior
*/
void* pool_free(MemoryPool* pool, void* ptr) {
    if (!pool || ! ptr)
        return;

    FreeBlock* block = (FreeBlock*)ptr;

    /*
        Push the block back onto the free list.
    */
    block->next = pool->free_list;
    pool->free_list = block;
}

void pool_destroy(MemoryPool* pool) {
    if (!pool)
        return;

    free(pool->memory);

    free(pool);
}