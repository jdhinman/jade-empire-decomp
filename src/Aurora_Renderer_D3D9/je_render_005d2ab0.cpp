// Function: je_render_005d2ab0
// Address:  0x005d2ab0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:57:51.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d2ab0
/*
 * Notes:
 * SetPostProcessEnabled (VA 0x005d2ab0, 56 bytes) toggles the D3D9 post-processing / framebuffer effect resources in the Aurora D3D9 renderer subsystem.
 * 
 * Calling convention and parameters: __cdecl free function taking a single boolean parameter bEnable at [esp+0x4] (tested as a single byte against 0). Global state references include the active post-process resource pointer g_pPostProcessSurface (VA 0x0076f8e4) and the boolean dirty/changed flag g_bPostProcessStateChanged (VA 0x0075ec0c).
 * 
 * Algorithm and side effects:
 * 1. If bEnable is non-zero and g_pPostProcessSurface is currently null, calls CreatePostProcessResources(0) (VA 0x005d2690) to allocate the D3D9 lookup/effect textures (1x256 and 256x1 D3DFMT_A8R8G8B8 managed textures via IDirect3DDevice9::CreateTexture) and associated render surfaces.
 * 2. If bEnable is zero and g_pPostProcessSurface is non-null, calls ReleasePostProcessResources() (VA 0x005cb7e0) to release the active D3D9 resources.
 * 3. Unconditionally sets g_bPostProcessStateChanged = true (1) so the renderer refreshes its state on the next pass.
 * 
 * Edge cases and codegen: Calling with the already-active state is a no-op on resource allocation/release while still marking g_bPostProcessStateChanged = true. Under MSVC 7.1 /O2, the compiler tail-duplicates the final store (mov BYTE PTR [g_bPostProcessStateChanged], 1; ret) after the CreatePostProcessResources(0) call while sharing the second copy across the remaining three paths.
 */

extern void* g_pPostProcessSurface;
extern bool g_bPostProcessStateChanged;

extern void CreatePostProcessResources(int bForce);
extern void ReleasePostProcessResources();

void SetPostProcessEnabled(bool bEnable) {
    if (bEnable) {
        if (!g_pPostProcessSurface) {
            CreatePostProcessResources(0);
        }
    } else {
        if (g_pPostProcessSurface) {
            ReleasePostProcessResources();
        }
    }
    g_bPostProcessStateChanged = true;
}
