// Function: je_render_00598f70
// Address:  0x00598f70 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:14:05.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598f70
/*
 * Notes:
 * ConfigureStencilMaskState (0x00598f70, 193 bytes) belongs to the LTI Direct3D 9 renderer state-management layer. It toggles hardware stencil masking and configures the stencil comparison mode for subsequent draw calls.
 * 
 * Parameters:
 * - int nStencilRef ([esp+0x4]): Stencil reference value forwarded to ApplyStencilReferenceMode (0x005ce9f0).
 * - bool bEnableMask ([esp+0x8]): Non-zero requests enabling stencil masking when hardware stencil support is available.
 * 
 * Algorithm and side effects:
 * 1. Checks bEnableMask first; if non-zero, calls IsStencilBufferSupported (0x0061d300).
 * 2. When both hold, looks up the D3D9 render-state enum from the logical state mapping table (0x00708d00). If it is not the sentinel 0x7fffffff, invokes IDirect3DDevice9::SetRenderState (vtable +0xe4) on g_pRenderDeviceContext->m_pD3DDevice (offset +0x5e8 in 0x0076ea40) with value 1, passes the HRESULT to CheckDx9CallResult (0x00596e00) with source file "..\\commoninclude\\Lti\\Dx9_State.h" and line 111 (0x6f), and updates the cached state array at 0x0076ccb8. It then calls ApplyStencilReferenceMode(12, nStencilRef) and increments the state-change counter at 0x0076ec64.
 * 3. Otherwise it performs the mirrored disable path: sets the mapped render state to 0 (when != 0x7fffffff), calls ApplyStencilReferenceMode(4, nStencilRef), and increments the counter.
 * 
 * Compiler notes:
 * Force-inlining the logical-to-D3D9 lookup helper with a local nDxState holds the state ID directly in esi across the SetRenderState and error-check calls, reproducing both branches and early-return epilogues with zero stack delta.
 */

class IDirect3DDevice9 {
public:
    virtual long __stdcall Method00();
    virtual long __stdcall Method01();
    virtual long __stdcall Method02();
    virtual long __stdcall Method03();
    virtual long __stdcall Method04();
    virtual long __stdcall Method05();
    virtual long __stdcall Method06();
    virtual long __stdcall Method07();
    virtual long __stdcall Method08();
    virtual long __stdcall Method09();
    virtual long __stdcall Method10();
    virtual long __stdcall Method11();
    virtual long __stdcall Method12();
    virtual long __stdcall Method13();
    virtual long __stdcall Method14();
    virtual long __stdcall Method15();
    virtual long __stdcall Method16();
    virtual long __stdcall Method17();
    virtual long __stdcall Method18();
    virtual long __stdcall Method19();
    virtual long __stdcall Method20();
    virtual long __stdcall Method21();
    virtual long __stdcall Method22();
    virtual long __stdcall Method23();
    virtual long __stdcall Method24();
    virtual long __stdcall Method25();
    virtual long __stdcall Method26();
    virtual long __stdcall Method27();
    virtual long __stdcall Method28();
    virtual long __stdcall Method29();
    virtual long __stdcall Method30();
    virtual long __stdcall Method31();
    virtual long __stdcall Method32();
    virtual long __stdcall Method33();
    virtual long __stdcall Method34();
    virtual long __stdcall Method35();
    virtual long __stdcall Method36();
    virtual long __stdcall Method37();
    virtual long __stdcall Method38();
    virtual long __stdcall Method39();
    virtual long __stdcall Method40();
    virtual long __stdcall Method41();
    virtual long __stdcall Method42();
    virtual long __stdcall Method43();
    virtual long __stdcall Method44();
    virtual long __stdcall Method45();
    virtual long __stdcall Method46();
    virtual long __stdcall Method47();
    virtual long __stdcall Method48();
    virtual long __stdcall Method49();
    virtual long __stdcall Method50();
    virtual long __stdcall Method51();
    virtual long __stdcall Method52();
    virtual long __stdcall Method53();
    virtual long __stdcall Method54();
    virtual long __stdcall Method55();
    virtual long __stdcall Method56();
    virtual long __stdcall SetRenderState(unsigned int nState, unsigned int nValue);
};

struct CRenderDeviceContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern int g_aDx9RenderStateMap[64];
extern CRenderDeviceContext* g_pRenderDeviceContext;
extern unsigned int g_aRenderStateCache[256];
extern int g_nStencilStateChangeCount;

extern int __cdecl IsStencilBufferSupported();
extern void __cdecl CheckDx9CallResult(long hr, const char* szFile, int nLine);
extern void __cdecl ApplyStencilReferenceMode(int nMode, int nRefValue);

static __forceinline void SetCachedDx9RenderState(int nLogicalState, unsigned int nValue) {
    int nDxState = g_aDx9RenderStateMap[nLogicalState];
    if (nDxState != 0x7fffffff) {
        long hr = g_pRenderDeviceContext->m_pD3DDevice->SetRenderState(nDxState, nValue);
        CheckDx9CallResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[nDxState] = nValue;
    }
}

void __cdecl ConfigureStencilMaskState(int nStencilRef, bool bEnableMask) {
    if (bEnableMask && IsStencilBufferSupported()) {
        SetCachedDx9RenderState(3, 1);
        ApplyStencilReferenceMode(12, nStencilRef);
        g_nStencilStateChangeCount++;
        return;
    }
    SetCachedDx9RenderState(3, 0);
    ApplyStencilReferenceMode(4, nStencilRef);
    g_nStencilStateChangeCount++;
}
