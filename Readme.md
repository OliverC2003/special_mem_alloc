# Arena Allocator vs `new`: A BST Allocation Benchmark

A small experiment measuring the real cost of per-object heap allocation,
using an unbalanced binary search tree as the test case.

## The question

When you call `new` for every node in a data structure, how much of your
program's time is actually spent on allocation overhead rather than the
logic you wrote? And how much do you get back by replacing the allocator
with the simplest possible strategy — a bump-pointer arena?

## The setup

Two identical, insert-only BSTs:

- **`bst_naive`** — every node is allocated individually with `new`
- **`bst_arena`** — every node is carved out of a single pre-allocated
  slab using a custom `Arena` allocator (bump-pointer, no individual
  frees, reset-only)

Both trees use the exact same insertion logic and the exact same node
layout (`int data`, two child pointers). The only variable is *how the
memory for each node is obtained*. The arena class itself is intentionally
minimal — `alloc()` and `reset()`, nothing else. No freeing individual
objects, no fragmentation handling, no metadata per allocation.

Each version was benchmarked inserting 10,000 / 100,000 / 1,000,000 /
10,000,000 randomly generated integers, with wall-clock timing via
`std::chrono` and hardware counters via `perf stat` on WSL2 (Ubuntu).

## Results

### Wall-clock time (cumulative across all four insertion runs)

| Version | Total time |
|---|---|
| naive (`new`) | 10.33 s |
| arena | 8.51 s |

**~18% faster** with the arena.

### Hardware counters (`perf stat`, same workload)

| Metric | naive | arena | Difference |
|---|---|---|---|
| Page faults | 86,935 | 65,237 | **25% fewer** |
| Instructions executed | 4.95 B | 3.02 B | **39% fewer** |
| Branch misses (rate) | 10.4% | 14.8% | higher (see note) |

## Interpretation

The instruction count is the most direct evidence: for inserting the exact
same data, the arena version executes 39% fewer instructions overall. That
gap is allocator overhead disappearing — `new` has to search for a free
block and update heap metadata on every single call; the arena just adds
to an offset and returns a pointer. No search, no bookkeeping.

The page fault reduction tells a related but distinct story. The arena
hands out memory sequentially from one contiguous slab, which is far more
favourable to the OS's page mapping than `new`'s less predictable,
scattered allocation pattern.

The wall-clock speedup (18%) is real but smaller than the instruction-count
speedup (39%), because tree traversal itself — walking down an unbalanced,
randomly-ordered BST — is an unavoidable cost that no allocator strategy
removes. As the tree grows, cache-unfriendly pointer chasing during
insertion increasingly dominates, regardless of where the memory for each
node came from.

The branch-miss *rate* is actually higher for the arena version. This isn't
a regression — it's an artefact of the rate being misses as a percentage of
total branches. The arena has far fewer total branches (922M vs 1.31B)
because it skips all the allocator's internal control flow, so the same
roughly-fixed number of inherently-unpredictable tree-traversal branches
becomes a larger slice of a smaller pie.

## What this isn't

This isn't a claim that arenas are "better" than general-purpose
allocators. An arena can't free individual objects — only reset
everything at once — which makes it suitable for a narrow set of access
patterns (parsing, per-frame game allocations, per-request server
handling) where every object's lifetime is tied to some larger batch
rather than managed independently. The moment you need to free a single
object without discarding everything else, you need a real allocator —
which is a different, harder problem (see the
[first-fit](../mem_alloc) and [buddy](../mem_alloc) allocators in this
repo).

## Building and running

```bash
mkdir cmake-build-debug-wsl
cd cmake-build-debug-wsl
cmake ..
make bench
./bench
```

Profiling (Linux/WSL2):

```bash
perf stat ./bench
```

Note: `perf record` was unreliable under WSL2 in this environment
(consistent "Bad address" write errors), so `perf stat` was used instead
for hardware counter data. `valgrind --tool=callgrind` is a more reliable
alternative for instruction-level profiling under WSL2 if a full call
graph is needed.

## Structure

```
include/
  arena.h        — bump-pointer allocator interface
  bst_naive.h     — BST using individual new
  bst_arena.h     — BST using arena-backed allocation
src/
  arena.cpp
  bst_naive.cpp
  bst_arena.cpp
tests/
  bench.cpp      — benchmark driver
```