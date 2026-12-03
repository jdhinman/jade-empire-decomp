// Function: je_render_00647840
// Address:  0x00647840 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:32.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647840
/*
 * Notes:
 * Purpose: Lazily allocates and caches a shared 1024x1024 renderer resource (such as a D3D9 texture/surface/target) for slot `index` inside `CAuroraRendererD3D9` (`Aurora_Renderer_D3D9.cpp`), then invokes two renderer state/finalization helpers (`je_render_00645c00` and `je_render_006475b0`). Struct offsets: `this+0x00..0x1F` (32 bytes, `m_pad[8]`) precedes an array of 32-bit pointers `m_pRenderTargets[]` starting at `this+0x20`, where `m_pRenderTargets[0]` (`[esi+0x20]`) serves as the canonical primary resource and `m_pRenderTargets[index]` (`[esi+edi*4+0x20]`) aliases it. Global `g_pD3DDevice` (`ds:<addr>`) is checked before allocation and passed as the 4th argument to `je_render_006468b0(1024, 1024, 2, g_pD3DDevice, 32, 32)`. ABI & codegen rationale: Declared as a non-static C++ member function to emit `__thiscall` (`this` in `ecx`, `index` on stack, `ret 0x4`) without using the reserved `__thiscall` keyword. `je_render_006468b0` is `__cdecl` (`add esp, 0x18` for 6 DWORD arguments), and the two zero-arg helpers preserve `esi`/`edi` without touching `ecx`. Edge cases: Returns immediately without calling either helper if `m_pRenderTargets[index]` is already non-null or if `g_pD3DDevice` is null; if `m_pRenderTargets[0]` is already initialized when `m_pRenderTargets[index]` is null (e.g. `index != 0`), it skips `je_render_006468b0`, copies `m_pRenderTargets[0]` into `m_pRenderTargets[index]`, and still runs both post-setup helpers. Negative or out-of-bounds `index` values are not bounds-checked.
 */

#include "je_common.h"

extern void* g_pD3DDevice;
extern "C" void* __cdecl je_render_006468b0(int width, int height, int format, void* device, int a5, int a6);
extern "C" void __cdecl je_render_00645c00();
extern "C" void __cdecl je_render_006475b0();

class CAuroraRendererD3D9 {
public:
    uint32_t m_pad[8];
    void* m_pRenderTargets[8];

    void sub_00647840(int index);
};

void CAuroraRendererD3D9::sub_00647840(int index) {
    if (m_pRenderTargets[index] != 0) {
        return;
    }
    if (g_pD3DDevice == 0) {
        return;
    }
    if (m_pRenderTargets[0] == 0) {
        m_pRenderTargets[0] = je_render_006468b0(0x400, 0x400, 2, g_pD3DDevice, 0x20, 0x20);
    }
    m_pRenderTargets[index] = m_pRenderTargets[0];
    je_render_00645c00();
    je_render_006475b0();
}
