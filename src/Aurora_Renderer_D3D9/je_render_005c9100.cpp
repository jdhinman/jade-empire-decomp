// Function: je_render_005c9100
// Address:  0x005c9100 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:07:59.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9100
/*
 * Notes:
 * RenderDrawPrimitive (0x005c9100, 246 bytes) is a __cdecl Direct3D 9 rendering helper that binds a 12-byte-stride vertex buffer (position-only XYZ float3) and submits a non-indexed DrawPrimitive call. On first execution it lazily caches a static local IDirect3DDevice9* via GetD3DDevice() (0x0063dbd0) protected by an MSVC guard-bit EH frame. It computes nPrimCount via ComputePrimCount(nIndex, nArg2) (0x005c7c70), flushes pending render state (0x005c8be0), resolves the D3D vertex buffer handle from g_pBufferMgr->GetBuffer(nBufId) (0x0063cec0), optionally logs when g_bTraceEnabled is non-zero, binds stream 0 at offset 0 with stride 12 through g_pRenderer->m_pD3DDev->SetStreamSource (+0x190) checking HRESULT at line 0x99, and calls s_pDev->DrawPrimitive (+0x144) with g_arrPrimTypes[nIndex], nStartVertex, and nPrimCount checking HRESULT at line 0x2c34. Modders injecting custom vertex formats into this draw path must note the hardcoded 12-byte vertex stride.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct ID3DDevice9 {
    virtual void __stdcall V00(); virtual void __stdcall V01(); virtual void __stdcall V02(); virtual void __stdcall V03();
    virtual void __stdcall V04(); virtual void __stdcall V05(); virtual void __stdcall V06(); virtual void __stdcall V07();
    virtual void __stdcall V08(); virtual void __stdcall V09(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22(); virtual void __stdcall V23();
    virtual void __stdcall V24(); virtual void __stdcall V25(); virtual void __stdcall V26(); virtual void __stdcall V27();
    virtual void __stdcall V28(); virtual void __stdcall V29(); virtual void __stdcall V30(); virtual void __stdcall V31();
    virtual void __stdcall V32(); virtual void __stdcall V33(); virtual void __stdcall V34(); virtual void __stdcall V35();
    virtual void __stdcall V36(); virtual void __stdcall V37(); virtual void __stdcall V38(); virtual void __stdcall V39();
    virtual void __stdcall V40(); virtual void __stdcall V41(); virtual void __stdcall V42(); virtual void __stdcall V43();
    virtual void __stdcall V44(); virtual void __stdcall V45(); virtual void __stdcall V46(); virtual void __stdcall V47();
    virtual void __stdcall V48(); virtual void __stdcall V49(); virtual void __stdcall V50(); virtual void __stdcall V51();
    virtual void __stdcall V52(); virtual void __stdcall V53(); virtual void __stdcall V54(); virtual void __stdcall V55();
    virtual void __stdcall V56(); virtual void __stdcall V57(); virtual void __stdcall V58(); virtual void __stdcall V59();
    virtual void __stdcall V60(); virtual void __stdcall V61(); virtual void __stdcall V62(); virtual void __stdcall V63();
    virtual void __stdcall V64(); virtual void __stdcall V65(); virtual void __stdcall V66(); virtual void __stdcall V67();
    virtual void __stdcall V68(); virtual void __stdcall V69(); virtual void __stdcall V70(); virtual void __stdcall V71();
    virtual void __stdcall V72(); virtual void __stdcall V73(); virtual void __stdcall V74(); virtual void __stdcall V75();
    virtual void __stdcall V76(); virtual void __stdcall V77(); virtual void __stdcall V78(); virtual void __stdcall V79();
    virtual void __stdcall V80();
    virtual int32_t __stdcall DrawPrimitive(int32_t nPrimType, int32_t nStartVertex, int32_t nPrimCount);
    virtual void __stdcall V82(); virtual void __stdcall V83(); virtual void __stdcall V84(); virtual void __stdcall V85();
    virtual void __stdcall V86(); virtual void __stdcall V87(); virtual void __stdcall V88(); virtual void __stdcall V89();
    virtual void __stdcall V90(); virtual void __stdcall V91(); virtual void __stdcall V92(); virtual void __stdcall V93();
    virtual void __stdcall V94(); virtual void __stdcall V95(); virtual void __stdcall V96(); virtual void __stdcall V97();
    virtual void __stdcall V98(); virtual void __stdcall V99();
    virtual int32_t __stdcall SetStreamSource(int32_t nStream, void* pVB, int32_t nOffset, int32_t nStride);
};

struct CRenderer {
    char m_pad0[0x5e8];
    ID3DDevice9* m_pD3DDev;
};

struct CBufferMgr {
    void* GetBuffer(int32_t nId);
};

extern CRenderer* g_pRenderer;
extern CBufferMgr* g_pBufferMgr;
extern uint8_t g_bTraceEnabled;
extern int32_t g_arrPrimTypes[];

ID3DDevice9* GetD3DDevice();
int32_t ComputePrimCount(int32_t nIndex, int32_t nArg2);
void FlushRenderState();
void TraceLog(const char* szMsg);
void CheckHR(int32_t hr, const char* szFile, int32_t nLine);

void RenderDrawPrimitive(int32_t nIndex, int32_t nBufId, int32_t nArg2, int32_t nStartVertex) {
    static ID3DDevice9* s_pDev = GetD3DDevice();
    int32_t nPrimCount = ComputePrimCount(nIndex, nArg2);
    FlushRenderState();
    void* pVB = g_pBufferMgr->GetBuffer(nBufId);
    if (g_bTraceEnabled != 0) {
        TraceLog("SetStreamSource");
    }
    int32_t hr = g_pRenderer->m_pD3DDev->SetStreamSource(0, pVB, 0, 12);
    CheckHR(hr, "d3d.cpp", 0x99);
    int32_t hr2 = s_pDev->DrawPrimitive(g_arrPrimTypes[nIndex], nStartVertex, nPrimCount);
    CheckHR(hr2, "d3d.cpp", 0x2c34);
}
