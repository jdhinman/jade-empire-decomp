// Function: je_crt_00643730
// Address:  0x00643730 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:26:27.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643730
/*
 * Notes:
 * Role & Subsystem:
 * CIntTreeMap::Find is a Dinkumware MSVC 7.1 std::_Tree::find instantiation (Engine_Runtime_CRT / red-black tree associative container) mapping signed 32-bit integer keys to 16-byte value records.
 * 
 * Parameters & Key Struct Layout:
 * - this (CIntTreeMap*, ecx): Red-black tree header storing SIntMapNode* m_pHead at +0x04 (sentinel node whose +0x04 m_pParent points to the tree root).
 * - nKey (const int&): Reference to the signed integer lookup key.
 * - Return value (SIntMapIterator, hidden return pointer): Wraps SIntMapNode* m_pNode (either the matching node or m_pHead sentinel on miss).
 * - SIntMapNode: +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight, +0x0c int m_nKey, +0x10 int m_nValue[4], +0x20 unsigned char m_nColor, +0x21 unsigned char m_bIsNil.
 * 
 * Algorithm & Side Effects:
 * 1. Executes LowerBoundNode(nKey) starting at pNode = m_pHead->m_pParent and pWhere = m_pHead: while !pNode->m_bIsNil, descends right if pNode->m_nKey < nKey, else updates pWhere = pNode and descends left.
 * 2. Wraps pWhere in SIntMapIterator itWhere and returns (itWhere == End() || nKey < itWhere.m_pNode->m_nKey) ? End() : itWhere.
 * 
 * Compiler Codegen Details:
 * Using the exact Dinkumware ternary return expression with SIntMapIterator::operator==(const SIntMapIterator&) causes MSVC 7.1 (/O2) to allocate a 4-byte local (push ecx) for End() at esp+0x4, overlap itWhere onto the dead nKey reference slot at esp+0x10, and copy via lea eax, [esp+0x10]/[esp+0x4], matching all 40 instructions with stack_delta == 0.
 */

struct SIntMapNode {
    SIntMapNode* m_pLeft;
    SIntMapNode* m_pParent;
    SIntMapNode* m_pRight;
    int m_nKey;
    int m_nValue[4];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

struct SIntMapIterator {
    SIntMapNode* m_pNode;
    SIntMapIterator(SIntMapNode* pNode) : m_pNode(pNode) {}
    bool operator==(const SIntMapIterator& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

class CIntTreeMap {
public:
    int m_nPad0;
    SIntMapNode* m_pHead;

    SIntMapIterator End() {
        return SIntMapIterator(m_pHead);
    }

    SIntMapNode* LowerBoundNode(const int& nKey) {
        SIntMapNode* pNode = m_pHead->m_pParent;
        SIntMapNode* pWhere = m_pHead;
        while (!pNode->m_bIsNil) {
            if (pNode->m_nKey < nKey) {
                pNode = pNode->m_pRight;
            } else {
                pWhere = pNode;
                pNode = pNode->m_pLeft;
            }
        }
        return pWhere;
    }

    SIntMapIterator Find(const int& nKey);
};

SIntMapIterator CIntTreeMap::Find(const int& nKey) {
    SIntMapIterator itWhere(LowerBoundNode(nKey));
    return (itWhere == End() || nKey < itWhere.m_pNode->m_nKey ? End() : itWhere);
}
