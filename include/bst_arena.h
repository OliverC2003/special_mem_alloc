#pragma once
#include "arena.h"

struct NodeArena {
    int data;
    NodeArena* left;
    NodeArena* right;
};

NodeArena* insert_arena(NodeArena* root, int value, Arena& arena);