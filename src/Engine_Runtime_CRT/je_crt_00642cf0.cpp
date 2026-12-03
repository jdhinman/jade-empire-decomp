// Function: je_crt_00642cf0
// Address:  0x00642cf0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:25.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642cf0
/*
 * Notes:
 * Implements the MSVC .NET 2003 (cl.exe 13.10.3077) STL red-black tree right-rotation helper (std::_Tree::_Rrotate, sub_00642cf0) used by std::map/std::set in Engine_Runtime_CRT.cpp. Uses __thiscall (this in ecx, TreeNode* _Where on stack with ret 0x4). RBTree stores _Myhead (sentinel head node pointer) at offset 0x04 (after a 4-byte leading member at 0x00). TreeNode layout: 0x00 _Left, 0x04 _Parent, 0x08 _Right, 0x0c..0x17 payload bytes (12 bytes), 0x18 _Color, 0x19 _Isnil flag. Rotates _Pnode = _Where->_Left up into _Where's position, transfers _Pnode->_Right to _Where->_Left, and updates its _Parent to _Where only when !_Pnode->_Right->_Isnil (avoiding mutating the shared nil sentinel). Relinks the parent slot depending on whether _Where is root (_Myhead->_Parent), a right child, or a left child, then sets _Pnode->_Right = _Where and _Where->_Parent = _Pnode. Under /O2, pointer aliasing between TreeNode* pointers forces a reload of _Pnode->_Right before the _Isnil check and emits tail-duplicated epilogues across all three branches.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* _Left;
    TreeNode* _Parent;
    TreeNode* _Right;
    uint32_t _Data[3];
    uint8_t _Color;
    uint8_t _Isnil;
};

struct RBTree {
    uint32_t _Unused;
    TreeNode* _Myhead;

    void sub_00642cf0(TreeNode* _Where);
};

void RBTree::sub_00642cf0(TreeNode* _Where) {
    TreeNode* _Pnode = _Where->_Left;
    _Where->_Left = _Pnode->_Right;
    if (!_Pnode->_Right->_Isnil) {
        _Pnode->_Right->_Parent = _Where;
    }
    _Pnode->_Parent = _Where->_Parent;
    if (_Where == _Myhead->_Parent) {
        _Myhead->_Parent = _Pnode;
    } else if (_Where == _Where->_Parent->_Right) {
        _Where->_Parent->_Right = _Pnode;
    } else {
        _Where->_Parent->_Left = _Pnode;
    }
    _Pnode->_Right = _Where;
    _Where->_Parent = _Pnode;
}
