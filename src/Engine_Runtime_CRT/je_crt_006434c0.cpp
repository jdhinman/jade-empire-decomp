// Function: je_crt_006434c0
// Address:  0x006434c0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:42:46.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006434c0
/*
 * Notes:
 * Implements the MSVC .NET 2003 (7.1) STL red-black tree iterator decrement helper (std::_Tree::_Dec()), used by std::map / std::set const_iterator::operator--. The iterator holds a single TreeNode* _Ptr pointer at offset 0x00 (passed in ECX via __thiscall). TreeNode layout: _Left at 0x00, _Parent at 0x04, _Right at 0x08, key/value payload (0x0C..0x13), _Color at 0x14, and _Isnil sentinel flag at 0x15. Codegen/ABI rationale: returning void avoids setting EAX = ECX, matching the three bare ret instructions. Using a TreeMax helper with direct member writes to this->_Ptr causes MSVC 7.1 /O2 to reload _Ptr from [ecx] inside the parent-ascent loop and retain the post-loop !pnode->_Isnil check, reproducing all 32 instructions byte-for-byte. Edge cases: decrementing end() (_Ptr->_Isnil != 0) moves to _Ptr->_Right (the maximum node); decrementing begin() stops safely when ascending reaches the nil header without overwriting _Ptr.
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
