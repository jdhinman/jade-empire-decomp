// Function: je_render_005c7f70
// Address:  0x005c7f70 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:04:46.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7f70
/*
 * Notes:
 * Aurora Engine D3D9 vertex-buffer lock wrapper (`LockD3DVertexBuffer`) in `Aurora_Renderer_D3D9.cpp` (111 bytes, `__cdecl`, taking `void* pBuffer`, `unsigned int nOffset`, `unsigned int nSize`, `unsigned int nFlags` and returning the locked vertex memory pointer). Lazily caches the global `CD3DManager*` singleton in a function-local static via `GetD3DManager()` (`0x0063dbd0`, guarded by MSVC 7.1's one-time init bitmask and SEH unwind record), then forwards all four arguments to `CD3DManager::LockVertexBuffer` (`0x0063e1b0`).
 * 
 * Paired with `UnlockD3DVertexBuffer` (`0x005c8040`) in collision/AABB mesh traversal (`0x005a4040`, `0x005a4670`) and dynamic geometry uploaders (`0x005a2d40`, `0x005a3ac0`, `0x005cfda0`, `0x005d05f0`). Modding note: every successful lock returned by `0x005c7f70` must be matched with a call to `0x005c8040` on the same buffer handle before rendering; as with `0x005c8040`, the cached singleton pointer is never refreshed after initial construction.
 */

struct CD3DManager {
    void* LockVertexBuffer(void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned int nFlags);
};

extern CD3DManager* __cdecl GetD3DManager();

void* __cdecl LockD3DVertexBuffer(void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned int nFlags)
{
    static CD3DManager* s_pManager = GetD3DManager();
    return s_pManager->LockVertexBuffer(pBuffer, nOffset, nSize, nFlags);
}
