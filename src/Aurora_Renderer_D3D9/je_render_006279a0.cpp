// Function: je_render_006279a0
// Address:  0x006279a0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:02:34.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006279a0
/*
 * Notes:
 * Subsystem: Binary MDL Model Pointer Fixup (`RelocateModelMeshPointers`, Aurora_Renderer_D3D9.cpp).
 * Role: Performs in-place base-address pointer relocation on a serialized binary mesh node header loaded from a compiled `.mdl`/`.mdx` stream, delegating base mesh fields to `RelocateBaseMeshPointers` (`0x628510`) and then fixing up four derived array-offset fields whenever their corresponding element counts are non-zero.
 * 
 * Parameters & Key Struct Offsets (`__stdcall`, `ret 0xc`):
 * - `pMesh` (`CModelMeshHeader*`, `[esp+0x4]`): deserialized mesh node header in memory:
 *   - `+0x134` / `+0x138`: first array offset/pointer and element count.
 *   - `+0x13c` / `+0x140`: second array offset/pointer and element count.
 *   - `+0x148` / `+0x14c`: third array offset/pointer and element count.
 *   - `+0x154` / `+0x158`: fourth array offset/pointer and element count.
 * - `nBaseOffset` (`int`, `[esp+0x8]`): base address delta added to each active file-relative offset.
 * - `nExtra` (`int`, `[esp+0xc]`): secondary relocation base forwarded to `RelocateBaseMeshPointers` (`0x628510`).
 * 
 * Algorithm & Edge Cases:
 * Invokes `RelocateBaseMeshPointers(pMesh, nBaseOffset, nExtra)` first, then for each of the four `(offset, count)` pairs checks `count != 0`: if non-zero, adds `nBaseOffset` in-place to convert the relative offset into a live pointer; if zero, explicitly clears the pointer field to `0` so empty sections never retain dangling offsets. Modders authoring binary MDL compilers must ensure empty section counts are `0` so relocation cleanly nulls their pointers.
 */

struct CModelMeshHeader {
    unsigned char m_pad00[0x134];
    int m_nOffset1;                   // +0x134
    int m_nCount1;                    // +0x138
    int m_nOffset2;                   // +0x13c
    int m_nCount2;                    // +0x140
    unsigned char m_pad144[0x4];
    int m_nOffset3;                   // +0x148
    int m_nCount3;                    // +0x14c
    unsigned char m_pad150[0x4];
    int m_nOffset4;                   // +0x154
    int m_nCount4;                    // +0x158
};

extern void __stdcall RelocateBaseMeshPointers(CModelMeshHeader* pMesh, int nBaseOffset, int nExtra);

void __stdcall RelocateModelMeshPointers(CModelMeshHeader* pMesh, int nBaseOffset, int nExtra) {
    RelocateBaseMeshPointers(pMesh, nBaseOffset, nExtra);
    if (pMesh->m_nCount1 != 0) {
        pMesh->m_nOffset1 += nBaseOffset;
    } else {
        pMesh->m_nOffset1 = 0;
    }
    if (pMesh->m_nCount2 != 0) {
        pMesh->m_nOffset2 += nBaseOffset;
    } else {
        pMesh->m_nOffset2 = 0;
    }
    if (pMesh->m_nCount3 != 0) {
        pMesh->m_nOffset3 += nBaseOffset;
    } else {
        pMesh->m_nOffset3 = 0;
    }
    if (pMesh->m_nCount4 != 0) {
        pMesh->m_nOffset4 += nBaseOffset;
    } else {
        pMesh->m_nOffset4 = 0;
    }
}
