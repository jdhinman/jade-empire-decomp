// Function: je_crt_00642cb0
// Address:  0x00642cb0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:18.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642cb0
/*
 * Notes:
 * Subsystem & Role:
 * STL red-black tree rightmost-descendant helper (std::_Tree::_Max) FindMaxNode25 in Engine_Runtime_CRT.cpp. Walks right child pointers (+0x08) from pNode until encountering a nil sentinel child (m_bIsNil != 0 at +0x19), returning the maximum node in the subtree.
 * 
 * Parameters & Key Offsets:
 * - pNode ([esp+0x04]): CRBTreeNode25* starting tree node (m_pRight at +0x08, uint8_t m_bIsNil at +0x19).
 * 
 * Algorithm & Side Effects:
 * 1. Loads pNode->m_pRight (+0x08) into ECX and checks m_bIsNil (+0x19).
 * 2. Loops pNode = pNode->m_pRight while m_bIsNil == 0, returning the rightmost non-nil node in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 STL tree traversal helper cleanly.
 */

struct CRBTreeNode25 {
    CRBTreeNode25* m_pLeft;
    CRBTreeNode25* m_pParent;
    CRBTreeNode25* m_pRight;
    unsigned char m_pad0c[0xd];
    uint8_t m_bIsNil;
};

CRBTreeNode25* __cdecl FindMaxNode25(CRBTreeNode25* pNode) {
    while (!pNode->m_pRight->m_bIsNil) {
        pNode = pNode->m_pRight;
    }
    return pNode;
}
