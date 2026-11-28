// Function: je_crt_00643220
// Address:  0x00643220 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:39:58.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643220
/*
 * Notes:
 * Implements MSVC .NET 2003 Dinkumware std::_Tree::_Rrotate(Node* _Wherenode), performing a right rotation around _Wherenode in a red-black tree. Tree container layout: offset 0x04 stores _Myhead (sentinel header node pointer, where _Myhead->_Parent is the tree root). Node layout: offset 0x00 _Left, 0x04 _Parent, 0x08 _Right, 0x0C..0x1B 16-byte value payload, 0x1C _Color, 0x1D _Isnil (non-zero on sentinel nil node). ABI & codegen: __thiscall member function taking one stack argument (_Wherenode) with callee cleanup (ret 0x4). Writing _Left(_Wherenode) = _Right(_Pnode) forces cl.exe 13.10 to reload _Right(_Pnode) before checking _Isnil due to pointer aliasing, and the three-way parent link update produces tail-duplicated epilogues. Edge cases: skips updating _Parent(_Right(_Pnode)) when _Right(_Pnode) is the nil sentinel (_Isnil != 0), and updates _Myhead->_Parent when rotating at the tree root.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint8_t _Payload[16];
    uint8_t _Color;
    uint8_t _Isnil;
};

class CTree {
public:
    uint32_t _Pad;
    TreeNode* _Myhead;

    static TreeNode*& _Left(TreeNode* _Pnode) { return _Pnode->_Left; }
    static TreeNode*& _Parent(TreeNode* _Pnode) { return _Pnode->_Parent; }
    static TreeNode*& _Right(TreeNode* _Pnode) { return _Pnode->_Right; }
    static uint8_t& _Isnil(TreeNode* _Pnode) { return _Pnode->_Isnil; }
    TreeNode*& _Root() const { return _Parent(_Myhead); }

    void sub_00643220(TreeNode* _Wherenode);
};

void CTree::sub_00643220(TreeNode* _Wherenode) {
    TreeNode* _Pnode = _Left(_Wherenode);
    _Left(_Wherenode) = _Right(_Pnode);

    if (!_Isnil(_Right(_Pnode))) {
        _Parent(_Right(_Pnode)) = _Wherenode;
    }
    _Parent(_Pnode) = _Parent(_Wherenode);

    if (_Wherenode == _Root()) {
        _Root() = _Pnode;
    } else if (_Wherenode == _Right(_Parent(_Wherenode))) {
        _Right(_Parent(_Wherenode)) = _Pnode;
    } else {
        _Left(_Parent(_Wherenode)) = _Pnode;
    }

    _Right(_Pnode) = _Wherenode;
    _Parent(_Wherenode) = _Pnode;
}
