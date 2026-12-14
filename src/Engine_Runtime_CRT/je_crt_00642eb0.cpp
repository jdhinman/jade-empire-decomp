// Function: je_crt_00642eb0
// Address:  0x00642eb0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:36.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642eb0
/*
 * Notes:
 * Subsystem & Role:
 * STL red-black tree leftmost-descendant helper (std::_Tree::_Min) FindMinNode29 in Engine_Runtime_CRT.cpp. Follows left child pointers from pNode until encountering a nil sentinel child (m_bIsNil != 0 at +0x1D), returning the minimum node in the subtree.
 * 
 * Parameters & Key Offsets:
 * - pNode ([esp+0x04]): CRBTreeNode29* starting tree node (m_pLeft at +0x00, uint8_t m_bIsNil at +0x1D).
 * 
 * Algorithm & Side Effects:
 * 1. Checks pNode->m_pLeft->m_bIsNil (+0x1D).
 * 2. Loops pNode = pNode->m_pLeft while the left child is non-nil.
 * 3. Returns the minimum node pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 STL tree traversal helper cleanly.
 */

struct CRBTreeNode29 {
    CRBTreeNode29* m_pLeft;
    unsigned char m_pad04[0x19];
    uint8_t m_bIsNil;
};

CRBTreeNode29* __cdecl FindMinNode29(CRBTreeNode29* pNode) {
    while (!pNode->m_pLeft->m_bIsNil) {
        pNode = pNode->m_pLeft;
    }
    return pNode;
}
