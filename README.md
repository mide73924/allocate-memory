# Memory Pool Allocator in C

This project implements a **basic fixed-size memory pool allocator** in C.
Instead of repeatedly calling `malloc` and `free`, we manage a **pre-allocated block of memory**, split into chunks, and track free chunks with a **linked list**.

- Manual memory management
- Free lists
- Fragmentation basics
- How allocators work under the hood

## Build

mkdir -p build

gcc -Wall -Wextra -g -I include src/main.c src/mempool.c -o build/main

gcc -Wall -Wextra -g -fsanitize=address -I include tests/test_vector.c src/mempool.c -o build/test_vector
