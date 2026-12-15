// Function: je_crt_00643e40
// Address:  0x00643e40 (478 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:15:11.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643e40
/*
 * Notes:
 * CRBTree::_Insert is the MSVC 7.1 Dinkumware std::_Tree::_Insert instantiation for a red-black tree with a 20-byte value_type (0x24-byte _Node: _Left at +0x00, _Parent at +0x04, _Right at +0x08, 20-byte _Myval at +0x0c, _Color at +0x20, _Isnil at +0x21).
 * 
 * Parameters and layout:
 * - this (CRBTree*): _Myhead sentinel node pointer at +0x04 (_Parent = root, _Left = leftmost, _Right = rightmost), _Mysize element count at +0x08.
 * - _Addleft (bool): true to link the new node as _Wherenode->_Left, false for _Wherenode->_Right.
 * - _Wherenode (CTreeNode*): parent node for insertion (or _Myhead when the tree is empty).
 * - _Val (const CMapValue20&): 20-byte key/value payload forwarded to _Buynode.
 * - Return value: CTreeIterator wrapping the inserted node (returned via hidden sret pointer on stack).
 * 
 * Algorithm and codegen:
 * Checks _Mysize >= 0x0ccccccb (max_size() - 1 for 20-byte value_type) and throws std::length_error("map/set<T> too long") via SEH. Allocates a red node via _Buynode, increments _Mysize, links it into the tree updating _Root/_Lmost/_Rmost, and runs standard red-black fixup (recoloring red uncles, left/right rotations) before painting _Root() black. Under /O2 /Ob2, MSVC 7.1 automatically inlines the final _Lrotate call while emitting out-of-line calls for the earlier _Lrotate and both _Rrotate calls.
 */

#include <stdexcept>
#include <string>

struct CMapPayload16 {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
};

struct CMapValue20 {
    int m_nKey;
    CMapPayload16 m_val;
};

struct CTreeNode {
    CTreeNode* _Left;
    CTreeNode* _Parent;
    CTreeNode* _Right;
    CMapValue20 _Myval;
    char _Color;
    char _Isnil;
};

struct CTreeIterator {
    CTreeNode* _Ptr;
    CTreeIterator(CTreeNode* p) : _Ptr(p) {}
};

class CRBTree {
public:
    enum { _Red = 0, _Black = 1 };

    int m_nComp;
    CTreeNode* _Myhead;
    unsigned int _Mysize;

    CTreeNode* _Buynode(CTreeNode* _Larg, CTreeNode* _Parg, CTreeNode* _Rarg, const CMapValue20& _Val, char _Carg);

    static CTreeNode*& _Left(CTreeNode* _Pnode) { return _Pnode->_Left; }
    static CTreeNode*& _Parent(CTreeNode* _Pnode) { return _Pnode->_Parent; }
    static CTreeNode*& _Right(CTreeNode* _Pnode) { return _Pnode->_Right; }
    static char& _Color(CTreeNode* _Pnode) { return _Pnode->_Color; }
    static char& _Isnil(CTreeNode* _Pnode) { return _Pnode->_Isnil; }
    CTreeNode*& _Root() { return _Parent(_Myhead); }
    CTreeNode*& _Lmost() { return _Left(_Myhead); }
    CTreeNode*& _Rmost() { return _Right(_Myhead); }

    void _Lrotate(CTreeNode* _Wherenode) {
        CTreeNode* _Pnode = _Right(_Wherenode);
        _Right(_Wherenode) = _Left(_Pnode);
        if (!_Isnil(_Left(_Pnode))) {
            _Parent(_Left(_Pnode)) = _Wherenode;
        }
        _Parent(_Pnode) = _Parent(_Wherenode);
        if (_Wherenode == _Root()) {
            _Root() = _Pnode;
        } else if (_Wherenode == _Left(_Parent(_Wherenode))) {
            _Left(_Parent(_Wherenode)) = _Pnode;
        } else {
            _Right(_Parent(_Wherenode)) = _Pnode;
        }
        _Left(_Pnode) = _Wherenode;
        _Parent(_Wherenode) = _Pnode;
    }

    void _Rrotate(CTreeNode* _Wherenode) {
        CTreeNode* _Pnode = _Left(_Wherenode);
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

    CTreeIterator _Insert(bool _Addleft, CTreeNode* _Wherenode, const CMapValue20& _Val);
};

CTreeIterator CRBTree::_Insert(bool _Addleft, CTreeNode* _Wherenode, const CMapValue20& _Val) {
    if (0x0ccccccb <= _Mysize) {
        throw std::length_error("map/set<T> too long");
    }
    CTreeNode* _Newnode = _Buynode(_Myhead, _Wherenode, _Myhead, _Val, _Red);
    ++_Mysize;
    if (_Wherenode == _Myhead) {
        _Root() = _Newnode;
        _Lmost() = _Newnode;
        _Rmost() = _Newnode;
    } else if (_Addleft) {
        _Left(_Wherenode) = _Newnode;
        if (_Wherenode == _Lmost()) {
            _Lmost() = _Newnode;
        }
    } else {
        _Right(_Wherenode) = _Newnode;
        if (_Wherenode == _Rmost()) {
            _Rmost() = _Newnode;
        }
    }

    for (CTreeNode* _Pnode = _Newnode; _Color(_Parent(_Pnode)) == _Red; ) {
        if (_Parent(_Pnode) == _Left(_Parent(_Parent(_Pnode)))) {
            _Wherenode = _Right(_Parent(_Parent(_Pnode)));
            if (_Color(_Wherenode) == _Red) {
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Wherenode) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Pnode = _Parent(_Parent(_Pnode));
            } else {
                if (_Pnode == _Right(_Parent(_Pnode))) {
                    _Pnode = _Parent(_Pnode);
                    _Lrotate(_Pnode);
                }
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Rrotate(_Parent(_Parent(_Pnode)));
            }
        } else {
            _Wherenode = _Left(_Parent(_Parent(_Pnode)));
            if (_Color(_Wherenode) == _Red) {
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Wherenode) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Pnode = _Parent(_Parent(_Pnode));
            } else {
                if (_Pnode == _Left(_Parent(_Pnode))) {
                    _Pnode = _Parent(_Pnode);
                    _Rrotate(_Pnode);
                }
                _Color(_Parent(_Pnode)) = _Black;
                _Color(_Parent(_Parent(_Pnode))) = _Red;
                _Lrotate(_Parent(_Parent(_Pnode)));
            }
        }
    }

    _Color(_Root()) = _Black;
    return CTreeIterator(_Newnode);
}
