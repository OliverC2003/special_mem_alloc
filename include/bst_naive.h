#pragma once

struct NodeNaive {
    int data;
    NodeNaive* left;
    NodeNaive* right;
};

NodeNaive* insert_naive(NodeNaive* root, int value);