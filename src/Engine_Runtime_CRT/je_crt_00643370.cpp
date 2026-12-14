// Function: je_crt_00643370
// Address:  0x00643370 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:34:57.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643370
/*
 * Notes:
 * AllocateRbTreeNode36 (VA 0x00643370, 28 bytes) is an MSVC 7.1 Dinkumware STL `std::_Tree::_Buynode()` sentinel/header node allocator in `Engine_Runtime_CRT.cpp` for a red-black tree (`std::map` / `std::set`) whose node size is 36 bytes (0x24) with a 20-byte value payload at +0x0C..+0x1F.
 * 
 * Parameters and Struct Layout:
 * - Takes no arguments (`__cdecl`, `ret`) and returns `CRbTreeNode36*` in `eax`.
 * - Node layout (`sizeof == 0x24`): `m_pLeft` (+0x00), `m_pParent` (+0x04), `m_pRight` (+0x08), 20-byte key/value payload (+0x0C..+0x1F), `m_nColor` (+0x20, 0=Red, 1=Black), `m_bIsNil` (+0x21, 0=non-nil, 1=sentinel), and 2 bytes of tail padding (+0x22..+0x23).
 * 
 * Algorithm and Side Effects:
 * 1. Calls global `operator new(0x24)` (0x006b45b7) to allocate 36 bytes on the CRT heap.
 * 2. Zeroes `m_pLeft`, `m_pParent`, and `m_pRight` to NULL using `xor ecx, ecx`.
 * 3. Initializes `m_nColor` (+0x20) to `1` (Black) and `m_bIsNil` (+0x21) to `0` (`false`), leaving the payload uninitialized for the caller to construct or use as a head/sentinel node.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the allocator emits 10 instructions with no null check (since throwing `operator new` is assumed) and reuses `ecx=0` across all zeroed pointer and byte fields.
 */

void* __cdecl operator new(unsigned int nSize);

struct CRbTreeNode36 {
    CRbTreeNode36* m_pLeft;     // +0x00
    CRbTreeNode36* m_pParent;   // +0x04
    CRbTreeNode36* m_pRight;    // +0x08
    unsigned char m_payload[0x14]; // +0x0c..+0x1f
    unsigned char m_nColor;     // +0x20 (1 = Black)
    unsigned char m_bIsNil;     // +0x21
    unsigned char m_pad22[2];   // +0x22..+0x23
};

CRbTreeNode36* AllocateRbTreeNode36() {
    CRbTreeNode36* pNode = (CRbTreeNode36*)operator new(sizeof(CRbTreeNode36));
    pNode->m_pLeft = 0;
    pNode->m_pParent = 0;
    pNode->m_pRight = 0;
    pNode->m_nColor = 1;
    pNode->m_bIsNil = 0;
    return pNode;
}
