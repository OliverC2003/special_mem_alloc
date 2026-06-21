#include "arena.h"
#include "bst_naive.h"
#include "bst_arena.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

using Clock = std::chrono::high_resolution_clock;

static long elapsed_ms(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
}

void bench_naive(int n) {
    NodeNaive* root = nullptr;

    auto t0 = Clock::now();
    for (int i = 0; i < n; i++)
        root = insert_naive(root, rand());
    auto t1 = Clock::now();

    printf("  naive (new)   n=%-8d time=%6ld ms\n", n, elapsed_ms(t0, t1));
}

void bench_arena(int n) {
    Arena arena(n * sizeof(NodeArena) + 1024);
    NodeArena* root = nullptr;

    auto t0 = Clock::now();
    for (int i = 0; i < n; i++)
        root = insert_arena(root, rand(), arena);
    auto t1 = Clock::now();

    printf("  arena         n=%-8d time=%6ld ms\n", n, elapsed_ms(t0, t1));
}

int main() {
    printf("════════════════════════════════════════\n");
    printf("  BST Allocation Benchmark\n");
    printf("════════════════════════════════════════\n\n");

    for (int n : {10000, 100000, 1000000, 10000000}) {
        // bench_naive(n);
        bench_arena(n);
        printf("\n");
        printf("Process finished");
    }

    return 0;
}