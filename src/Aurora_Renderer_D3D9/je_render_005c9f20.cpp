// Function: je_render_005c9f20
// Address:  0x005c9f20 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:02.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9f20
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper (VA 0x005C9F20, 82 bytes) that binds a vertex stream on the Direct3D 9 device. It accepts an 8-byte StreamDesc parameter by value (where offset +0x04/+0x00 of the struct holds the vertex stride and the second dword at +0x08 is unused) followed by the buffer descriptor pointer `vb` at stack offset +0x0C. It invokes `je_render_005c9200(vb)` and `je_render_005c7fe0(vb)` to prepare and retrieve the underlying `IDirect3DVertexBuffer9*` pointer, loads the `IDirect3DDevice9*` COM interface from `g_pRenderer` at offset `+0x5E8`, and calls `IDirect3DDevice9::SetStreamSource` (COM `__stdcall` vtable slot 100, offset `+0x190`) for stream index `g_nStreamBase + 3`, byte offset `0`, and `desc.stride`. Finally, it passes the returned `HRESULT` along with the source filename and line number `0x99` (153) to `je_render_00596e00` for D3D error checking. Passing the 8-byte `StreamDesc` struct by value prevents MSVC .NET 2003 from emitting a sibling tail-call `jmp`, while caching `dev` and `stream` locals reproduces the exact `edi`/`esi`/`edx`/`ecx` register allocation and delayed `add esp, 0x8` cleanup. Note that no null check is performed on `g_pRenderer` or `m_pDevice`.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void __stdcall vfn00() = 0; virtual void __stdcall vfn01() = 0; virtual void __stdcall vfn02() = 0; virtual void __stdcall vfn03() = 0;
    virtual void __stdcall vfn04() = 0; virtual void __stdcall vfn05() = 0; virtual void __stdcall vfn06() = 0; virtual void __stdcall vfn07() = 0;
    virtual void __stdcall vfn08() = 0; virtual void __stdcall vfn09() = 0; virtual void __stdcall vfn10() = 0; virtual void __stdcall vfn11() = 0;
    virtual void __stdcall vfn12() = 0; virtual void __stdcall vfn13() = 0; virtual void __stdcall vfn14() = 0; virtual void __stdcall vfn15() = 0;
    virtual void __stdcall vfn16() = 0; virtual void __stdcall vfn17() = 0; virtual void __stdcall vfn18() = 0; virtual void __stdcall vfn19() = 0;
    virtual void __stdcall vfn20() = 0; virtual void __stdcall vfn21() = 0; virtual void __stdcall vfn22() = 0; virtual void __stdcall vfn23() = 0;
    virtual void __stdcall vfn24() = 0; virtual void __stdcall vfn25() = 0; virtual void __stdcall vfn26() = 0; virtual void __stdcall vfn27() = 0;
    virtual void __stdcall vfn28() = 0; virtual void __stdcall vfn29() = 0; virtual void __stdcall vfn30() = 0; virtual void __stdcall vfn31() = 0;
    virtual void __stdcall vfn32() = 0; virtual void __stdcall vfn33() = 0; virtual void __stdcall vfn34() = 0; virtual void __stdcall vfn35() = 0;
    virtual void __stdcall vfn36() = 0; virtual void __stdcall vfn37() = 0; virtual void __stdcall vfn38() = 0; virtual void __stdcall vfn39() = 0;
    virtual void __stdcall vfn40() = 0; virtual void __stdcall vfn41() = 0; virtual void __stdcall vfn42() = 0; virtual void __stdcall vfn43() = 0;
    virtual void __stdcall vfn44() = 0; virtual void __stdcall vfn45() = 0; virtual void __stdcall vfn46() = 0; virtual void __stdcall vfn47() = 0;
    virtual void __stdcall vfn48() = 0; virtual void __stdcall vfn49() = 0; virtual void __stdcall vfn50() = 0; virtual void __stdcall vfn51() = 0;
    virtual void __stdcall vfn52() = 0; virtual void __stdcall vfn53() = 0; virtual void __stdcall vfn54() = 0; virtual void __stdcall vfn55() = 0;
    virtual void __stdcall vfn56() = 0; virtual void __stdcall vfn57() = 0; virtual void __stdcall vfn58() = 0; virtual void __stdcall vfn59() = 0;
    virtual void __stdcall vfn60() = 0; virtual void __stdcall vfn61() = 0; virtual void __stdcall vfn62() = 0; virtual void __stdcall vfn63() = 0;
    virtual void __stdcall vfn64() = 0; virtual void __stdcall vfn65() = 0; virtual void __stdcall vfn66() = 0; virtual void __stdcall vfn67() = 0;
    virtual void __stdcall vfn68() = 0; virtual void __stdcall vfn69() = 0; virtual void __stdcall vfn70() = 0; virtual void __stdcall vfn71() = 0;
    virtual void __stdcall vfn72() = 0; virtual void __stdcall vfn73() = 0; virtual void __stdcall vfn74() = 0; virtual void __stdcall vfn75() = 0;
    virtual void __stdcall vfn76() = 0; virtual void __stdcall vfn77() = 0; virtual void __stdcall vfn78() = 0; virtual void __stdcall vfn79() = 0;
    virtual void __stdcall vfn80() = 0; virtual void __stdcall vfn81() = 0; virtual void __stdcall vfn82() = 0; virtual void __stdcall vfn83() = 0;
    virtual void __stdcall vfn84() = 0; virtual void __stdcall vfn85() = 0; virtual void __stdcall vfn86() = 0; virtual void __stdcall vfn87() = 0;
    virtual void __stdcall vfn88() = 0; virtual void __stdcall vfn89() = 0; virtual void __stdcall vfn90() = 0; virtual void __stdcall vfn91() = 0;
    virtual void __stdcall vfn92() = 0; virtual void __stdcall vfn93() = 0; virtual void __stdcall vfn94() = 0; virtual void __stdcall vfn95() = 0;
    virtual void __stdcall vfn96() = 0; virtual void __stdcall vfn97() = 0; virtual void __stdcall vfn98() = 0; virtual void __stdcall vfn99() = 0;
    virtual int32_t __stdcall SetStreamSource(uint32_t StreamNumber, void* pStreamData, uint32_t OffsetInBytes, uint32_t Stride) = 0;
};

struct AuroraRendererD3D9 {
    uint32_t pad[0x5e8 / 4];
    IDirect3DDevice9* m_pDevice;
};

struct StreamDesc {
    uint32_t stride;
    uint32_t flags;
};

extern uint32_t g_nStreamBase;
extern AuroraRendererD3D9* g_pRenderer;

extern void __cdecl je_render_005c9200(void* vb);
extern void* __cdecl je_render_005c7fe0(void* vb);
extern void __cdecl je_render_00596e00(int32_t hr, const char* file, int32_t line);

void __cdecl sub_005c9f20(StreamDesc desc, void* vb) {
    je_render_005c9200(vb);
    void* pStream = je_render_005c7fe0(vb);
    IDirect3DDevice9* dev = g_pRenderer->m_pDevice;
    uint32_t stream = g_nStreamBase;
    int32_t hr = dev->SetStreamSource(stream + 3, pStream, 0, desc.stride);
    je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x99);
}
