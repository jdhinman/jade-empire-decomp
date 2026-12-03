// Function: je_crt_00642d90
// Address:  0x00642d90 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:49.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642d90
/*
 * Notes:
 * Implements the MSVC .NET 2003 (Dinkumware STL) red-black tree iterator decrement helper std::_Tree::const_iterator::_Dec(), used when stepping backward through an ordered associative container (caller je_render_006450a0).
 * 
 * Struct layout (TreeNode):
 * - 0x00: left (TreeNode*) - left child pointer (or head sentinel's leftmost node)
 * - 0x04: parent (TreeNode*) - parent pointer (or root node on the head sentinel)
 * - 0x08: right (TreeNode*) - right child pointer (or head sentinel's rightmost node)
 * - 0x0C..0x1F: payload[0x14] - 20-byte node value (_Myval)
 * - 0x20: color (uint8_t) - red-black color flag
 * - 0x21: isNil (uint8_t) - sentinel flag (1 for the head/nil node, 0 for valid value nodes)
 * 
 * ABI & codegen:
 * - __thiscall member method on TreeIterator (this passed in ECX, zero stack arguments, void return so EAX is not reloaded with this).
 * - Inlining maxNode(ptr->left) with /Ob2 reproduces the exact EDX/EAX register allocation and pre-checked loop structure.
 * 
 * Edge cases:
 * - Decrementing end() (where ptr->isNil != 0) wraps directly to ptr->right, which holds the tree's rightmost (maximum) node.
 * - If ptr->left is non-nil, the function walks down right pointers until reaching a nil sentinel.
 * - Otherwise it climbs parent pointers while ptr == parent->left and !parent->isNil; decrementing begin() halts at the head sentinel (parent->isNil != 0) without overwriting ptr.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t payload[0x14];
    uint8_t color;
    uint8_t isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    static TreeNode* maxNode(TreeNode* node) {
        while (!node->right->isNil) {
            node = node->right;
        }
        return node;
    }

    void sub_00642d90();
};

void TreeIterator::sub_00642d90() {
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        ptr = maxNode(ptr->left);
    } else {
        TreeNode* parent;
        while (!(parent = ptr->parent)->isNil && ptr == parent->left) {
            ptr = parent;
        }
        if (!parent->isNil) {
            ptr = parent;
        }
    }
}
