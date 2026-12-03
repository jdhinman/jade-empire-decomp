// Function: je_crt_00643880
// Address:  0x00643880 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:15.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643880
/*
 * Notes:
 * Purpose: Implements std::_Tree::equal_range(const int& _Keyval) for a red-black tree keyed by signed 32-bit int with a 16-byte mapped payload (total node value_type size 20 bytes, e.g., std::map<int, Vector4> or similar 16-byte value type), called by je_render_00645f40. Struct offsets: In the tree class, +0x00 holds the 1-byte comparator (std::less<int>, padded to 4 bytes) and +0x04 holds _Myhead (sentinel header node pointer). Each RBNode has _Left at +0x00, _Parent at +0x04 (root node on _Myhead), _Right at +0x08, int key at +0x0c, 16-byte value payload at +0x10..+0x1f, _Color at +0x20, and _Isnil sentinel flag at +0x21. ABI & Codegen: Uses __thiscall (this in ECX) with two stack arguments cleaned via ret 0x8: hidden sret pointer for std::pair<iterator, iterator> at [esp+0x4] (required because std::pair has a user-defined constructor, so MSVC cannot return the 8-byte struct in EDX:EAX) and const int& _Keyval at [esp+0x8]. Right-to-left C++ argument evaluation causes upper_bound(_Keyval) to execute first (result in EDX) and lower_bound(_Keyval) second (result in ECX), hoisting *_Keyval into ESI before each loop. Edge cases: When the tree is empty (_Myhead->_Parent->_Isnil != 0), both loops are skipped and both iterators in the returned pair point to _Myhead (end()); signed int comparison (jge) is used for key ordering.
 */

#include "je_common.h"
#include <utility>
#include <functional>

struct RBNode {
    RBNode* _Left;
    RBNode* _Parent;
    RBNode* _Right;
    int _Myval;
    uint8_t _Pad[16];
    char _Color;
    char _Isnil;
};

struct RBIterator {
    RBNode* _Ptr;
    RBIterator() : _Ptr(0) {}
    RBIterator(RBNode* _Pnode) : _Ptr(_Pnode) {}
};

class RBTree {
public:
    std::less<int> comp;
    RBNode* _Myhead;

    RBNode* _Lbound(const int& _Keyval) const {
        RBNode* _Pnode = _Myhead->_Parent;
        RBNode* _Wherenode = _Myhead;
        while (!_Pnode->_Isnil) {
            if (comp(_Pnode->_Myval, _Keyval))
                _Pnode = _Pnode->_Right;
            else {
                _Wherenode = _Pnode;
                _Pnode = _Pnode->_Left;
            }
        }
        return _Wherenode;
    }

    RBNode* _Ubound(const int& _Keyval) const {
        RBNode* _Pnode = _Myhead->_Parent;
        RBNode* _Wherenode = _Myhead;
        while (!_Pnode->_Isnil) {
            if (comp(_Keyval, _Pnode->_Myval)) {
                _Wherenode = _Pnode;
                _Pnode = _Pnode->_Left;
            } else
                _Pnode = _Pnode->_Right;
        }
        return _Wherenode;
    }

    RBIterator lower_bound(const int& _Keyval) {
        return RBIterator(_Lbound(_Keyval));
    }

    RBIterator upper_bound(const int& _Keyval) {
        return RBIterator(_Ubound(_Keyval));
    }

    std::pair<RBIterator, RBIterator> sub_00643880(const int& _Keyval);
};

std::pair<RBIterator, RBIterator> RBTree::sub_00643880(const int& _Keyval) {
    return std::pair<RBIterator, RBIterator>(lower_bound(_Keyval), upper_bound(_Keyval));
}
