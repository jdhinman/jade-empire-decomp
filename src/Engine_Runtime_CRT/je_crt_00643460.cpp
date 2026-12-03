// Function: je_crt_00643460
// Address:  0x00643460 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:21.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643460
/*
 * Notes:
 * Purpose: Implements the MSVC .NET 2003 Dinkumware STL red-black tree iterator decrement helper (std::_Tree::const_iterator::_Dec), advancing an iterator backward to its in-order predecessor node. Struct offsets: The iterator class holds a single TreeNode* _Ptr member at offset +0x00 ([ecx]). Each TreeNode has _Left at +0x00, _Parent at +0x04, _Right at +0x08, a 16-byte key/value payload region at +0x0c..+0x1b, _Color at +0x1c, and the _Isnil sentinel flag at +0x1d. ABI & codegen rationale: Compiled as an implicit __thiscall member function taking `this` in ECX with 0 stack arguments and void return. Under `/O2 /Ob2`, the static `_Max` helper inlines into a bottom-tested loop walking `_Right` pointers, and the parent-ascent `while` loop followed by `if (!_Pnode->_Isnil)` produces the exact repeated `_Isnil` guard seen before the final `_Ptr = _Pnode` store. Edge cases: Decrementing the sentinel `end()` node (`_Ptr->_Isnil != 0`) jumps to `_Ptr->_Right` (the tree's rightmost/maximum node). If the node has a non-nil left child, `_Max(_Ptr->_Left)` finds the rightmost descendant. Otherwise it ascends `_Parent` links while `_Ptr == _Pnode->_Left` and stops without overwriting `_Ptr` with the nil header if it reaches the root's parent.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Payload[4];
    uint8_t _Color;
    uint8_t _Isnil;
};

class TreeConstIterator {
public:
    TreeNode* _Ptr;
    void sub_00643460();
    static TreeNode* _Max(TreeNode* _Pnode);
};

TreeNode* TreeConstIterator::_Max(TreeNode* _Pnode) {
    while (!_Pnode->_Right->_Isnil)
        _Pnode = _Pnode->_Right;
    return _Pnode;
}

void TreeConstIterator::sub_00643460() {
    if (_Ptr->_Isnil) {
        _Ptr = _Ptr->_Right;
    } else if (!_Ptr->_Left->_Isnil) {
        _Ptr = _Max(_Ptr->_Left);
    } else {
        TreeNode* _Pnode;
        while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Left)
            _Ptr = _Pnode;
        if (!_Pnode->_Isnil)
            _Ptr = _Pnode;
    }
}
