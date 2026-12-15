// Function: je_render_005ca470
// Address:  0x005ca470 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:34:00.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca470
/*
 * Notes:
 * RenderObjectsVTCQuad() in Aurora_Renderer_D3D9.cpp (.\aurdxcore.cpp line 0xce1, Dx9_State.h line 0x99), the D3D9 quad-batch renderer for Vertex+TexCoord+Color (24-byte stride) quads in the BioWare Aurora renderer.
 * 
 * Signature & Parameters:
 * - __cdecl free function taking (void* pVertices, int nNumVertices).
 * - Returns void; early-exits when nNumVertices == 0.
 * 
 * Key Globals & COM Interfaces:
 * - Function-local static CDxQuadVertexPool* s_pVertexPool initialized once via GetQuadVertexPool() under MSVC 7.1 SEH guard (guard bit 0x1, EH state 0/0xffffffff).
 * - g_pDxState->m_pD3DDevice (offset +0x5e8): IDirect3DDevice9* used for SetStreamSource (vtable+0x190, stream 0, stride 0x18).
 * - g_pDxPipeline: CDxRenderPipeline* whose ApplyState() flushes pipeline state before drawing.
 * - g_bLogRenderCalls: debug trace toggle logging "  RenderObjectsVTCQuad()\n".
 * - g_pD3DDevice: IDirect3DDevice9* used for DrawIndexedPrimitive (vtable+0x148, D3DPT_TRIANGLELIST=4).
 * 
 * Algorithm & Codegen:
 * 1. Lazily initializes s_pVertexPool once.
 * 2. If nNumVertices != 0, prepares and binds the 24-byte-stride vertex buffer via SetStreamSource (checked against Dx9_State.h:153), flushes render state, and clamps nNumVertices to 60000 (0xea60).
 * 3. Optionally logs the call, binds the quad index buffer for nNumVertices / 4 quads, and draws nNumVertices / 2 triangles via DrawIndexedPrimitive (checked against aurdxcore.cpp:3297).
 */

class IDirect3DVertexBuffer9;

class IDirect3DDevice9 {
public:
    virtual int __stdcall VFunc00() = 0;
    virtual int __stdcall VFunc01() = 0;
    virtual int __stdcall VFunc02() = 0;
    virtual int __stdcall VFunc03() = 0;
    virtual int __stdcall VFunc04() = 0;
    virtual int __stdcall VFunc05() = 0;
    virtual int __stdcall VFunc06() = 0;
    virtual int __stdcall VFunc07() = 0;
    virtual int __stdcall VFunc08() = 0;
    virtual int __stdcall VFunc09() = 0;
    virtual int __stdcall VFunc10() = 0;
    virtual int __stdcall VFunc11() = 0;
    virtual int __stdcall VFunc12() = 0;
    virtual int __stdcall VFunc13() = 0;
    virtual int __stdcall VFunc14() = 0;
    virtual int __stdcall VFunc15() = 0;
    virtual int __stdcall VFunc16() = 0;
    virtual int __stdcall VFunc17() = 0;
    virtual int __stdcall VFunc18() = 0;
    virtual int __stdcall VFunc19() = 0;
    virtual int __stdcall VFunc20() = 0;
    virtual int __stdcall VFunc21() = 0;
    virtual int __stdcall VFunc22() = 0;
    virtual int __stdcall VFunc23() = 0;
    virtual int __stdcall VFunc24() = 0;
    virtual int __stdcall VFunc25() = 0;
    virtual int __stdcall VFunc26() = 0;
    virtual int __stdcall VFunc27() = 0;
    virtual int __stdcall VFunc28() = 0;
    virtual int __stdcall VFunc29() = 0;
    virtual int __stdcall VFunc30() = 0;
    virtual int __stdcall VFunc31() = 0;
    virtual int __stdcall VFunc32() = 0;
    virtual int __stdcall VFunc33() = 0;
    virtual int __stdcall VFunc34() = 0;
    virtual int __stdcall VFunc35() = 0;
    virtual int __stdcall VFunc36() = 0;
    virtual int __stdcall VFunc37() = 0;
    virtual int __stdcall VFunc38() = 0;
    virtual int __stdcall VFunc39() = 0;
    virtual int __stdcall VFunc40() = 0;
    virtual int __stdcall VFunc41() = 0;
    virtual int __stdcall VFunc42() = 0;
    virtual int __stdcall VFunc43() = 0;
    virtual int __stdcall VFunc44() = 0;
    virtual int __stdcall VFunc45() = 0;
    virtual int __stdcall VFunc46() = 0;
    virtual int __stdcall VFunc47() = 0;
    virtual int __stdcall VFunc48() = 0;
    virtual int __stdcall VFunc49() = 0;
    virtual int __stdcall VFunc50() = 0;
    virtual int __stdcall VFunc51() = 0;
    virtual int __stdcall VFunc52() = 0;
    virtual int __stdcall VFunc53() = 0;
    virtual int __stdcall VFunc54() = 0;
    virtual int __stdcall VFunc55() = 0;
    virtual int __stdcall VFunc56() = 0;
    virtual int __stdcall VFunc57() = 0;
    virtual int __stdcall VFunc58() = 0;
    virtual int __stdcall VFunc59() = 0;
    virtual int __stdcall VFunc60() = 0;
    virtual int __stdcall VFunc61() = 0;
    virtual int __stdcall VFunc62() = 0;
    virtual int __stdcall VFunc63() = 0;
    virtual int __stdcall VFunc64() = 0;
    virtual int __stdcall VFunc65() = 0;
    virtual int __stdcall VFunc66() = 0;
    virtual int __stdcall VFunc67() = 0;
    virtual int __stdcall VFunc68() = 0;
    virtual int __stdcall VFunc69() = 0;
    virtual int __stdcall VFunc70() = 0;
    virtual int __stdcall VFunc71() = 0;
    virtual int __stdcall VFunc72() = 0;
    virtual int __stdcall VFunc73() = 0;
    virtual int __stdcall VFunc74() = 0;
    virtual int __stdcall VFunc75() = 0;
    virtual int __stdcall VFunc76() = 0;
    virtual int __stdcall VFunc77() = 0;
    virtual int __stdcall VFunc78() = 0;
    virtual int __stdcall VFunc79() = 0;
    virtual int __stdcall VFunc80() = 0;
    virtual int __stdcall VFunc81() = 0;
    virtual int __stdcall DrawIndexedPrimitive(int nType, int nBaseVertexIndex, unsigned int nMinVertexIndex, unsigned int nNumVertices, unsigned int nStartIndex, unsigned int nPrimCount) = 0;
    virtual int __stdcall VFunc83() = 0;
    virtual int __stdcall VFunc84() = 0;
    virtual int __stdcall VFunc85() = 0;
    virtual int __stdcall VFunc86() = 0;
    virtual int __stdcall VFunc87() = 0;
    virtual int __stdcall VFunc88() = 0;
    virtual int __stdcall VFunc89() = 0;
    virtual int __stdcall VFunc90() = 0;
    virtual int __stdcall VFunc91() = 0;
    virtual int __stdcall VFunc92() = 0;
    virtual int __stdcall VFunc93() = 0;
    virtual int __stdcall VFunc94() = 0;
    virtual int __stdcall VFunc95() = 0;
    virtual int __stdcall VFunc96() = 0;
    virtual int __stdcall VFunc97() = 0;
    virtual int __stdcall VFunc98() = 0;
    virtual int __stdcall VFunc99() = 0;
    virtual int __stdcall SetStreamSource(unsigned int nStreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int nOffsetInBytes, unsigned int nStride) = 0;
};

class CDxQuadVertexPool {
public:
    void PrepareVertices(void* pVertices);
    IDirect3DVertexBuffer9* GetVertexBuffer(void* pVertices);
};

class CDxStateManager {
public:
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

class CDxRenderPipeline {
public:
    void ApplyState();
};

extern CDxQuadVertexPool* __cdecl GetQuadVertexPool();
extern void __cdecl CheckDxResult(int hr, const char* szFile, int nLine);
extern void __cdecl PrepareQuadRenderState();
extern void __cdecl LogRenderCall(const char* szMessage);
extern void __cdecl BindQuadIndexBuffer(int nQuadCount);

extern CDxStateManager* g_pDxState;
extern CDxRenderPipeline* g_pDxPipeline;
extern unsigned char g_bLogRenderCalls;
extern IDirect3DDevice9* g_pD3DDevice;

void __cdecl RenderObjectsVTCQuad(void* pVertices, int nNumVertices) {
    static CDxQuadVertexPool* s_pVertexPool = GetQuadVertexPool();

    if (nNumVertices != 0) {
        s_pVertexPool->PrepareVertices(pVertices);
        IDirect3DVertexBuffer9* pVB = s_pVertexPool->GetVertexBuffer(pVertices);
        int hr = g_pDxState->m_pD3DDevice->SetStreamSource(0, pVB, 0, 0x18);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);

        g_pDxPipeline->ApplyState();
        PrepareQuadRenderState();

        if (nNumVertices > 60000) {
            nNumVertices = 60000;
        }

        if (g_bLogRenderCalls != 0) {
            LogRenderCall("  RenderObjectsVTCQuad()\n");
        }

        BindQuadIndexBuffer(nNumVertices / 4);

        hr = g_pD3DDevice->DrawIndexedPrimitive(4, 0, 0, nNumVertices, 0, nNumVertices / 2);
        CheckDxResult(hr, ".\\aurdxcore.cpp", 0xce1);
    }
}
