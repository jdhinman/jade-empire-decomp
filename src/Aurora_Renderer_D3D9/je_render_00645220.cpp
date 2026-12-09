// Function: je_render_00645220
// Address:  0x00645220 (681 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:47:01.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645220
/*
 * Notes:
 * CTextureCacheTree::erase(CTextureCacheTreeIter _Where) implements the MSVC 7.1 Dinkumware red-black tree single-iterator erasure routine (std::_Tree::erase(iterator)) for a renderer map instantiation whose value_type pair occupies 12 bytes (trivially destructible POD key/value payload).
 * 
 * Node and container layout:
 * - CTextureCacheTreeNode: _Left (+0x00), _Parent (+0x04), _Right (+0x08), 12-byte key/value payload (+0x0C..+0x17), char _Color (+0x18, 0 = _Red, 1 = _Black), char _Isnil (+0x19).
 * - CTextureCacheTree: comparator/allocator padding (+0x00), _Myhead sentinel node pointer (+0x04, whose _Parent is root, _Left is leftmost/minimum, and _Right is rightmost/maximum), and unsigned int _Mysize (+0x08).
 * 
 * Algorithm and side effects:
 * 1. Validates _Where._Mynode()->_Isnil; throws std::out_of_range("invalid map/set<T> iterator") on end/invalid iterators using an SEH unwind frame for the temporary std::string.
 * 2. Post-increments _Where via (_Where++)._Mynode() to advance the returned successor iterator while saving _Erasednode.
 * 3. Unlinks _Erasednode when at most one subtree is non-nil (updating root, parent link, leftmost via _Min, and rightmost via _Max), or splices its in-order successor _Pnode into its slot and swaps node colors when both subtrees exist.
 * 4. Performs standard red-black deletion rebalancing via _Lrotate and _Rrotate when the removed node color is _Black, then forces _Fixnode black.
 * 5. Frees _Erasednode via operator delete, decrements _Mysize if non-zero, and returns the updated successor iterator by hidden sret pointer (ret 0x8).
 * 
 * Codegen notes:
 * Defining _Inc, _Min, _Max, _Lrotate, and _Rrotate in the translation unit enables MSVC 7.1 (/O2 /G7 /EHsc) same-TU mod/ref analysis, matching the exact 0x48-byte SEH frame and all 233 instructions.
 */

#include "je_common.h"
#include <stdexcept>
#include <algorithm>

struct CTextureCacheTreeNode {
    CTextureCacheTreeNode* _Left;
    CTextureCacheTreeNode* _Parent;
    CTextureCacheTreeNode* _Right;
    unsigned int _Key;
    int _Val[2];
    char _Color;
    char _Isnil;
};

typedef CTextureCacheTreeNode* _Nodeptr;
typedef _Nodeptr& _Nodepref;
typedef char& _Charref;

struct CTextureCacheTreeIter {
    _Nodeptr _Ptr;
    _Nodeptr _Mynode() const { return _Ptr; }
    __declspec(noinline) void _Inc() {
        if (!_Ptr->_Isnil) {
            if (!_Ptr->_Right->_Isnil) {
                _Ptr = _Ptr->_Right;
                while (!_Ptr->_Left->_Isnil) _Ptr = _Ptr->_Left;
            } else {
                CTextureCacheTreeNode* _Pnode;
                while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) _Ptr = _Pnode;
                _Ptr = _Pnode;
            }
        }
    }
    CTextureCacheTreeIter& operator++() {
        _Inc();
        return (*this);
    }
    CTextureCacheTreeIter operator++(int) {
        CTextureCacheTreeIter _Tmp = *this;
        ++*this;
        return (_Tmp);
    }
};

class CTextureCacheTree {
public:
    enum _Redbl { _Red, _Black };

    int _Pad00;
    _Nodeptr _Myhead;
    unsigned int _Mysize;

    static _Nodepref _Left(_Nodeptr _Pnode) { return ((_Nodepref)(*_Pnode)._Left); }
    static _Nodepref _Parent(_Nodeptr _Pnode) { return ((_Nodepref)(*_Pnode)._Parent); }
    static _Nodepref _Right(_Nodeptr _Pnode) { return ((_Nodepref)(*_Pnode)._Right); }
    static _Charref _Color(_Nodeptr _Pnode) { return ((_Charref)(*_Pnode)._Color); }
    static _Charref _Isnil(_Nodeptr _Pnode) { return ((_Charref)(*_Pnode)._Isnil); }

    _Nodepref _Root() const { return (_Parent(_Myhead)); }
    _Nodepref _Lmost() const { return (_Left(_Myhead)); }
    _Nodepref _Rmost() const { return (_Right(_Myhead)); }

    static __declspec(noinline) _Nodeptr _Min(_Nodeptr _Pnode) {
        while (!_Isnil(_Left(_Pnode))) _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static __declspec(noinline) _Nodeptr _Max(_Nodeptr _Pnode) {
        while (!_Isnil(_Right(_Pnode))) _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    __declspec(noinline) void _Lrotate(_Nodeptr _Wherenode) {
        _Nodeptr _Pnode = _Right(_Wherenode);
        _Right(_Wherenode) = _Left(_Pnode);
        if (!_Isnil(_Left(_Pnode))) _Parent(_Left(_Pnode)) = _Wherenode;
        _Parent(_Pnode) = _Parent(_Wherenode);
        if (_Wherenode == _Root()) _Root() = _Pnode;
        else if (_Wherenode == _Left(_Parent(_Wherenode))) _Left(_Parent(_Wherenode)) = _Pnode;
        else _Right(_Parent(_Wherenode)) = _Pnode;
        _Left(_Pnode) = _Wherenode;
        _Parent(_Wherenode) = _Pnode;
    }
    __declspec(noinline) void _Rrotate(_Nodeptr _Wherenode) {
        _Nodeptr _Pnode = _Left(_Wherenode);
        _Left(_Wherenode) = _Right(_Pnode);
        if (!_Isnil(_Right(_Pnode))) _Parent(_Right(_Pnode)) = _Wherenode;
        _Parent(_Pnode) = _Parent(_Wherenode);
        if (_Wherenode == _Root()) _Root() = _Pnode;
        else if (_Wherenode == _Right(_Parent(_Wherenode))) _Right(_Parent(_Wherenode)) = _Pnode;
        else _Left(_Parent(_Wherenode)) = _Pnode;
        _Right(_Pnode) = _Wherenode;
        _Parent(_Wherenode) = _Pnode;
    }

    CTextureCacheTreeIter erase(CTextureCacheTreeIter _Where);
};

CTextureCacheTreeIter CTextureCacheTree::erase(CTextureCacheTreeIter _Where) {
    if (_Isnil(_Where._Mynode())) {
        throw std::out_of_range("invalid map/set<T> iterator");
    }

    _Nodeptr _Fixnode;
    _Nodeptr _Fixnodeparent;
    _Nodeptr _Pnode = (_Where++)._Mynode();
    _Nodeptr _Erasednode = _Pnode;

    if (_Isnil(_Left(_Pnode))) {
        _Fixnode = _Right(_Pnode);
    } else if (_Isnil(_Right(_Pnode))) {
        _Fixnode = _Left(_Pnode);
    } else {
        _Pnode = _Where._Mynode();
        _Fixnode = _Right(_Pnode);
    }

    if (_Pnode == _Erasednode) {
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode)) {
            _Parent(_Fixnode) = _Fixnodeparent;
        }
        if (_Root() == _Erasednode) {
            _Root() = _Fixnode;
        } else if (_Left(_Fixnodeparent) == _Erasednode) {
            _Left(_Fixnodeparent) = _Fixnode;
        } else {
            _Right(_Fixnodeparent) = _Fixnode;
        }
        if (_Lmost() == _Erasednode) {
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent : _Min(_Fixnode);
        }
        if (_Rmost() == _Erasednode) {
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent : _Max(_Fixnode);
        }
    } else {
        _Parent(_Left(_Erasednode)) = _Pnode;
        _Left(_Pnode) = _Left(_Erasednode);
        if (_Pnode == _Right(_Erasednode)) {
            _Fixnodeparent = _Pnode;
        } else {
            _Fixnodeparent = _Parent(_Pnode);
            if (!_Isnil(_Fixnode)) {
                _Parent(_Fixnode) = _Fixnodeparent;
            }
            _Left(_Fixnodeparent) = _Fixnode;
            _Right(_Pnode) = _Right(_Erasednode);
            _Parent(_Right(_Erasednode)) = _Pnode;
        }
        if (_Root() == _Erasednode) {
            _Root() = _Pnode;
        } else if (_Left(_Parent(_Erasednode)) == _Erasednode) {
            _Left(_Parent(_Erasednode)) = _Pnode;
        } else {
            _Right(_Parent(_Erasednode)) = _Pnode;
        }
        _Parent(_Pnode) = _Parent(_Erasednode);
        std::swap(_Color(_Pnode), _Color(_Erasednode));
    }

    if (_Color(_Erasednode) == _Black) {
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode)) {
            if (_Fixnode == _Left(_Fixnodeparent)) {
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red) {
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    _Lrotate(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }
                if (_Isnil(_Pnode)) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black) {
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                } else {
                    if (_Color(_Right(_Pnode)) == _Black) {
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        _Rrotate(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }
                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    _Lrotate(_Fixnodeparent);
                    break;
                }
            } else {
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red) {
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    _Rrotate(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode)) {
                    _Fixnode = _Fixnodeparent;
                } else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black) {
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                } else {
                    if (_Color(_Left(_Pnode)) == _Black) {
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        _Lrotate(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }
                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    _Rrotate(_Fixnodeparent);
                    break;
                }
            }
        }
        _Color(_Fixnode) = _Black;
    }

    operator delete(_Erasednode);
    if (0 < _Mysize) {
        --_Mysize;
    }
    return _Where;
}
