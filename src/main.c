#include "mempool/mempool.h"
#include <stdio.h>
#include <string.h>

int main() {
    /*
        Create a pool:
        - block size: 32 bytes
        - total blocks: 10
    */
    MemoryPool* pool = pool_create(32, 10);
    if (!pool) {
        printf("Pool creation failed\n");
        return 1;
    }

    // free two blocks
    void* a = pool_alloc(pool);
    void* b = pool_alloc(pool);

    /*
        Use the blocks like normal memory.
        The allocator does NOT care what you store.
    */
    strcpy((char*)a, "Hello");
    strcpy((char*)b, "Memory Pool");

    printf("A: %s\n", (char*)a);
    printf("B: %s\n", (char*)b);

    /*
        pool the blocks
    */
    pool_free(pool, a);
    pool_free(pool, b);

    pool_destroy(pool);
    return 0;
}

