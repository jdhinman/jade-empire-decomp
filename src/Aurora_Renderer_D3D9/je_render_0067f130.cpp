// Function: je_render_0067f130
// Address:  0x0067f130 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:05:45.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067f130
/*
 * Notes:
 * BioWare Aurora D3D9 renderer cleanup helper (Aurora_Renderer_D3D9.cpp, VA 0x0067f130, 37 bytes): `void CRenderNode::ReleaseResource()`, a `__thiscall` method that destroys and nulls an owned heap-allocated sub-object at offset `+0x30`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CRenderNode`.
 * - `CRenderResource* m_pResource` (`this+0x30`): nullable owning pointer to a heap-allocated `CRenderResource` instance with a non-virtual out-of-line destructor (VA 0x00459970).
 * 
 * Algorithm & Side Effects:
 * - Checks whether `m_pResource` is non-null; if so, invokes `~CRenderResource()` (VA 0x00459970) and frees its memory via `operator delete` (VA 0x006b2306).
 * - Unconditionally resets `m_pResource` to `0` (`NULL`) after the conditional delete, ensuring idempotent cleanup if called repeatedly or during teardown.
 * - Safe to call when `m_pResource` is already null.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Preserves `esi` and `edi`, copies `this` (`ecx`) into `edi`, and loads `m_pResource` into `esi`.
 * - Because `~CRenderResource()` is non-virtual, `delete m_pResource` emits an inline null check (`test esi, esi; je`), direct destructor call (`mov ecx, esi; call <rel>`), and `operator delete` call (`push esi; call <rel>; add esp, 4`), followed by the unconditional `mov DWORD PTR [edi+0x30], 0`.
 */

class CRenderResource {
public:
    ~CRenderResource();
};

class CRenderNode {
public:
    unsigned char m_pad00[0x30];
    CRenderResource* m_pResource;

    void ReleaseResource();
};

void CRenderNode::ReleaseResource() {
    if (m_pResource != 0) {
        delete m_pResource;
    }
    m_pResource = 0;
}
