#include "bst_naive.h"

NodeNaive* insert_naive(NodeNaive* root, int value) {
    auto* new_node = new NodeNaive;
    new_node->data = value;
    new_node->left = nullptr;
    new_node->right = nullptr;
    if (root == nullptr) {
        return new_node;
    }

    NodeNaive* cur_node = root;
    // Find where to insert
    while (true) {
        auto& cur_val = cur_node->data;

        if (value <= cur_val) {
            // if no left node append
            if (!cur_node->left) {
                cur_node->left = new_node;
                return root;
            }
            // Otherwise we set cur to left
            else {
                cur_node = cur_node->left;
            }
        }
        else {
            if (!cur_node->right) {
                cur_node->right = new_node;
                return root;
            }
            else {
                 cur_node = cur_node->right;
            }
        }
    }
}