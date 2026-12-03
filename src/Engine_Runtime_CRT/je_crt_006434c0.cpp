// Function: je_crt_006434c0
// Address:  0x006434c0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:46.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006434c0
/*
 * Notes:
 * This function implements MSVC .NET 2003 (Dinkumware) std::_Tree::const_iterator::_Dec(), which decrements a red-black tree iterator in-place (`__thiscall` with `ECX` pointing to `TreeIter::ptr` at offset +0x00, 0 stack arguments, plain `ret`). Each `TreeNode` stores `left` (+0x00), `parent` (+0x04), `right` (+0x08), key/value payload (+0x0C..+0x13), `color` (+0x14), and `is_nil` (+0x15). Three cases are handled: (1) if `ptr->is_nil` is nonzero, the iterator sits on the sentinel header node (`end()`), so `ptr` moves to `ptr->right` (the rightmost/maximum element of the tree, or the sentinel itself if empty); (2) if `ptr->left` is non-nil (`ptr->left->is_nil == 0`), `ptr` moves to the rightmost descendant of `ptr->left` via `TreeMax`; (3) otherwise, `ptr` walks up `parent` pointers while the parent is non-nil and `ptr == parent->left`, and then advances to `parent` if `parent` is non-nil (avoiding wrapping past `begin()` onto the sentinel header). Inlining `TreeMax` under `/O2 /Ob2` reproduces the exact loop-rotation and redundant post-loop nil check emitted by `cl.exe 13.10.3077`.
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

class TreeIterator {
public:
    TreeNode* _Ptr;
    void sub_006434c0();
};

static TreeNode* TreeMax(TreeNode* node) {
    while (!node->_Right->_Isnil)
        node = node->_Right;
    return node;
}

void TreeIterator::sub_006434c0() {
    if (_Ptr->_Isnil) {
        _Ptr = _Ptr->_Right;
    } else if (!_Ptr->_Left->_Isnil) {
        _Ptr = TreeMax(_Ptr->_Left);
    } else {
        TreeNode* pnode;
        while (!(pnode = _Ptr->_Parent)->_Isnil && _Ptr == pnode->_Left)
            _Ptr = pnode;
        if (!pnode->_Isnil)
            _Ptr = pnode;
    }
}
