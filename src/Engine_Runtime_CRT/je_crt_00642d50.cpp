// Function: je_crt_00642d50
// Address:  0x00642d50 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:38:18.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642d50
/*
 * Notes:
 * FindMaxRbTreeNode36 (VA 0x00642d50, 28 bytes) is an MSVC 7.1 Dinkumware STL `std::_Tree::_Max(_Nodeptr)` static helper in `Engine_Runtime_CRT.cpp` that descends right-child pointers in a 36-byte red-black tree (`CRbTreeNode36`, matching `AllocateRbTreeNode36` at 0x00643370) until reaching the rightmost non-sentinel node.
 * 
 * Parameters and Struct Layout:
 * - `pNode` (`[esp+0x4]`, `CRbTreeNode36*`, `__cdecl`): Non-null starting subtree root node.
 * - Node layout: `m_pLeft` (+0x00), `m_pParent` (+0x04), `m_pRight` (+0x08), key/value payload and color byte (+0x0C..+0x20), and `m_bIsNil` sentinel flag (+0x21).
 * 
 * Algorithm and Side Effects:
 * 1. Loads `pNode` into `eax` and its right child `pNode->m_pRight` (`[eax+0x8]`) into `ecx`.
 * 2. Loops while `ecx->m_bIsNil == 0` (`cmp BYTE PTR [ecx+0x21], 0`), advancing `eax = ecx` and `ecx = [eax+0x8]`.
 * 3. Returns the rightmost non-nil node pointer in `eax`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the `while` loop is rotated into an initial guard followed by an aligned (`lea ecx, [ecx+0]`) bottom-tested loop, producing 9 active instructions with no stack frame.
 */

struct CRbTreeNode36 {
    CRbTreeNode36* m_pLeft;        // +0x00
    CRbTreeNode36* m_pParent;      // +0x04
    CRbTreeNode36* m_pRight;       // +0x08
    unsigned char m_payload[0x15]; // +0x0c..+0x20
    unsigned char m_bIsNil;        // +0x21
};

CRbTreeNode36* FindMaxRbTreeNode36(CRbTreeNode36* pNode) {
    while (!pNode->m_pRight->m_bIsNil) {
        pNode = pNode->m_pRight;
    }
    return pNode;
}
