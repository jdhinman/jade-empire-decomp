// Function: je_render_00594670
// Address:  0x00594670 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:55.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594670
/*
 * Notes:
 * Role & Subsystem:
 * CAurSceneRenderer::PushRenderStateBlock (VA 0x00594670, 51 bytes, __thiscall) is a D3D9 renderer state-push helper in Aurora_Renderer_D3D9.cpp (invoked from gameplay/camera setup at 0x006678e0). It marks the renderer state block dirty, archives the active 256-byte state block into the adjacent previous-state slot, and replaces the active state block with the caller-supplied block.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAurSceneRenderer pointer.
 *   - +0x328 (SAurRenderStateBlock m_currState): 256-byte (0x100 / 64 dword) current render/environment state block.
 *   - +0x428 (SAurRenderStateBlock m_prevState): 256-byte (0x100 / 64 dword) saved previous state block, immediately following m_currState.
 *   - +0x5E8 (int32_t m_bStateDirty): flag set to 1 to indicate that a pushed/dirty state block is active.
 * - pNewState ([esp+0xC] after `push esi; push edi`, const SAurRenderStateBlock*): pointer to the incoming 256-byte state block (must be non-null and valid for 256 bytes). Callee cleans 4 bytes (`ret 0x4`).
 * 
 * Algorithm & Edge Cases:
 * 1. Sets `m_bStateDirty = 1` at `+0x5E8`.
 * 2. Copies all 64 dwords (256 bytes) from `m_currState` (`+0x328`) into `m_prevState` (`+0x428`).
 * 3. Copies all 64 dwords (256 bytes) from `*pNewState` into `m_currState` (`+0x328`).
 * No null check is performed on `pNewState`; callers must pass a valid 256-byte block pointer.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) computes `&m_currState` once in EAX (`lea eax, [ecx+0x328]`), sets `[ecx+0x5e8] = 1`, and lowers both 256-byte struct assignments into inline `mov ecx, 0x40; rep movsd` copies reusing EAX first as ESI and then as EDI, matching all 15/15 instructions identically.
 */

#include "je_common.h"

struct SAurRenderStateBlock {
    uint32_t m_aWords[64];
};

class CAurSceneRenderer {
public:
    unsigned char m_pad00[0x328];
    SAurRenderStateBlock m_currState;
    SAurRenderStateBlock m_prevState;
    unsigned char m_pad528[0xC0];
    int32_t m_bStateDirty;

    void PushRenderStateBlock(const SAurRenderStateBlock* pNewState);
};

void CAurSceneRenderer::PushRenderStateBlock(const SAurRenderStateBlock* pNewState) {
    m_bStateDirty = 1;
    m_prevState = m_currState;
    m_currState = *pNewState;
}
