// Function: je_render_0059cce0
// Address:  0x0059cce0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:31:06.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cce0
/*
 * Notes:
 * GetOrCreateNormCubeMap (Aurora_Renderer_D3D9.cpp, 0x0059cce0) retrieves or creates the D3D9 normalization cube-map texture ("NormCubeMap") when the active rendering device/context is available.
 * 
 * Parameters & Callees:
 * - Takes no parameters (`__cdecl`, returns `CTexture*` / pointer or status in `eax`).
 * - Calls `GetRenderDevice()` (0x61d300) to verify the D3D9 device/feature is initialized.
 * - Calls `CreateNormCubeMap("NormCubeMap", 1)` (0x59cba0, `__cdecl`, string at 0x705f20, flag `1`).
 * 
 * Algorithm & Side Effects:
 * Queries `GetRenderDevice()`; if null/zero, immediately returns null (`0`) without touching texture state. Otherwise invokes `CreateNormCubeMap("NormCubeMap", 1)` and propagates its return value directly to the caller.
 * 
 * Compiler Codegen Notes:
 * Because the function returns a pointer/integer value rather than `void`, MSVC 7.1 (/O2) recognizes that `eax` is already `0` on the early-return path and emits `test eax, eax; jne +3; ret` directly instead of jumping to a shared tail `ret` (which a `void` return emits as `je <tail>`). Because `CreateNormCubeMap` is `__cdecl` with 2 arguments, the caller cleans the stack via `add esp, 0x8; ret` instead of tail-calling, matching all 9 instructions byte-for-byte with `stack_delta == 0`.
 */

class CTexture;

void* __cdecl GetRenderDevice();
CTexture* __cdecl CreateNormCubeMap(const char* szName, int nFlag);

CTexture* __cdecl GetOrCreateNormCubeMap()
{
    if (!GetRenderDevice()) {
        return 0;
    }
    return CreateNormCubeMap("NormCubeMap", 1);
}
