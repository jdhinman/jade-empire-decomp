// Function: je_crt_00642ef0
// Address:  0x00642ef0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:37.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642ef0
/*
 * Notes:
 * Subsystem & Role:
 * STL red-black tree leftmost-descendant helper (std::_Tree::_Min) FindMinNode21 in Engine_Runtime_CRT.cpp. Walks left child links from pNode until the left child's sentinel m_bIsNil byte (+0x15) is non-zero, returning the subtree minimum node.
 * 
 * Parameters & Key Offsets:
 * - pNode ([esp+0x04]): CRBTreeNode21* starting tree node (m_pLeft at +0x00, uint8_t m_bIsNil at +0x15).
 * 
 * Algorithm & Side Effects:
 * 1. Tests pNode->m_pLeft->m_bIsNil (+0x15).
 * 2. Iteratively advances pNode = pNode->m_pLeft while m_bIsNil == 0.
 * 3. Returns the leftmost non-nil node pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 STL tree traversal helper cleanly.
 */

struct CRBTreeNode21 {
    CRBTreeNode21* m_pLeft;
    unsigned char m_pad04[0x11];
    uint8_t m_bIsNil;
};

CRBTreeNode21* __cdecl FindMinNode21(CRBTreeNode21* pNode) {
    while (!pNode->m_pLeft->m_bIsNil) {
        pNode = pNode->m_pLeft;
    }
    return pNode;
}
