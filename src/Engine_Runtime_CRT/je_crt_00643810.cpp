// Function: je_crt_00643810
// Address:  0x00643810 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:26:40.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643810
/*
 * Notes:
 * Role & Subsystem:
 * CUIntTreeMap::Find is a Dinkumware MSVC 7.1 std::_Tree::find instantiation (Engine_Runtime_CRT / red-black tree associative container) mapping unsigned 32-bit integer keys to 4-byte pointer values.
 * 
 * Parameters & Key Struct Layout:
 * - this (CUIntTreeMap*, ecx): Red-black tree header storing SUIntMapNode* m_pHead at +0x04 (sentinel node whose +0x04 m_pParent points to the tree root).
 * - nKey (const unsigned int&): Reference to the unsigned integer lookup key.
 * - Return value (SUIntMapIterator, hidden return pointer): Wraps SUIntMapNode* m_pNode (matching node or m_pHead sentinel on miss).
 * - SUIntMapNode: +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight, +0x0c unsigned int m_nKey, +0x10 void* m_pValue, +0x14 unsigned char m_nColor, +0x15 unsigned char m_bIsNil.
 * 
 * Algorithm & Side Effects:
 * 1. Executes LowerBoundNode(nKey) starting at pNode = m_pHead->m_pParent and pWhere = m_pHead: while !pNode->m_bIsNil, descends right if pNode->m_nKey < nKey (unsigned jae/jb comparisons), else updates pWhere = pNode and descends left.
 * 2. Wraps pWhere in SUIntMapIterator itWhere and returns (itWhere == End() || nKey < itWhere.m_pNode->m_nKey) ? End() : itWhere.
 * 
 * Compiler Codegen Details:
 * Unsigned key comparisons emit jae/jb and the Dinkumware ternary return expression with SUIntMapIterator::operator==(const SUIntMapIterator&) produces the exact push ecx local slot, dead-argument overlap at esp+0x10, and all 40 instructions under MSVC 7.1 (/O2) with stack_delta == 0.
 */

struct SUIntMapNode {
    SUIntMapNode* m_pLeft;
    SUIntMapNode* m_pParent;
    SUIntMapNode* m_pRight;
    unsigned int m_nKey;
    void* m_pValue;
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

struct SUIntMapIterator {
    SUIntMapNode* m_pNode;
    SUIntMapIterator(SUIntMapNode* pNode) : m_pNode(pNode) {}
    bool operator==(const SUIntMapIterator& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

class CUIntTreeMap {
public:
    int m_nPad0;
    SUIntMapNode* m_pHead;

    SUIntMapIterator End() {
        return SUIntMapIterator(m_pHead);
    }

    SUIntMapNode* LowerBoundNode(const unsigned int& nKey) {
        SUIntMapNode* pNode = m_pHead->m_pParent;
        SUIntMapNode* pWhere = m_pHead;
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

    SUIntMapIterator Find(const unsigned int& nKey);
};

SUIntMapIterator CUIntTreeMap::Find(const unsigned int& nKey) {
    SUIntMapIterator itWhere(LowerBoundNode(nKey));
    return (itWhere == End() || nKey < itWhere.m_pNode->m_nKey ? End() : itWhere);
}
