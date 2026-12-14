// Function: je_crt_00642d70
// Address:  0x00642d70 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:35.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642d70
/*
 * Notes:
 * Subsystem & Role:
 * STL red-black tree leftmost-descendant helper (std::_Tree::_Min) FindMinNode33 in Engine_Runtime_CRT.cpp. Traverses left child pointers from pNode until the left child's sentinel m_bIsNil flag (+0x21) is non-zero, returning the minimum node in the subtree.
 * 
 * Parameters & Key Offsets:
 * - pNode ([esp+0x04]): CRBTreeNode33* starting tree node (m_pLeft at +0x00, uint8_t m_bIsNil at +0x21).
 * 
 * Algorithm & Side Effects:
 * 1. Reads pNode->m_pLeft and checks m_bIsNil (+0x21).
 * 2. Advances pNode = pNode->m_pLeft in a tight loop while m_bIsNil == 0.
 * 3. Returns the leftmost non-nil node pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 STL tree traversal helper cleanly.
 */

struct CRBTreeNode33 {
    CRBTreeNode33* m_pLeft;
    unsigned char m_pad04[0x1d];
    uint8_t m_bIsNil;
};

CRBTreeNode33* __cdecl FindMinNode33(CRBTreeNode33* pNode) {
    while (!pNode->m_pLeft->m_bIsNil) {
        pNode = pNode->m_pLeft;
    }
    return pNode;
}
