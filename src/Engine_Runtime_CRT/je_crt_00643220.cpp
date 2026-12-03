// Function: je_crt_00643220
// Address:  0x00643220 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:39:58.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643220
/*
 * Notes:
 * Purpose: Implements the standard MSVC .NET 2003 STL red-black tree right rotation (`std::_Tree::_Rrotate`), rotating `_Wherenode` down to the right and promoting its left child `_Pnode` into its position while maintaining parent and child links. Struct offsets: In `RBTree` (`this` passed in `ecx`), `_Myhead` is located at `+0x04` (following a 4-byte comparator/header field `_Comp` at `+0x00`), and `_Myhead->_Parent` (`+0x04`) serves as the tree root sentinel pointer. In `RBNode`, `_Left` is at `+0x00`, `_Parent` at `+0x04`, `_Right` at `+0x08`, a 16-byte payload (`_Data[4]`) spans `+0x0C..+0x1B`, `_Color` is at `+0x1C`, and the boolean sentinel flag `_Isnil` is at `+0x1D`. ABI/codegen rationale: Compiled as `__thiscall` (`ecx` = `this`, single `RBNode*` argument at `[esp+4]`, callee-cleanup `ret 0x4`). Under `/O2`, MSVC reloads `_Pnode->_Right` after assigning `_Wherenode->_Left` due to potential pointer aliasing between `RBNode*` fields, reuses `ecx` for `_Myhead` and `_Wherenode->_Parent` once `this` is no longer needed, and tail-duplicates `_Pnode->_Right = _Wherenode; _Wherenode->_Parent = _Pnode; ret 0x4` into each of the three root/right-child/left-child branches. Edge cases: `_Isnil` on `_Pnode->_Right` is checked before updating its `_Parent` pointer so the shared sentinel nil node's parent is never overwritten; assumes `_Wherenode` and `_Wherenode->_Left` are valid non-nil nodes during rebalancing.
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
