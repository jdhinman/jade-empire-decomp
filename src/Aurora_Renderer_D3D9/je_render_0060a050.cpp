// Function: je_render_0060a050
// Address:  0x0060a050 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:45.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060a050
/*
 * Notes:
 * Purpose: CAuroraRenderMesh::sub_0060a050 (je_render_0060a050 in Aurora_Renderer_D3D9.cpp, 84 bytes, called by je_render_0060a690) iterates through an array of 16-byte (0x10) render pass/element entries and invokes je_render_006094f0 on each entry, forwarding the owning object pointer (this) as the second stack argument alongside the eight 32-bit parameters (a0, this, a1, a2, a3, a4, a5, a6, a7). Struct offsets: +0x40 holds CAuroraRenderPass* m_pPasses (16-byte elements) and +0x44 holds int32_t m_nPassCount (signed element count). ABI/codegen rationale: Compiled as a MSVC .NET 2003 __thiscall member (this in ecx, callee-cleaned 32 bytes via ret 0x20). A standard signed for-loop (for (int i = 0; i < m_nPassCount; ++i)) causes VC7.1 /O2 to guard with jle, hoist the final argument a7 into ebp, strength-reduce the 16-byte index stride into ebx (+= 0x10), and reload [esi+0x40] and [esi+0x44] every iteration because passing esi to je_render_006094f0 introduces potential aliasing on this. Edge cases: If m_nPassCount <= 0 (including negative counts via signed comparisons), the loop does not execute and m_pPasses is never dereferenced; if je_render_006094f0 modifies m_pPasses or m_nPassCount through the passed owner pointer, the reloaded fields take effect on the next iteration.
 */

#include "je_common.h"

struct CAuroraRenderMesh;

struct CAuroraRenderPass {
    uint32_t m_data[4];

    void je_render_006094f0(
        uint32_t a0,
        CAuroraRenderMesh* owner,
        uint32_t a1,
        uint32_t a2,
        uint32_t a3,
        uint32_t a4,
        uint32_t a5,
        uint32_t a6,
        uint32_t a7
    );
};

struct CAuroraRenderMesh {
    uint8_t pad_00[0x40];
    CAuroraRenderPass* m_pPasses;
    int32_t m_nPassCount;

    void sub_0060a050(
        uint32_t a0,
        uint32_t a1,
        uint32_t a2,
        uint32_t a3,
        uint32_t a4,
        uint32_t a5,
        uint32_t a6,
        uint32_t a7
    );
};

void CAuroraRenderMesh::sub_0060a050(
    uint32_t a0,
    uint32_t a1,
    uint32_t a2,
    uint32_t a3,
    uint32_t a4,
    uint32_t a5,
    uint32_t a6,
    uint32_t a7)
{
    for (int i = 0; i < m_nPassCount; ++i) {
        m_pPasses[i].je_render_006094f0(a0, this, a1, a2, a3, a4, a5, a6, a7);
    }
}
