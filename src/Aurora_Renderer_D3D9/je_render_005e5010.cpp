// Function: je_render_005e5010
// Address:  0x005e5010 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:57:13.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5010
/*
 * Notes:
 * Dx9SetStencilOps(int32_t nFailOp, int32_t nZFailOp, int32_t nPassOp) (0x005e5010, 236 bytes) is a Direct3D 9 render-state wrapper in Aurora_Renderer_D3D9.cpp (originating from ..\commoninclude\Lti\Dx9_State.h) that lazily updates the three D3D9 stencil operations when their mapped values differ from cached state.
 * 
 * Parameters & Globals:
 * - nFailOp, nZFailOp, nPassOp (cdecl stack +0x4, +0x8, +0xc): engine stencil-op enum indices mapped through g_StencilOpTable (0x00708d9c) into D3DSTENCILOP constants.
 * - g_pD3D9Context (0x0076ea40): renderer context whose IDirect3DDevice9* m_pDevice lives at offset +0x5e8; SetRenderState is COM vtable slot 57 (+0xe4, __stdcall).
 * - g_CachedStencilFail / ZFail / Pass (0x0075d0f8, 0x0075d0fc, 0x0075d100): high-level cached render-state shadow words checked before issuing device calls.
 * - g_AppliedStencilFail / ZFail / Pass (0x0076cd8c, 0x0076cd90, 0x0076cd94): low-level applied device state shadow updated inside the inline render-state setter.
 * 
 * Algorithm & Side Effects:
 * For each of D3DRS_STENCILFAIL (0x35), D3DRS_STENCILZFAIL (0x36), and D3DRS_STENCILPASS (0x37), looks up g_StencilOpTable[op] and compares against the corresponding cached shadow slot. On mismatch, calls m_pDevice->SetRenderState(state, value), validates the returned HRESULT via Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111) (0x00596e00), writes the applied shadow slot, and reloads g_StencilOpTable[op] into the cached shadow slot.
 * 
 * Codegen Notes:
 * Storing the SetRenderState HRESULT in a local before calling Dx9CheckHResult ensures MSVC 7.1 pushes the line number (0x6f) and file string after the COM vcall rather than hoisting them before it; keeping g_StencilOpTable non-const reproduces the post-call table reload into edx.
 */

struct IDirect3DDevice9 {
    virtual void __stdcall Slot00();
    virtual void __stdcall Slot01();
    virtual void __stdcall Slot02();
    virtual void __stdcall Slot03();
    virtual void __stdcall Slot04();
    virtual void __stdcall Slot05();
    virtual void __stdcall Slot06();
    virtual void __stdcall Slot07();
    virtual void __stdcall Slot08();
    virtual void __stdcall Slot09();
    virtual void __stdcall Slot10();
    virtual void __stdcall Slot11();
    virtual void __stdcall Slot12();
    virtual void __stdcall Slot13();
    virtual void __stdcall Slot14();
    virtual void __stdcall Slot15();
    virtual void __stdcall Slot16();
    virtual void __stdcall Slot17();
    virtual void __stdcall Slot18();
    virtual void __stdcall Slot19();
    virtual void __stdcall Slot20();
    virtual void __stdcall Slot21();
    virtual void __stdcall Slot22();
    virtual void __stdcall Slot23();
    virtual void __stdcall Slot24();
    virtual void __stdcall Slot25();
    virtual void __stdcall Slot26();
    virtual void __stdcall Slot27();
    virtual void __stdcall Slot28();
    virtual void __stdcall Slot29();
    virtual void __stdcall Slot30();
    virtual void __stdcall Slot31();
    virtual void __stdcall Slot32();
    virtual void __stdcall Slot33();
    virtual void __stdcall Slot34();
    virtual void __stdcall Slot35();
    virtual void __stdcall Slot36();
    virtual void __stdcall Slot37();
    virtual void __stdcall Slot38();
    virtual void __stdcall Slot39();
    virtual void __stdcall Slot40();
    virtual void __stdcall Slot41();
    virtual void __stdcall Slot42();
    virtual void __stdcall Slot43();
    virtual void __stdcall Slot44();
    virtual void __stdcall Slot45();
    virtual void __stdcall Slot46();
    virtual void __stdcall Slot47();
    virtual void __stdcall Slot48();
    virtual void __stdcall Slot49();
    virtual void __stdcall Slot50();
    virtual void __stdcall Slot51();
    virtual void __stdcall Slot52();
    virtual void __stdcall Slot53();
    virtual void __stdcall Slot54();
    virtual void __stdcall Slot55();
    virtual void __stdcall Slot56();
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value);
};

struct CD3D9RenderContext {
    uint8_t m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CD3D9RenderContext* g_pD3D9Context;
extern uint32_t g_StencilOpTable[];
extern uint32_t g_CachedStencilFail;
extern uint32_t g_CachedStencilZFail;
extern uint32_t g_CachedStencilPass;
extern uint32_t g_AppliedStencilFail;
extern uint32_t g_AppliedStencilZFail;
extern uint32_t g_AppliedStencilPass;

extern "C" void Dx9CheckHResult(int32_t hr, const char* szFile, int32_t nLine);

static inline void Dx9ApplyRenderState(uint32_t state, uint32_t value, uint32_t& appliedSlot) {
    int32_t hr = g_pD3D9Context->m_pDevice->SetRenderState(state, value);
    Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    appliedSlot = value;
}

void Dx9SetStencilOps(int32_t nFailOp, int32_t nZFailOp, int32_t nPassOp) {
    if (g_StencilOpTable[nFailOp] != g_CachedStencilFail) {
        Dx9ApplyRenderState(0x35, g_StencilOpTable[nFailOp], g_AppliedStencilFail);
        g_CachedStencilFail = g_StencilOpTable[nFailOp];
    }
    if (g_StencilOpTable[nZFailOp] != g_CachedStencilZFail) {
        Dx9ApplyRenderState(0x36, g_StencilOpTable[nZFailOp], g_AppliedStencilZFail);
        g_CachedStencilZFail = g_StencilOpTable[nZFailOp];
    }
    if (g_StencilOpTable[nPassOp] != g_CachedStencilPass) {
        Dx9ApplyRenderState(0x37, g_StencilOpTable[nPassOp], g_AppliedStencilPass);
        g_CachedStencilPass = g_StencilOpTable[nPassOp];
    }
}
