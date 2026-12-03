// Function: je_crt_006431d0
// Address:  0x006431d0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:08.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006431d0
/*
 * Notes:
 * Purpose: Performs a standard red-black tree left rotation (`std::_Tree::_Lrotate`) around `node` in an MSVC .NET 2003 (Dinkumware) STL map/set container, promoting `node->right` (`rightChild`) into `node`'s position while preserving in-order traversal order. Struct offsets: `RBTree` stores its allocator/base field at `+0x00` and sentinel head pointer `m_head` at `+0x04`. `RBTreeNode` has `left` at `+0x00`, `parent` at `+0x04`, `right` at `+0x08`, 16 bytes of payload (`0x0c..0x1b`), `color` at `+0x1c`, and sentinel flag `isNil` at `+0x1d` (`m_head->parent` points to the tree root). ABI & codegen: `__thiscall` receives `this` in `ECX` and `node` at `[esp+0x4]`, cleaning 4 bytes via `ret 0x4`. Writing `node->right = rightChild->left` forces MSVC's alias analysis to reload `rightChild->left` before testing `isNil`, and the three-way parent update (`root`, `parent->left`, `parent->right`) duplicates the final two link assignments (`rightChild->left = node; node->parent = rightChild;`) across all three branches. Edge cases: Only updates `rightChild->left->parent` when `rightChild->left` is not the shared nil sentinel (`isNil == 0`); assumes `node` and `node->right` are non-nil tree nodes as maintained by RB-tree insertion/erasure rebalancing.
 */

#include "je_common.h"

struct RBTreeNode {
    RBTreeNode* left;
    RBTreeNode* parent;
    RBTreeNode* right;
    uint32_t data[4];
    uint8_t color;
    uint8_t isNil;
};

class RBTree {
public:
    uint32_t m_allocator;
    RBTreeNode* m_head;

    void sub_006431d0(RBTreeNode* node);
};

void RBTree::sub_006431d0(RBTreeNode* node) {
    RBTreeNode* rightChild = node->right;
    node->right = rightChild->left;

    if (!rightChild->left->isNil) {
        rightChild->left->parent = node;
    }
    rightChild->parent = node->parent;

    if (node == m_head->parent) {
        m_head->parent = rightChild;
    } else if (node == node->parent->left) {
        node->parent->left = rightChild;
    } else {
        node->parent->right = rightChild;
    }

    rightChild->left = node;
    node->parent = rightChild;
}
