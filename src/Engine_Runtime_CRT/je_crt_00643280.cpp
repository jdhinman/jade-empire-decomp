// Function: je_crt_00643280
// Address:  0x00643280 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:08.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643280
/*
 * Notes:
 * Purpose: Performs a standard left rotation (_Lrotate) around a node (_Wherenode) in a Dinkumware MSVC .NET 2003 (VC7.1) red-black tree (std::_Tree, used by std::map/std::set), promoting _Wherenode->_Right (_Pnode) into _Wherenode's position while preserving in-order traversal.
 * 
 * Struct Offsets:
 * - CTree (this in ECX): +0x00 comparator/padding (4 bytes), +0x04 TreeNode* _Myhead (sentinel head node whose _Parent points to the tree root).
 * - TreeNode: +0x00 _Left (TreeNode*), +0x04 _Parent (TreeNode*), +0x08 _Right (TreeNode*), +0x0C 8-byte key/value payload, +0x14 _Color (char), +0x15 _Isnil (char sentinel flag; non-zero on the _Myhead nil node).
 * 
 * ABI & Codegen Rationale: Uses __thiscall (this in ECX, _Wherenode at [esp+0x4], callee cleans stack with ret 0x4). Writing _Wherenode->_Right = _Pnode->_Left causes MSVC 2003 to reload _Pnode->_Left from [eax] before checking _Isnil at [esi+0x15] due to potential pointer aliasing between two TreeNode* pointers. After updating _Pnode->_Parent, esi is popped early and the final two assignments (_Pnode->_Left = _Wherenode; _Wherenode->_Parent = _Pnode;) are tail-duplicated across all three root/left-child/right-child branches.
 * 
 * Edge Cases: Relies on _Myhead acting as a valid non-null nil sentinel (_Isnil != 0) so _Pnode->_Left->_Isnil is safe to dereference even when _Pnode has no left child; assumes _Wherenode->_Right is a valid non-nil node.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Key;
    uint32_t _Val;
    char _Color;
    char _Isnil;
};

class CTree {
public:
    void* _Comp;
    TreeNode* _Myhead;
    void sub_00643280(TreeNode* _Wherenode);
};

void CTree::sub_00643280(TreeNode* _Wherenode) {
    TreeNode* _Pnode = _Wherenode->_Right;
    _Wherenode->_Right = _Pnode->_Left;
    if (!_Pnode->_Left->_Isnil) {
        _Pnode->_Left->_Parent = _Wherenode;
    }
    _Pnode->_Parent = _Wherenode->_Parent;
    if (_Wherenode == _Myhead->_Parent) {
        _Myhead->_Parent = _Pnode;
    } else if (_Wherenode == _Wherenode->_Parent->_Left) {
        _Wherenode->_Parent->_Left = _Pnode;
    } else {
        _Wherenode->_Parent->_Right = _Pnode;
    }
    _Pnode->_Left = _Wherenode;
    _Wherenode->_Parent = _Pnode;
}
