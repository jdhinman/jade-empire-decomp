// Function: je_render_00607e90
// Address:  0x00607e90 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:33:21.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607e90
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer model-part lookup helper in Aurora_Renderer_D3D9.cpp (FindFirstVisibleMeshPart). Scans a render model's part pointer array to locate the first mesh part whose flags do not have either bit 0x08 or bit 0x20 set (combined mask 0x28).
 * 
 * Parameters & Struct Layout:
 * __cdecl free function taking one stack argument: CRenderModel* pModel (at [esp+0x4]).
 * - CRenderModel+0x268: CRenderMeshPart** m_ppParts (contiguous array of mesh-part pointers)
 * - CRenderModel+0x26c: int m_nNumParts (signed element count)
 * - CRenderMeshPart+0x14: unsigned int m_nFlags (tested at the low byte against 0x28)
 * 
 * Algorithm & Side Effects:
 * Pure read-only linear scan with no memory writes or side effects:
 * 1. Iterates index i from 0 to pModel->m_nNumParts - 1.
 * 2. Tests (pModel->m_ppParts[i]->m_nFlags & 0x28) == 0.
 * 3. On the first match, returns pModel->m_ppParts[i].
 * 4. If the array is empty or all parts have bits in 0x28 set, returns NULL.
 * 
 * Edge Cases & Codegen Notes:
 * Assumes pModel and every m_ppParts[i] entry are non-null when m_nNumParts > 0. Under MSVC 7.1 (/O2 /G7), the loop induction pointer walks m_ppParts in ECX alongside index EAX (incremented via add eax, 1), aligning the loop header with lea ebx, [ebx+0x0] and reloading m_ppParts[i] from [esi+eax*4] on early exit, matching all 25 instructions and 61 bytes identically.
 */

#include "je_common.h"

struct CRenderMeshPart {
    unsigned char m_pad00[0x14];
    unsigned int m_nFlags;
};

struct CRenderModel {
    unsigned char m_pad00[0x268];
    CRenderMeshPart** m_ppParts;
    int m_nNumParts;
};

CRenderMeshPart* FindFirstVisibleMeshPart(CRenderModel* pModel) {
    for (int i = 0; i < pModel->m_nNumParts; ++i) {
        if ((pModel->m_ppParts[i]->m_nFlags & 0x28) == 0) {
            return pModel->m_ppParts[i];
        }
    }
    return 0;
}
