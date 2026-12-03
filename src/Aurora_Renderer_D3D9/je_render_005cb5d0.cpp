// Function: je_render_005cb5d0
// Address:  0x005cb5d0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:32:28.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb5d0
/*
 * Notes:
 * This Direct3D9 rendering helper draws a streamed vertex buffer with a 16-byte vertex stride (0x10). On its first invocation it performs a guarded static local initialization. For each draw call it computes the primitive count from nMode and nVerts, locks/prepares vertex buffer handle a2 on g_pD3DMgr, optionally emits a D3D trace log when g_bTrace is non-zero, and binds stream 0 via IDirect3DDevice9::SetStreamSource(0, pVB, 0, 16) (vtable +0x190, checked via CheckHR at line 0x99). After flushing D3D manager and shader state, it issues IDirect3DDevice9::DrawPrimitive (vtable +0x144, checked at line 0x16f3) using the lookup table g_aPrimTypes[nMode].
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct ID3DDevice {
    virtual int32_t __stdcall V00() = 0;
    virtual int32_t __stdcall V04() = 0;
    virtual int32_t __stdcall V08() = 0;
    virtual int32_t __stdcall V0C() = 0;
    virtual int32_t __stdcall V10() = 0;
    virtual int32_t __stdcall V14() = 0;
    virtual int32_t __stdcall V18() = 0;
    virtual int32_t __stdcall V1C() = 0;
    virtual int32_t __stdcall V20() = 0;
    virtual int32_t __stdcall V24() = 0;
    virtual int32_t __stdcall V28() = 0;
    virtual int32_t __stdcall V2C() = 0;
    virtual int32_t __stdcall V30() = 0;
    virtual int32_t __stdcall V34() = 0;
    virtual int32_t __stdcall V38() = 0;
    virtual int32_t __stdcall V3C() = 0;
    virtual int32_t __stdcall V40() = 0;
    virtual int32_t __stdcall V44() = 0;
    virtual int32_t __stdcall V48() = 0;
    virtual int32_t __stdcall V4C() = 0;
    virtual int32_t __stdcall V50() = 0;
    virtual int32_t __stdcall V54() = 0;
    virtual int32_t __stdcall V58() = 0;
    virtual int32_t __stdcall V5C() = 0;
    virtual int32_t __stdcall V60() = 0;
    virtual int32_t __stdcall V64() = 0;
    virtual int32_t __stdcall V68() = 0;
    virtual int32_t __stdcall V6C() = 0;
    virtual int32_t __stdcall V70() = 0;
    virtual int32_t __stdcall V74() = 0;
    virtual int32_t __stdcall V78() = 0;
    virtual int32_t __stdcall V7C() = 0;
    virtual int32_t __stdcall V80() = 0;
    virtual int32_t __stdcall V84() = 0;
    virtual int32_t __stdcall V88() = 0;
    virtual int32_t __stdcall V8C() = 0;
    virtual int32_t __stdcall V90() = 0;
    virtual int32_t __stdcall V94() = 0;
    virtual int32_t __stdcall V98() = 0;
    virtual int32_t __stdcall V9C() = 0;
    virtual int32_t __stdcall VA0() = 0;
    virtual int32_t __stdcall VA4() = 0;
    virtual int32_t __stdcall VA8() = 0;
    virtual int32_t __stdcall VAC() = 0;
    virtual int32_t __stdcall VB0() = 0;
    virtual int32_t __stdcall VB4() = 0;
    virtual int32_t __stdcall VB8() = 0;
    virtual int32_t __stdcall VBC() = 0;
    virtual int32_t __stdcall VC0() = 0;
    virtual int32_t __stdcall VC4() = 0;
    virtual int32_t __stdcall VC8() = 0;
    virtual int32_t __stdcall VCC() = 0;
    virtual int32_t __stdcall VD0() = 0;
    virtual int32_t __stdcall VD4() = 0;
    virtual int32_t __stdcall VD8() = 0;
    virtual int32_t __stdcall VDC() = 0;
    virtual int32_t __stdcall VE0() = 0;
    virtual int32_t __stdcall VE4() = 0;
    virtual int32_t __stdcall VE8() = 0;
    virtual int32_t __stdcall VEC() = 0;
    virtual int32_t __stdcall VF0() = 0;
    virtual int32_t __stdcall VF4() = 0;
    virtual int32_t __stdcall VF8() = 0;
    virtual int32_t __stdcall VFC() = 0;
    virtual int32_t __stdcall V100() = 0;
    virtual int32_t __stdcall V104() = 0;
    virtual int32_t __stdcall V108() = 0;
    virtual int32_t __stdcall V10C() = 0;
    virtual int32_t __stdcall V110() = 0;
    virtual int32_t __stdcall V114() = 0;
    virtual int32_t __stdcall V118() = 0;
    virtual int32_t __stdcall V11C() = 0;
    virtual int32_t __stdcall V120() = 0;
    virtual int32_t __stdcall V124() = 0;
    virtual int32_t __stdcall V128() = 0;
    virtual int32_t __stdcall V12C() = 0;
    virtual int32_t __stdcall V130() = 0;
    virtual int32_t __stdcall V134() = 0;
    virtual int32_t __stdcall V138() = 0;
    virtual int32_t __stdcall V13C() = 0;
    virtual int32_t __stdcall V140() = 0;
    virtual int32_t __stdcall DrawPrimitive(int32_t nPrimType, int32_t nStart, int32_t nPrimCount) = 0;
    virtual int32_t __stdcall V148() = 0;
    virtual int32_t __stdcall V14C() = 0;
    virtual int32_t __stdcall V150() = 0;
    virtual int32_t __stdcall V154() = 0;
    virtual int32_t __stdcall V158() = 0;
    virtual int32_t __stdcall V15C() = 0;
    virtual int32_t __stdcall V160() = 0;
    virtual int32_t __stdcall V164() = 0;
    virtual int32_t __stdcall V168() = 0;
    virtual int32_t __stdcall V16C() = 0;
    virtual int32_t __stdcall V170() = 0;
    virtual int32_t __stdcall V174() = 0;
    virtual int32_t __stdcall V178() = 0;
    virtual int32_t __stdcall V17C() = 0;
    virtual int32_t __stdcall V180() = 0;
    virtual int32_t __stdcall V184() = 0;
    virtual int32_t __stdcall V188() = 0;
    virtual int32_t __stdcall V18C() = 0;
    virtual int32_t __stdcall SetStreamSource(int32_t nStream, int32_t pVB, int32_t nOffset, int32_t nStride) = 0;
};

struct CD3DMgr {
    char m_pad0[0x5e8];
    ID3DDevice* m_pDevice5E8;

    void PrepareVB(int32_t a4);
    int32_t GetVB(int32_t a4);
    void FlushState();
};

extern CD3DMgr* g_pD3DMgr;
extern ID3DDevice* g_pD3DDevice;
extern uint8_t g_bTrace;
extern int32_t g_aPrimTypes[16];

extern int32_t __cdecl InitStaticState();
extern int32_t __cdecl CalcPrimCount(int32_t nMode, int32_t nVerts);
extern void __cdecl TraceLog(const char* szMsg);
extern void __cdecl CheckHR(int32_t hr, const char* szFile, int32_t nLine);
extern void __cdecl UpdateShaderState();

void __cdecl DrawStreamedPrims(int32_t nMode, int32_t a2, int32_t nVerts) {
    static int32_t s_nInit = InitStaticState();
    int32_t nPrimCount = CalcPrimCount(nMode, nVerts);
    g_pD3DMgr->PrepareVB(a2);
    int32_t pVB = g_pD3DMgr->GetVB(a2);
    if (g_bTrace != 0) {
        TraceLog("SetStreamSource");
    }
    int32_t hr = g_pD3DMgr->m_pDevice5E8->SetStreamSource(0, pVB, 0, 0x10);
    CheckHR(hr, "d3d.cpp", 0x99);
    g_pD3DMgr->FlushState();
    UpdateShaderState();
    int32_t hr2 = g_pD3DDevice->DrawPrimitive(g_aPrimTypes[nMode], 0, nPrimCount);
    CheckHR(hr2, "d3d.cpp", 0x16f3);
}
