// Function: je_render_005c8040
// Address:  0x005c8040 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:04:45.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8040
/*
 * Notes:
 * Aurora Engine D3D9 vertex-buffer unlock wrapper (`UnlockD3DVertexBuffer`) in `Aurora_Renderer_D3D9.cpp` (96 bytes, `__cdecl`, taking `void* pBuffer`). Caches the global `CD3DManager*` renderer singleton in a function-local static pointer initialized on first call via `GetD3DManager()` (`0x0063dbd0`, guarded by MSVC 7.1's standard one-time init flag + SEH frame `fs:[0]`), then forwards `pBuffer` to `CD3DManager::UnlockVertexBuffer` (`0x0063d620`).
 * 
 * Paired directly with `LockD3DVertexBuffer` (`0x005c7f70`) across mesh geometry, AABB raycast queries (`0x005a4040`, `0x005a4670`), and dynamic skinning/batching paths (`0x005a2d40`, `0x005a3ac0`, `0x005e5800`, `0x005e63a0`). Modding note: because the `CD3DManager*` pointer is cached once in a function-local static, recreating or replacing the D3D manager singleton at runtime without clearing this function's init guard bit will leave it forwarding to the stale manager instance.
 */

struct CD3DManager {
    void UnlockVertexBuffer(void* pBuffer);
};

extern CD3DManager* __cdecl GetD3DManager();

void __cdecl UnlockD3DVertexBuffer(void* pBuffer)
{
    static CD3DManager* s_pManager = GetD3DManager();
    s_pManager->UnlockVertexBuffer(pBuffer);
}
