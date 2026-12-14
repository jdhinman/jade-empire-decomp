// Function: je_render_00611370
// Address:  0x00611370 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:17:44.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611370
/*
 * Notes:
 * FlushAndRestoreDx9State (0x00611370, 146 bytes) flushes the active rendering pass, emits a render state transition op, and restores a tracked Direct3D 9 render state to 1 while updating the engine's render state shadow cache.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl void).
 * - g_nInFlushPass (0x0076f88c): Global flag set to 1 during the pass flush and cleared to 0 immediately afterward.
 * - g_nStateIndex (0x00708cdc): Global D3DRENDERSTATETYPE index (sentinel 0x7fffffff if unmapped/invalid).
 * - g_pRenderContext (0x0076ea40): Pointer to the active DX9 render context holding IDirect3DDevice9* at offset +0x5e8.
 * - g_aRenderStateCache (0x0076ccb8): Array of cached D3D9 render state values indexed by D3DRENDERSTATETYPE.
 * 
 * Algorithm & Side Effects:
 * 1. Sets g_nInFlushPass = 1, calls SetPassMode(0) (0x005c88f0), retrieves the active render device via GetRenderDevice() (0x0059cb30), and invokes FlushPendingPass() (vtable +0xdc).
 * 2. Clears g_nInFlushPass = 0 and calls EmitRenderOp(0xE, 0, 0, 0, 0, 0) (0x005d2b70).
 * 3. Reads g_nStateIndex into esi. If equal to 0x7fffffff, logs an invalid-state diagnostic via ReportInvalidState(0x16, 2) (0x004a33d0) and returns.
 * 4. Otherwise calls IDirect3DDevice9::SetRenderState(nState, 1) (vtable +0xe4, __stdcall), checks the HRESULT via CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111) (0x00596e00), and records g_aRenderStateCache[nState] = 1.
 * 
 * Compiler & Codegen Notes:
 * - Only esi is saved across the call to hold g_nStateIndex; MSVC schedules g_nInFlushPass stores between argument pushes for SetPassMode and EmitRenderOp.
 */

#include "je_common.h"

class ID3DDevice9 {
public:
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08(); virtual void __stdcall V0C();
    virtual void __stdcall V10(); virtual void __stdcall V14(); virtual void __stdcall V18(); virtual void __stdcall V1C();
    virtual void __stdcall V20(); virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38(); virtual void __stdcall V3C();
    virtual void __stdcall V40(); virtual void __stdcall V44(); virtual void __stdcall V48(); virtual void __stdcall V4C();
    virtual void __stdcall V50(); virtual void __stdcall V54(); virtual void __stdcall V58(); virtual void __stdcall V5C();
    virtual void __stdcall V60(); virtual void __stdcall V64(); virtual void __stdcall V68(); virtual void __stdcall V6C();
    virtual void __stdcall V70(); virtual void __stdcall V74(); virtual void __stdcall V78(); virtual void __stdcall V7C();
    virtual void __stdcall V80(); virtual void __stdcall V84(); virtual void __stdcall V88(); virtual void __stdcall V8C();
    virtual void __stdcall V90(); virtual void __stdcall V94(); virtual void __stdcall V98(); virtual void __stdcall V9C();
    virtual void __stdcall VA0(); virtual void __stdcall VA4(); virtual void __stdcall VA8(); virtual void __stdcall VAC();
    virtual void __stdcall VB0(); virtual void __stdcall VB4(); virtual void __stdcall VB8(); virtual void __stdcall VBC();
    virtual void __stdcall VC0(); virtual void __stdcall VC4(); virtual void __stdcall VC8(); virtual void __stdcall VCC();
    virtual void __stdcall VD0(); virtual void __stdcall VD4(); virtual void __stdcall VD8(); virtual void __stdcall VDC();
    virtual void __stdcall VE0();
    virtual long __stdcall SetRenderState(int nState, int nValue);
};

class CRenderDevice {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8();
    virtual void FlushPendingPass();
};

struct CRenderContext {
    unsigned char m_pad00[0x5E8];
    ID3DDevice9* m_pD3DDevice;
};

extern int g_nInFlushPass;
extern int g_nStateIndex;
extern CRenderContext* g_pRenderContext;
extern int g_aRenderStateCache[256];

extern void __cdecl SetPassMode(int nMode);
extern CRenderDevice* __cdecl GetRenderDevice();
extern void __cdecl EmitRenderOp(int nOp, int nA, int nB, int nC, int nD, int nE);
extern void __cdecl ReportInvalidState(int nCode, int nSeverity);
extern void __cdecl CheckDx9Result(long hr, const char* szFile, int nLine);

void __cdecl FlushAndRestoreDx9State() {
    g_nInFlushPass = 1;
    SetPassMode(0);
    GetRenderDevice()->FlushPendingPass();
    g_nInFlushPass = 0;
    EmitRenderOp(0xE, 0, 0, 0, 0, 0);

    int nState = g_nStateIndex;
    if (nState == 0x7fffffff) {
        ReportInvalidState(0x16, 2);
        return;
    }
    long hr = g_pRenderContext->m_pD3DDevice->SetRenderState(nState, 1);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = 1;
}
