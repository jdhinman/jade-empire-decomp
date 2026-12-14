// Function: je_crt_006433d0
// Address:  0x006433d0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:35:32.176Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006433d0
/*
 * Notes:
 * AllocateRbTreeNode32 (VA 0x006433d0, 28 bytes) is an MSVC 7.1 Dinkumware STL `std::_Tree::_Buynode()` node allocator in `Engine_Runtime_CRT.cpp` for a red-black tree (`std::map` / `std::set`) whose node size is 32 bytes (0x20) with a 16-byte key/value payload at +0x0C..+0x1B.
 * 
 * Parameters and Struct Layout:
 * - Takes no arguments (`__cdecl`, `ret`) and returns `CRbTreeNode32*` in `eax`.
 * - Node layout (`sizeof == 0x20`): `m_pLeft` (+0x00), `m_pParent` (+0x04), `m_pRight` (+0x08), 16-byte key/value payload (+0x0C..+0x1B), `m_nColor` (+0x1C, 0=Red, 1=Black), `m_bIsNil` (+0x1D, 0=non-nil, 1=sentinel), and 2 bytes of tail padding (+0x1E..+0x1F).
 * 
 * Algorithm and Side Effects:
 * 1. Calls global `operator new(0x20)` (0x006b45b7) to allocate a 32-byte node on the CRT heap.
 * 2. Zeroes `m_pLeft`, `m_pParent`, and `m_pRight` to NULL using `xor ecx, ecx`.
 * 3. Sets `m_nColor` (+0x1C) to `1` (Black) and `m_bIsNil` (+0x1D) to `0`, returning the pointer in `eax`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, it emits 10 compact instructions reusing `ecx=0` across all zeroed pointer and flag stores.
 */

void* __cdecl operator new(unsigned int nSize);

struct CRbTreeNode32 {
    CRbTreeNode32* m_pLeft;        // +0x00
    CRbTreeNode32* m_pParent;      // +0x04
    CRbTreeNode32* m_pRight;       // +0x08
    unsigned char m_payload[0x10]; // +0x0c..+0x1b
    unsigned char m_nColor;        // +0x1c (1 = Black)
    unsigned char m_bIsNil;        // +0x1d
    unsigned char m_pad1e[2];      // +0x1e..+0x1f
};

CRbTreeNode32* AllocateRbTreeNode32() {
    CRbTreeNode32* pNode = (CRbTreeNode32*)operator new(sizeof(CRbTreeNode32));
    pNode->m_pLeft = 0;
    pNode->m_pParent = 0;
    pNode->m_pRight = 0;
    pNode->m_nColor = 1;
    pNode->m_bIsNil = 0;
    return pNode;
}
