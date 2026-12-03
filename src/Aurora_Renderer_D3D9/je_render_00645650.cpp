// Function: je_render_00645650
// Address:  0x00645650 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:39.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645650
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp member function (VA 0x00645650, 134 bytes, __thiscall, ret 0x8) corresponding to an MSVC .NET 2003 Dinkumware std::_Tree::insert(const value_type&) instantiation with multi-key traits (_Multi == true, e.g., std::multiset). Struct layout: RenderBatchTree holds the comparator at +0x00 (padded to 4 bytes), sentinel head pointer m_pHead at +0x04, and element count at +0x08. Each RenderTreeNode has m_pLeft (+0x00), m_pParent (+0x04; root pointer on m_pHead), m_pRight (+0x08), a 12-byte RenderBatchEntry value at +0x0C whose sort-key pointer m_pSortKey resides at +0x08 (node offset +0x14), m_nColor (+0x18), and sentinel flag m_bIsNil (+0x19). RenderSortKey stores an unsigned 16-bit secondary sort ID at +0x18 and an unsigned 8-bit primary priority byte at +0x1A. ABI and codegen: both RenderTreePair (pair<iterator, bool>) and RenderTreeIterator define constructors, so MSVC x86 passes hidden sret pointers as the first stack argument for sub_00645650 and for callee je_crt_00644750 (_Insert). Because val is dead after being pushed for _Insert, MSVC reuses its parameter stack slot ([esp+0x20]) for the temporary RenderTreeIterator sret buffer, and register pressure across all seven GPRs spills bAddLeft to a 4-byte stack slot. Writing the comparator with explicit constant true/false returns prevents setb materialization and tail-merges both true paths into the left-descent block. Edge cases: an empty tree (m_pHead->m_pParent->m_bIsNil != 0) skips traversal and inserts left of m_pHead; a null m_pSortKey on either entry compares false and descends right; because _Multi is true, duplicates are always inserted and result.second is unconditionally set to 1.
 */

#include "je_common.h"

struct RenderSortKey {
    uint8_t pad00[0x18];
    uint16_t m_wSortId;
    uint8_t m_nPriority;
};

struct RenderBatchEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    RenderSortKey *m_pSortKey;
};

struct RenderTreeNode {
    RenderTreeNode *m_pLeft;
    RenderTreeNode *m_pParent;
    RenderTreeNode *m_pRight;
    RenderBatchEntry m_Value;
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

struct RenderTreeIterator {
    RenderTreeNode *m_pPtr;
    RenderTreeIterator() : m_pPtr(0) {}
    RenderTreeIterator(RenderTreeNode *pNode) : m_pPtr(pNode) {}
};

struct RenderTreePair {
    RenderTreeIterator first;
    bool second;
    RenderTreePair(const RenderTreeIterator &f, const bool &s) : first(f), second(s) {}
};

struct RenderEntryCompare {
    bool operator()(const RenderBatchEntry &lhs, const RenderBatchEntry &rhs) const {
        if (!lhs.m_pSortKey || !rhs.m_pSortKey) {
            return false;
        }
        if (lhs.m_pSortKey->m_nPriority < rhs.m_pSortKey->m_nPriority) {
            return true;
        }
        if (lhs.m_pSortKey->m_nPriority > rhs.m_pSortKey->m_nPriority) {
            return false;
        }
        if (lhs.m_pSortKey->m_wSortId < rhs.m_pSortKey->m_wSortId) {
            return true;
        }
        return false;
    }
};

class RenderBatchTree {
public:
    RenderEntryCompare m_Comp;
    RenderTreeNode *m_pHead;
    uint32_t m_nSize;

    RenderTreeIterator InsertNode(bool bAddLeft, RenderTreeNode *pWhere, const RenderBatchEntry &val);
    RenderTreePair sub_00645650(const RenderBatchEntry &val);
};

RenderTreePair RenderBatchTree::sub_00645650(const RenderBatchEntry &val) {
    RenderTreeNode *pTry = m_pHead->m_pParent;
    RenderTreeNode *pWhere = m_pHead;
    bool bAddLeft = true;
    while (!pTry->m_bIsNil) {
        pWhere = pTry;
        bAddLeft = m_Comp(val, pTry->m_Value);
        pTry = bAddLeft ? pTry->m_pLeft : pTry->m_pRight;
    }
    return RenderTreePair(InsertNode(bAddLeft, pWhere, val), true);
}
