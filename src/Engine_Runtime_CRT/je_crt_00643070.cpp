// Function: je_crt_00643070
// Address:  0x00643070 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:14.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643070
/*
 * Notes:
 * Purpose: MSVC .NET 2003 (cl.exe 13.10.3077) std::_Tree::_Lrotate(_Nodeptr _Wherenode) red-black tree left-rotation method in Engine_Runtime_CRT.cpp (called by je_crt_00643e40 and je_crt_006443e0). Promotes _Pnode = _Wherenode->_Right into _Wherenode's slot while rotating _Wherenode down as _Pnode->_Left.
 * Struct Offsets: TreeNode has _Left (+0x00), _Parent (+0x04), _Right (+0x08), 20-byte _Myval payload (+0x0c..+0x1f), _Color (+0x20), and _Isnil (+0x21). RedBlackTree has a 4-byte _Comp/header (+0x00) and _Myhead (+0x04), where _Myhead->_Parent stores the root node.
 * ABI & Codegen: __thiscall member function (this in ECX, _Wherenode at [esp+0x4], ret 0x4). Under /O2 /Ob2, assigning _Wherenode->_Right = _Pnode->_Left forces a reload of _Pnode->_Left before checking _Isnil (+0x21) due to TreeNode* pointer aliasing, and pop esi is scheduled immediately prior to the root-check jne.
 * Edge Cases: Skips updating _Parent on _Pnode->_Left when _Isnil != 0 so the shared sentinel node's parent pointer is preserved; updates _Myhead->_Parent if rotating the root, otherwise patches the parent's _Left or _Right link.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Myval[5];
    char _Color;
    char _Isnil;
};

struct RedBlackTree {
    uint32_t _Comp;
    TreeNode* _Myhead;

    void sub_00643070(TreeNode* _Wherenode);
};

void RedBlackTree::sub_00643070(TreeNode* _Wherenode) {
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
