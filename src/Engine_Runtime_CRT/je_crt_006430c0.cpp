// Function: je_crt_006430c0
// Address:  0x006430c0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:41:59.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006430c0
/*
 * Notes:
 * Purpose: MSVC .NET 2003 (VC7.1) Dinkumware std::_Tree::_Rrotate(TreeNode* _Wherenode), performing a right rotation around _Wherenode during red-black tree rebalancing (called from insert/erase fixup routines je_crt_00643e40 and je_crt_006443e0). Struct offsets: RBTree stores its sentinel header pointer _Myhead at this+0x04 (preceded by a 4-byte comparator/traits field at this+0x00). TreeNode places _Left at +0x00, _Parent at +0x04, _Right at +0x08, a 20-byte _Val payload at +0x0C..+0x1F, _Color at +0x20, and _Isnil at +0x21. ABI & codegen rationale: Non-static __thiscall member function taking _Wherenode at [esp+0x4] with callee stack cleanup (ret 0x4). Writing _Left(_Wherenode) = _Right(_Pnode) before checking !_Isnil(_Right(_Pnode)) causes VC7.1 to reload [eax+0x8] into esi due to potential TreeNode* pointer aliasing, and /O2 duplicates the final two pointer updates (_Right(_Pnode) = _Wherenode; _Parent(_Wherenode) = _Pnode;) into all three branches (_Root(), right child, left child). Edge cases: Relies on sentinel nil node having _Isnil != 0 so null-like child parent pointers are not overwritten; _Myhead->_Parent stores the tree root.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Val[5];
    char _Color;
    char _Isnil;
};

class RBTree {
public:
    uint32_t _Pad;
    TreeNode* _Myhead;

    static TreeNode*& _Left(TreeNode* _P) { return _P->_Left; }
    static TreeNode*& _Parent(TreeNode* _P) { return _P->_Parent; }
    static TreeNode*& _Right(TreeNode* _P) { return _P->_Right; }
    static char& _Isnil(TreeNode* _P) { return _P->_Isnil; }
    TreeNode*& _Root() { return _Parent(_Myhead); }

    void sub_006430c0(TreeNode* _Wherenode);
};

void RBTree::sub_006430c0(TreeNode* _Wherenode) {
    TreeNode* _Pnode = _Left(_Wherenode);
    _Left(_Wherenode) = _Right(_Pnode);
    if (!_Isnil(_Right(_Pnode)))
        _Parent(_Right(_Pnode)) = _Wherenode;
    _Parent(_Pnode) = _Parent(_Wherenode);
    if (_Wherenode == _Root())
        _Root() = _Pnode;
    else if (_Wherenode == _Right(_Parent(_Wherenode)))
        _Right(_Parent(_Wherenode)) = _Pnode;
    else
        _Left(_Parent(_Wherenode)) = _Pnode;
    _Right(_Pnode) = _Wherenode;
    _Parent(_Wherenode) = _Pnode;
}
