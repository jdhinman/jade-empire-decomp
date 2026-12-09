// Function: je_render_00618b40
// Address:  0x00618b40 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:10:22.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00618b40
/*
 * Notes:
 * Computes the total byte stride of a mesh's interleaved vertex format by combining its 12-bit static vertex attribute mask with dynamic mesh attribute bits (`0x3000`) and summing the byte sizes of all active attributes across a 12-entry descriptor table.
 * 
 * Subsystem & Role:
 * Part of the rendering vertex-buffer format/packing subsystem (`ComputeMeshVertexStride`, adjacent to `AlignVertexStreamsForMesh` at `0x00618ca0`). Calculates the per-vertex size in bytes from a mesh header's vertex-component bitmask.
 * 
 * Parameters & Globals:
 * - `pMesh`: `CRenderMeshHeader*` with `unsigned int m_nVertexFlags` at `+0xb8` and `IsDynamicMesh()` at `0x59d150`.
 * - Globals:
 *   - `g_aVertexAttrTable[12]` (`0x70c930`, 8-byte entries holding `m_nBitIndex` at `+0x00`)
 *   - `g_aVertexAttrSizes[]` (`0x70c8b8`, DWORD byte-size lookup table indexed by attribute bit index).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `bDynamic = pMesh->IsDynamicMesh()` and forms `nFlags = (bDynamic ? 0x3000 : 0) | (pMesh->m_nVertexFlags & 0xfff)`.
 * 2. Initializes `nStride = 0` and iterates `i = 0 .. 11`: fetches `nBit = g_aVertexAttrTable[i].m_nBitIndex`, tests `nFlags & (1 << nBit)`, and adds `g_aVertexAttrSizes[nBit]` to `nStride` when set.
 * 3. Returns `nStride`. Pure read-only calculation with no side effects.
 * 
 * Edge Cases & Invariants:
 * - Upper bits above `0xfff` in `m_nVertexFlags` are masked off and replaced strictly by `0x3000` when `IsDynamicMesh()` is non-zero.
 * 
 * Compiler Codegen:
 * Storing `IsDynamicMesh()` in `bDynamic` yields branchless `neg eax; sbb eax, eax; and eax, 0x3000; and ecx, 0xfff; or eax, ecx; mov edx, eax`, and MSVC 7.1 `/O2` unrolls the 12-iteration table scan 6x (stride `0x30` per iteration, running 2 iterations from `0x70c938` to `0x70c998`).
 */

struct SVertexAttrDesc {
    int m_nBitIndex;
    int m_nStreamGroup;
};

extern SVertexAttrDesc g_aVertexAttrTable[12];
extern unsigned int g_aVertexAttrSizes[];

class CRenderMeshHeader {
public:
    unsigned char m_pad00[0xb8];
    unsigned int m_nVertexFlags;

    int IsDynamicMesh();
};

unsigned int ComputeMeshVertexStride(CRenderMeshHeader* pMesh) {
    unsigned int nStride = 0;
    int bDynamic = pMesh->IsDynamicMesh();
    unsigned int nFlags = (bDynamic ? 0x3000 : 0) | (pMesh->m_nVertexFlags & 0xfff);

    for (int i = 0; i < 12; ++i) {
        int nBit = g_aVertexAttrTable[i].m_nBitIndex;
        if (nFlags & (1 << nBit)) {
            nStride += g_aVertexAttrSizes[nBit];
        }
    }
    return nStride;
}
