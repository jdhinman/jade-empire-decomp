// Function: je_crt_00643020
// Address:  0x00643020 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:12.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643020
/*
 * Notes:
 * Purpose: Performs a standard red-black tree left rotation (MSVC .NET 2003 std::_Tree::_Lrotate) around _Wherenode, promoting its right child _Pnode into _Wherenode's position while preserving in-order linkage and parent pointers. Struct offsets: RBTree (this in ECX) places a 4-byte comparator/allocator field at +0x00 and the sentinel header pointer _Myhead at +0x04 (where _Myhead->_Parent at +0x04 stores the tree root). TreeNode places _Left at +0x00, _Parent at +0x04, _Right at +0x08, a 12-byte payload at +0x0C..+0x17, _Color at +0x18, and _Isnil at +0x19. ABI/codegen rationale: __thiscall member function taking one TreeNode* stack argument cleaned via ret 0x4. Under /O2 /Oy, cl.exe keeps _Pnode in EAX and _Wherenode in EDX, reloads _Pnode->_Left across the write to _Wherenode->_Right due to aliasing, reuses ECX for _Myhead once this is dead, pops ESI before branching, and tail-duplicates the final two pointer updates and ret 0x4 across all three parent-relinking branches. Edge cases: avoids overwriting _Parent on sentinel nil nodes by guarding on !_Pnode->_Left->_Isnil, and handles root, left-child, and right-child cases.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Val[3];
    uint8_t _Color;
    uint8_t _Isnil;
};

struct RBTree {
    void* _Comp;
    TreeNode* _Myhead;

    void sub_00643020(TreeNode* _Wherenode);
};

void RBTree::sub_00643020(TreeNode* _Wherenode) {
    TreeNode* _Pnode = _Wherenode->_Right;
    _Wherenode->_Right = _Pnode->_Left;

    if (!_Pnode->_Left->_Isnil)
        _Pnode->_Left->_Parent = _Wherenode;
    _Pnode->_Parent = _Wherenode->_Parent;

    if (_Wherenode == _Myhead->_Parent)
        _Myhead->_Parent = _Pnode;
    else if (_Wherenode == _Wherenode->_Parent->_Left)
        _Wherenode->_Parent->_Left = _Pnode;
    else
        _Wherenode->_Parent->_Right = _Pnode;

    _Pnode->_Left = _Wherenode;
    _Wherenode->_Parent = _Pnode;
}
