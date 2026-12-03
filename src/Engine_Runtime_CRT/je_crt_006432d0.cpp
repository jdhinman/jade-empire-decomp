// Function: je_crt_006432d0
// Address:  0x006432d0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:34.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006432d0
/*
 * Notes:
 * Purpose: Implements the red-black tree right-rotation helper (MSVC .NET 2003 Dinkumware std::_Tree::_Rrotate) for ordered associative containers in Engine_Runtime_CRT.cpp. It promotes node->left (leftChild) into node's tree slot and transfers leftChild->right to node->left.
 * 
 * Struct Offsets: RBTree stores a 4-byte leading member at +0x0 (allocator/comparator padding) and the sentinel head pointer (head / _Myhead) at +0x4, where head->parent (+0x4) points to the tree root. RBNode lays out left at +0x0, parent at +0x4, right at +0x8, 9 bytes of node payload/color across +0xC..+0x14, and the sentinel flag isnil at +0x15.
 * 
 * ABI & Codegen Rationale: Compiled as a __thiscall member function (this in ecx, node on [esp+0x4], callee cleanup ret 0x4). After writing leftChild->right into node->left, MSVC 13.10.3077 reloads [eax+0x8] due to potential pointer aliasing before testing byte [esi+0x15]. Hoisting pop esi before the root/right/left branch allows /O2 tail duplication of the final epilogue (leftChild->right = node; node->parent = leftChild; ret 0x4) across all three control-flow paths.
 * 
 * Edge Cases: Skips updating parent on the nil sentinel when leftChild->right->isnil is non-zero, and updates head->parent directly when rotating the root node.
 */

#include "je_common.h"

struct RBNode {
    RBNode* left;
    RBNode* parent;
    RBNode* right;
    uint8_t pad[9];
    uint8_t isnil;
};

struct RBTree {
    uint32_t pad0;
    RBNode* head;

    void sub_006432d0(RBNode* node);
};

void RBTree::sub_006432d0(RBNode* node) {
    RBNode* leftChild = node->left;
    node->left = leftChild->right;

    if (!leftChild->right->isnil) {
        leftChild->right->parent = node;
    }
    leftChild->parent = node->parent;

    if (node == head->parent) {
        head->parent = leftChild;
    } else if (node == node->parent->right) {
        node->parent->right = leftChild;
    } else {
        node->parent->left = leftChild;
    }

    leftChild->right = node;
    node->parent = leftChild;
}
