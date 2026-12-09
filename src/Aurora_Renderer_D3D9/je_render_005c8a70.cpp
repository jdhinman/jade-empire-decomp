// Function: je_render_005c8a70
// Address:  0x005c8a70 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:18:45.115Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8a70
/*
 * Notes:
 * DrawLightmappedGrass(void* pPosBuffer, void* pInstBuffer, uint32_t nInstStride, uint32_t nQuadCount) (0x005c8a70, 239 bytes) renders a batch of lightmapped grass quads using two Direct3D 9 vertex streams (a 12-byte position stream on stream 0 and a custom-stride attribute/lightmap stream on stream 1) in Aurora_Renderer_D3D9.cpp (aurdxcore.cpp).
 * 
 * Parameters & Globals:
 * - pPosBuffer, pInstBuffer (cdecl +0x4, +0x8): renderer vertex buffer handles resolved to IDirect3DVertexBuffer9* via ResolveVertexBuffer (0x005c7fe0).
 * - nInstStride (cdecl +0xc): byte stride for stream 1.
 * - nQuadCount (cdecl +0x10): number of grass quads (2 triangles per quad, passed as nQuadCount * 2 primitives).
 * - g_bTraceRenderCalls (0x0079e28c): debug trace toggle logging "  DrawLightmappedGrass()\n" via TraceRenderLog (0x00596ce0).
 * - g_pD3D9Context (0x0076ea40, m_pDevice at +0x5e8) and g_pD3D9Device (0x0076f4f8): IDirect3DDevice9 interface (DrawPrimitive at +0x144, SetStreamSource at +0x190).
 * 
 * Algorithm & Side Effects:
 * 1. Resolves both vertex buffer handles into pVB0 and pVB1 and optionally logs the draw trace string.
 * 2. Binds stream 0 (pVB0, stride 12) and stream 1 (pVB1, stride nInstStride) via g_pD3D9Context->m_pDevice->SetStreamSource, checking each HRESULT at Dx9_State.h line 0x99 (0x00596e00).
 * 3. Issues g_pD3D9Device->DrawPrimitive(D3DPT_TRIANGLELIST (4), 0, nQuadCount * 2) and checks the HRESULT at .\aurdxcore.cpp line 0x1a2e.
 * 4. Unbinds both vertex streams (0 and 1) to null on g_pD3D9Device.
 * 
 * Codegen Notes:
 * Storing each COM HRESULT in a local before calling Dx9CheckHResult keeps line/file arguments pushed after the vcall, and nQuadCount * 2 lowers to add edx,edx matching MSVC 7.1 /O2 codegen identically.
 */

struct IDirect3DVertexBuffer9;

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
    virtual void __stdcall Slot57();
    virtual void __stdcall Slot58();
    virtual void __stdcall Slot59();
    virtual void __stdcall Slot60();
    virtual void __stdcall Slot61();
    virtual void __stdcall Slot62();
    virtual void __stdcall Slot63();
    virtual void __stdcall Slot64();
    virtual void __stdcall Slot65();
    virtual void __stdcall Slot66();
    virtual void __stdcall Slot67();
    virtual void __stdcall Slot68();
    virtual void __stdcall Slot69();
    virtual void __stdcall Slot70();
    virtual void __stdcall Slot71();
    virtual void __stdcall Slot72();
    virtual void __stdcall Slot73();
    virtual void __stdcall Slot74();
    virtual void __stdcall Slot75();
    virtual void __stdcall Slot76();
    virtual void __stdcall Slot77();
    virtual void __stdcall Slot78();
    virtual void __stdcall Slot79();
    virtual void __stdcall Slot80();
    virtual int32_t __stdcall DrawPrimitive(uint32_t primType, uint32_t startVertex, uint32_t primCount);
    virtual void __stdcall Slot82();
    virtual void __stdcall Slot83();
    virtual void __stdcall Slot84();
    virtual void __stdcall Slot85();
    virtual void __stdcall Slot86();
    virtual void __stdcall Slot87();
    virtual void __stdcall Slot88();
    virtual void __stdcall Slot89();
    virtual void __stdcall Slot90();
    virtual void __stdcall Slot91();
    virtual void __stdcall Slot92();
    virtual void __stdcall Slot93();
    virtual void __stdcall Slot94();
    virtual void __stdcall Slot95();
    virtual void __stdcall Slot96();
    virtual void __stdcall Slot97();
    virtual void __stdcall Slot98();
    virtual void __stdcall Slot99();
    virtual int32_t __stdcall SetStreamSource(uint32_t streamNumber, IDirect3DVertexBuffer9* pStreamData, uint32_t offsetInBytes, uint32_t stride);
};

struct CD3D9RenderContext {
    uint8_t m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CD3D9RenderContext* g_pD3D9Context;
extern IDirect3DDevice9* g_pD3D9Device;
extern uint8_t g_bTraceRenderCalls;

extern "C" IDirect3DVertexBuffer9* ResolveVertexBuffer(void* pBufferHandle);
extern "C" void TraceRenderLog(const char* szMessage);
extern "C" void Dx9CheckHResult(int32_t hr, const char* szFile, int32_t nLine);

static inline void Dx9SetStreamSource(uint32_t nStream, IDirect3DVertexBuffer9* pVB, uint32_t nOffset, uint32_t nStride) {
    int32_t hr = g_pD3D9Context->m_pDevice->SetStreamSource(nStream, pVB, nOffset, nStride);
    Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);
}

void DrawLightmappedGrass(void* pPosBuffer, void* pInstBuffer, uint32_t nInstStride, uint32_t nQuadCount) {
    IDirect3DVertexBuffer9* pVB0 = ResolveVertexBuffer(pPosBuffer);
    IDirect3DVertexBuffer9* pVB1 = ResolveVertexBuffer(pInstBuffer);

    if (g_bTraceRenderCalls != 0) {
        TraceRenderLog("  DrawLightmappedGrass()\n");
    }

    Dx9SetStreamSource(0, pVB0, 0, 12);
    Dx9SetStreamSource(1, pVB1, 0, nInstStride);

    int32_t hr = g_pD3D9Device->DrawPrimitive(4, 0, nQuadCount * 2);
    Dx9CheckHResult(hr, ".\\aurdxcore.cpp", 0x1a2e);

    g_pD3D9Device->SetStreamSource(0, 0, 0, 0);
    g_pD3D9Device->SetStreamSource(1, 0, 0, 0);
}
