// Function: je_crt_00642e90
// Address:  0x00642e90 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:39:00.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642e90
/*
 * Notes:
 * FindMaxRbTreeNode32 (VA 0x00642e90, 28 bytes) is an MSVC 7.1 Dinkumware STL `std::_Tree::_Max(_Nodeptr)` static helper in `Engine_Runtime_CRT.cpp` that descends right-child pointers in a 32-byte red-black tree (`CRbTreeNode32`, matching `AllocateRbTreeNode32` at 0x006433d0) until reaching the rightmost non-sentinel node.
 * 
 * Parameters and Struct Layout:
 * - `pNode` (`[esp+0x4]`, `CRbTreeNode32*`, `__cdecl`): Non-null starting subtree root node.
 * - Node layout: `m_pLeft` (+0x00), `m_pParent` (+0x04), `m_pRight` (+0x08), 16-byte payload and color byte (+0x0C..+0x1C), and `m_bIsNil` sentinel flag (+0x1D).
 * 
 * Algorithm and Side Effects:
 * 1. Loads `pNode` into `eax` and `pNode->m_pRight` (`[eax+0x8]`) into `ecx`.
 * 2. Loops while `ecx->m_bIsNil == 0` (`cmp BYTE PTR [ecx+0x1d], 0`), stepping `eax = ecx` and `ecx = [eax+0x8]`.
 * 3. Returns the rightmost non-nil node pointer in `eax`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the loop compiles to an initial sentinel check followed by an aligned bottom-tested loop, matching the exact Dinkumware `_Max` template instantiation.
 */

struct CRbTreeNode32 {
    CRbTreeNode32* m_pLeft;        // +0x00
    CRbTreeNode32* m_pParent;      // +0x04
    CRbTreeNode32* m_pRight;       // +0x08
    unsigned char m_payload[0x11]; // +0x0c..+0x1c
    unsigned char m_bIsNil;        // +0x1d
};

CRbTreeNode32* FindMaxRbTreeNode32(CRbTreeNode32* pNode) {
    while (!pNode->m_pRight->m_bIsNil) {
        pNode = pNode->m_pRight;
    }
    return pNode;
}
