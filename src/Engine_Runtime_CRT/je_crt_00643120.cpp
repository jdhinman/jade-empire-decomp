// Function: je_crt_00643120
// Address:  0x00643120 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:14.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643120
/*
 * Notes:
 * Purpose: Allocates and initializes a 0x24-byte (36-byte) red-black tree node (matching MSVC STL _Tree::_Buynode semantics in Engine_Runtime_CRT.cpp, called by je_crt_00643e40) for a container whose element payload is 20 bytes.
 * 
 * Struct Layout & Offsets:
 * - +0x00 (4B): TreeNode* left
 * - +0x04 (4B): TreeNode* parent
 * - +0x08 (4B): TreeNode* right
 * - +0x0C..+0x1F (20B): TreeVal val (5 dwords copied inline via esi/ecx through lea edx, [eax+0xc])
 * - +0x20 (1B): char color (initialized from 5th stack arg)
 * - +0x21 (1B): char isnil (initialized to 0)
 * - +0x22..+0x23 (2B): struct tail alignment padding to 0x24 bytes.
 * 
 * ABI & Codegen Rationale: Non-static member function uses __thiscall (5 stack args, callee cleans 0x14 bytes via ret 0x14; unused ECX this pointer is immediately overwritten). Uses malloc(sizeof(TreeNode)) (je_crt_006b45b7) with a null check (test eax, eax; je) instead of throwing operator new, and passes val by const reference so MSVC emits the 5-dword inline struct copy.
 * 
 * Edge Cases: If malloc returns NULL under low memory, initialization is skipped and NULL is returned safely without touching val or caller state.
 */

#include "je_common.h"
#include <stdlib.h>

struct TreeVal {
    uint32_t d[5];
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    TreeVal val;
    char color;
    char isnil;
};

class Tree {
public:
    TreeNode* sub_00643120(TreeNode* left, TreeNode* parent, TreeNode* right, const TreeVal& val, char color);
};

TreeNode* Tree::sub_00643120(TreeNode* left, TreeNode* parent, TreeNode* right, const TreeVal& val, char color) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node) {
        node->left = left;
        node->parent = parent;
        node->right = right;
        node->val = val;
        node->color = color;
        node->isnil = 0;
    }
    return node;
}
