// Function: je_render_00628010
// Address:  0x00628010 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:37:09.016Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628010
/*
 * Notes:
 * CMeshLoader::FixupSkinMeshArrays (VA 0x00628010, 271 bytes) relocates serialized offset-based array pointers inside a loaded skinned-mesh node (__thiscall, `ret 0xc`) by adding the loaded binary block's base address `nBaseOffset`, zeroing empty arrays, and clearing the pending-fixup flag.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`): `CMeshLoader*` forwarded directly to `FixupBaseMeshNode` (0x00628510).
 * - `pNode` (`[esp+0x4]`, preserved in `esi`): `CSkinMeshNode*`:
 *   - `+0xec`: `int16_t m_nBoneCount` (gates fixup of `m_nBoneMapPtr` at `+0x190`)
 *   - `+0x130, +0x13c, +0x148, +0x154`: four 12-byte `CSerializedArray` headers (`m_pData` `+0x0`, `m_nCount` `+0x4`, `m_nAllocated` `+0x8`) for vertex groups, face groups, weights, and bone indices
 *   - `+0x160`: `CSerializedArray<CSerializedArray<void>> m_aSubArrays` (outer array of 12-byte sub-arrays, each relocated in a loop)
 *   - `+0x178, +0x184`: `m_aBindPoses`, `m_aInversePoses`
 *   - `+0x190`: `uint32_t m_nBoneMapPtr`
 *   - `+0x194`: `m_aBonePalette`
 *   - `+0x1a0`: `uint8_t m_bNeedsFixup` (cleared to `0` at exit)
 * - `nBaseOffset` (`[esp+0x8]`, held in `edi`): base address added to each non-empty array's data pointer.
 * - `nRawBase` (`[esp+0x0c]`): secondary raw-stream base forwarded to `FixupBaseMeshNode`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `FixupBaseMeshNode(pNode, nBaseOffset, nRawBase)` (0x00628510).
 * 2. Relocates `m_aVertGroups`, `m_aFaceGroups`, `m_aWeights`, `m_aBoneIndices`, `m_aBindPoses`, `m_aInversePoses`, `m_aBonePalette`, and `m_aSubArrays` (adding `nBaseOffset` when `m_nCount != 0`, else zeroing `m_pData`), plus `m_nBoneMapPtr` when `m_nBoneCount > 0`.
 * 3. Loops `i = 0 .. m_aSubArrays.m_nCount - 1`, relocating each nested `CSerializedArray` entry, then sets `pNode->m_bNeedsFixup = 0`.
 * 
 * Compiler Codegen Notes:
 * - Expanding `m_aSubArrays`'s fixup inline right before the `for` loop enables MSVC 7.1 `/O2 /G7` to CSE-cache `pNode->m_aSubArrays.m_nCount` into `eax` across both the zero check and loop-entry guard while still reloading `[esi+0x164]` at the loop back-edge, matching all 75 instructions.
 */

#include "je_common.h"

template <typename T>
struct CSerializedArray {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Fixup(uint32_t nBaseOffset) {
        if (m_nCount != 0) {
            m_pData = (T*)((uint8_t*)m_pData + nBaseOffset);
        } else {
            m_pData = 0;
        }
    }
};

struct CSkinMeshNode {
    uint8_t m_pad00[0xec];
    int16_t m_nBoneCount;
    uint8_t m_padEE[0x42];
    CSerializedArray<void> m_aVertGroups;
    CSerializedArray<void> m_aFaceGroups;
    CSerializedArray<void> m_aWeights;
    CSerializedArray<void> m_aBoneIndices;
    CSerializedArray<CSerializedArray<void> > m_aSubArrays;
    uint8_t m_pad16C[0x0c];
    CSerializedArray<void> m_aBindPoses;
    CSerializedArray<void> m_aInversePoses;
    uint32_t m_nBoneMapPtr;
    CSerializedArray<void> m_aBonePalette;
    uint8_t m_bNeedsFixup;
};

struct CMeshLoader {
    void FixupBaseMeshNode(CSkinMeshNode* pNode, uint32_t nBaseOffset, uint32_t nRawBase);
    void FixupSkinMeshArrays(CSkinMeshNode* pNode, uint32_t nBaseOffset, uint32_t nRawBase);
};

void CMeshLoader::FixupSkinMeshArrays(CSkinMeshNode* pNode, uint32_t nBaseOffset, uint32_t nRawBase) {
    FixupBaseMeshNode(pNode, nBaseOffset, nRawBase);

    pNode->m_aVertGroups.Fixup(nBaseOffset);
    pNode->m_aFaceGroups.Fixup(nBaseOffset);
    pNode->m_aWeights.Fixup(nBaseOffset);
    pNode->m_aBoneIndices.Fixup(nBaseOffset);
    pNode->m_aBindPoses.Fixup(nBaseOffset);
    pNode->m_aInversePoses.Fixup(nBaseOffset);

    if (pNode->m_nBoneCount > 0) {
        pNode->m_nBoneMapPtr += nBaseOffset;
    }

    pNode->m_aBonePalette.Fixup(nBaseOffset);
    if (pNode->m_aSubArrays.m_nCount != 0) {
        pNode->m_aSubArrays.m_pData = (CSerializedArray<void>*)((uint8_t*)pNode->m_aSubArrays.m_pData + nBaseOffset);
    } else {
        pNode->m_aSubArrays.m_pData = 0;
    }

    for (int32_t i = 0; i < pNode->m_aSubArrays.m_nCount; ++i) {
        pNode->m_aSubArrays.m_pData[i].Fixup(nBaseOffset);
    }

    pNode->m_bNeedsFixup = 0;
}
