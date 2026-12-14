// Function: je_crt_00642cd0
// Address:  0x00642cd0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:34.200Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642cd0
/*
 * Notes:
 * Subsystem & Role:
 * STL red-black tree leftmost-descendant helper (std::_Tree::_Min) FindMinNode25 in Engine_Runtime_CRT.cpp. Walks left child pointers from the given tree node until reaching the node whose left child has its sentinel m_bIsNil flag (+0x19) set.
 * 
 * Parameters & Key Offsets:
 * - pNode ([esp+0x04]): CRBTreeNode25* starting tree node (with m_pLeft at +0x00 and uint8_t m_bIsNil at +0x19).
 * 
 * Algorithm & Side Effects:
 * 1. Loads pNode into EAX and pNode->m_pLeft into ECX.
 * 2. Loops while [ecx+0x19] == 0, advancing pNode = pNode->m_pLeft each iteration.
 * 3. Returns the minimum node pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact loop-peeled check and 16-byte loop alignment (lea esp, [esp+0x0]) across all 10 instructions.
 */

struct CRBTreeNode25 {
    CRBTreeNode25* m_pLeft;
    unsigned char m_pad04[0x15];
    uint8_t m_bIsNil;
};

CRBTreeNode25* __cdecl FindMinNode25(CRBTreeNode25* pNode) {
    while (!pNode->m_pLeft->m_bIsNil) {
        pNode = pNode->m_pLeft;
    }
    return pNode;
}
