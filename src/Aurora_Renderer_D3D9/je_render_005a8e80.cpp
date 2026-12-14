// Function: je_render_005a8e80
// Address:  0x005a8e80 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:19:55.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a8e80
/*
 * Notes:
 * Cached D3D9 render-state toggle CAuroraD3D9Renderer::SetRenderStateEnabled(unsigned char bEnable) in Aurora_Renderer_D3D9.cpp at VA 0x005A8E80 (39 bytes).
 * 
 * Role & Subsystem:
 * Guards redundant hardware state changes on the Aurora D3D9 renderer by comparing a requested 1-byte boolean/flag state against a cached shadow byte before forwarding the change to the underlying device state routine.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): pointer to the CAuroraD3D9Renderer state object.
 *   - `+0x6C` (void* m_pRenderDevice): pointer to the underlying render-device / state-manager object forwarded to ApplyRenderStateFlag.
 *   - `+0x128` (unsigned char m_bStateEnabled): cached byte storing the last applied state value.
 * - `bEnable` ([esp+0x4], cleaned via `ret 0x4`): new 1-byte state value to apply.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `bEnable` from `[esp+0x4]` into EAX and compares `AL` against `this->m_bStateEnabled` at `[ecx+0x128]`.
 * 2. If the requested value matches the cached state, immediately returns 0 (`xor eax, eax; ret 0x4`) without invoking the device layer.
 * 3. Otherwise, pushes `EAX` (`bEnable`), updates `this->m_bStateEnabled = bEnable`, loads `this->m_pRenderDevice` from `[ecx+0x6C]` into EAX and pushes it, then calls `ApplyRenderStateFlag` (0x005A8A10, `__cdecl`).
 * 4. Cleans the 8-byte `__cdecl` argument frame (`add esp, 0x8`) and returns the callee's integer status code in EAX with `ret 0x4`.
 * 
 * Edge Cases & Codegen Notes:
 * - Returns 0 (no-op / success) when the state is already equal to `bEnable`, preventing unnecessary D3D9 state-block transitions.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), using zero callee-saved registers and loading the byte parameter via a 32-bit `mov eax, DWORD PTR [esp+0x4]` so it can both compare `AL` and directly `push eax` for the `__cdecl` call.
 */

#include "je_common.h"

extern int ApplyRenderStateFlag(void* pRenderDevice, unsigned char bEnable);

class CAuroraD3D9Renderer {
public:
    unsigned char m_pad000[0x6C];
    void* m_pRenderDevice;
    unsigned char m_pad070[0xB8];
    unsigned char m_bStateEnabled;

    int SetRenderStateEnabled(unsigned char bEnable);
};

int CAuroraD3D9Renderer::SetRenderStateEnabled(unsigned char bEnable) {
    if (m_bStateEnabled == bEnable) {
        return 0;
    }
    m_bStateEnabled = bEnable;
    return ApplyRenderStateFlag(m_pRenderDevice, bEnable);
}
