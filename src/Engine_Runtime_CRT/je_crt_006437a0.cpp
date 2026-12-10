// Function: je_crt_006437a0
// Address:  0x006437a0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:26:54.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006437a0
/*
 * Notes:
 * Role & Subsystem:
 * CByteTreeMap::Find is a Dinkumware MSVC 7.1 std::_Tree::find instantiation (Engine_Runtime_CRT / red-black tree associative container) mapping 8-bit unsigned char keys to 12-byte value records.
 * 
 * Parameters & Key Struct Layout:
 * - this (CByteTreeMap*, ecx): Red-black tree header storing SByteMapNode* m_pHead at +0x04 (sentinel node whose +0x04 m_pParent points to the tree root).
 * - nKey (const unsigned char&): Reference to the unsigned byte lookup key.
 * - Return value (SByteMapIterator, hidden return pointer): Wraps SByteMapNode* m_pNode (matching node or m_pHead sentinel on miss).
 * - SByteMapNode: +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight, +0x0c unsigned char m_nKey, +0x10 int m_nValue[3], +0x1c unsigned char m_nColor, +0x1d unsigned char m_bIsNil.
 * 
 * Algorithm & Side Effects:
 * 1. Executes LowerBoundNode(nKey) starting at pNode = m_pHead->m_pParent and pWhere = m_pHead: while !pNode->m_bIsNil, compares unsigned byte m_nKey < nKey in cl, descending right when less or updating pWhere and descending left otherwise.
 * 2. Wraps pWhere in SByteMapIterator itWhere and returns (itWhere == End() || nKey < itWhere.m_pNode->m_nKey) ? End() : itWhere.
 * 
 * Compiler Codegen Details:
 * Unsigned byte comparisons use 8-bit cl (freeing ecx from holding this, which moves to esi), and the Dinkumware ternary return expression reproduces the exact push ecx slot, dead-argument overlap at esp+0x14, and all 42 instructions under MSVC 7.1 (/O2) with stack_delta == 0.
 */

struct SByteMapNode {
    SByteMapNode* m_pLeft;
    SByteMapNode* m_pParent;
    SByteMapNode* m_pRight;
    unsigned char m_nKey;
    unsigned char m_nPadD[3];
    int m_nValue[3];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

struct SByteMapIterator {
    SByteMapNode* m_pNode;
    SByteMapIterator(SByteMapNode* pNode) : m_pNode(pNode) {}
    bool operator==(const SByteMapIterator& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

class CByteTreeMap {
public:
    int m_nPad0;
    SByteMapNode* m_pHead;

    SByteMapIterator End() {
        return SByteMapIterator(m_pHead);
    }

    SByteMapNode* LowerBoundNode(const unsigned char& nKey) {
        SByteMapNode* pNode = m_pHead->m_pParent;
        SByteMapNode* pWhere = m_pHead;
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

    SByteMapIterator Find(const unsigned char& nKey);
};

SByteMapIterator CByteTreeMap::Find(const unsigned char& nKey) {
    SByteMapIterator itWhere(LowerBoundNode(nKey));
    return (itWhere == End() || nKey < itWhere.m_pNode->m_nKey ? End() : itWhere);
}
