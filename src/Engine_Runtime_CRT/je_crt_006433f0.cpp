// Function: je_crt_006433f0
// Address:  0x006433f0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:36:00.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006433f0
/*
 * Notes:
 * AllocateRbTreeNode28 (VA 0x006433f0, 28 bytes) is an MSVC 7.1 Dinkumware STL `std::_Tree::_Buynode()` node allocator in `Engine_Runtime_CRT.cpp` for a red-black tree (`std::map` / `std::set`) whose node size is 28 bytes (0x1C) with a 12-byte key/value payload at +0x0C..+0x17.
 * 
 * Parameters and Struct Layout:
 * - Takes no arguments (`__cdecl`, `ret`) and returns `CRbTreeNode28*` in `eax`.
 * - Node layout (`sizeof == 0x1C`): `m_pLeft` (+0x00), `m_pParent` (+0x04), `m_pRight` (+0x08), 12-byte key/value payload (+0x0C..+0x17), `m_nColor` (+0x18, 0=Red, 1=Black), `m_bIsNil` (+0x19, 0=non-nil, 1=sentinel), and 2 bytes of tail padding (+0x1A..+0x1B).
 * 
 * Algorithm and Side Effects:
 * 1. Calls global `operator new(0x1C)` (0x006b45b7) to allocate 28 bytes from the CRT heap.
 * 2. Zeroes `m_pLeft`, `m_pParent`, and `m_pRight` to NULL via `xor ecx, ecx`.
 * 3. Initializes `m_nColor` (+0x18) to `1` (Black) and `m_bIsNil` (+0x19) to `0`, returning the allocated node pointer in `eax`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, it produces 10 instructions matching the exact Dinkumware `_Buynode` template instantiation pattern.
 */

void* __cdecl operator new(unsigned int nSize);

struct CRbTreeNode28 {
    CRbTreeNode28* m_pLeft;        // +0x00
    CRbTreeNode28* m_pParent;      // +0x04
    CRbTreeNode28* m_pRight;       // +0x08
    unsigned char m_payload[0x0c]; // +0x0c..+0x17
    unsigned char m_nColor;        // +0x18 (1 = Black)
    unsigned char m_bIsNil;        // +0x19
    unsigned char m_pad1a[2];      // +0x1a..+0x1b
};

CRbTreeNode28* AllocateRbTreeNode28() {
    CRbTreeNode28* pNode = (CRbTreeNode28*)operator new(sizeof(CRbTreeNode28));
    pNode->m_pLeft = 0;
    pNode->m_pParent = 0;
    pNode->m_pRight = 0;
    pNode->m_nColor = 1;
    pNode->m_bIsNil = 0;
    return pNode;
}
