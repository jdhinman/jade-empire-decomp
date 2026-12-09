// Function: je_render_005ca5a0
// Address:  0x005ca5a0 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:07:54.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca5a0
/*
 * Notes:
 * Generates a 16-bit two-triangle-per-quad index list for a batch of quad vertices (clamped to 60,000 vertices) and renders the batch via `IDirect3DDevice9::DrawIndexedPrimitiveUP`.
 * 
 * Subsystem & Role:
 * Part of the Aurora Direct3D 9 core renderer (`DrawQuadPrimitiveBatch` in `.\\aurdxcore.cpp`). Converts a flat array of 24-byte (`0x18`) quad vertices into indexed triangles (`D3DPT_TRIANGLELIST` = 4, `D3DFMT_INDEX16` = 101 / `0x65`) using a shared static index buffer.
 * 
 * Parameters & Globals:
 * - `pVertices` (`const void*`): pointer to vertex array with stride 24 bytes (`0x18`).
 * - `nVertexCount` (`int`): total quad vertex count (4 vertices per quad; clamped to `60000` / `0xea60`).
 * - Globals: `g_pQuadShader` (`0x76fa18`), `g_pD3DDevice` (`0x76f4f8`, `DrawIndexedPrimitiveUP` at vtable `+0x150`), `g_aQuadIndexBuffer[]` (`0x76fbb8`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nVertexCount == 0`.
 * 2. Binds `g_pQuadShader` (`0x63e500`), calls `PrepareQuadRenderState()` (`0x5c8be0`), and clamps `nVertexCount` to `60000`.
 * 3. Loops `unsigned short v = 0` to `(unsigned short)nVertexCount` in steps of 4, emitting 6 indices per quad (`v, v+1, v+2, v, v+2, v+3`) into `g_aQuadIndexBuffer`.
 * 4. Calls `DrawIndexedPrimitiveUP(4, 0, nVertexCount, nVertexCount / 2, g_aQuadIndexBuffer, 0x65, pVertices, 0x18)` and validates the returned `HRESULT` via `CheckD3DResult(hr, ".\\aurdxcore.cpp", 0xd05)` (`0x596e00`).
 * 
 * Edge Cases & Invariants:
 * - Clamping at 60,000 vertices prevents overflowing the 16-bit index space (`65535`) and the static index buffer.
 * 
 * Compiler Codegen:
 * MSVC 7.1 tracks `v + 2` in `ecx` so `v`, `v+1`, `v+2`, `v+3` are computed with single-byte `lea` offsets (`[ecx-2]`, `[ecx-1]`, `ecx`, `[ecx+1]`) and lowers `nVertexCount / 2` to `cdq; sub eax, edx; sar eax, 1`.
 */

struct CQuadShaderProgram {
    void Bind();
};

struct ID3DDevice9Stub {
    virtual long __stdcall V00() = 0; virtual long __stdcall V04() = 0; virtual long __stdcall V08() = 0; virtual long __stdcall V0C() = 0;
    virtual long __stdcall V10() = 0; virtual long __stdcall V14() = 0; virtual long __stdcall V18() = 0; virtual long __stdcall V1C() = 0;
    virtual long __stdcall V20() = 0; virtual long __stdcall V24() = 0; virtual long __stdcall V28() = 0; virtual long __stdcall V2C() = 0;
    virtual long __stdcall V30() = 0; virtual long __stdcall V34() = 0; virtual long __stdcall V38() = 0; virtual long __stdcall V3C() = 0;
    virtual long __stdcall V40() = 0; virtual long __stdcall V44() = 0; virtual long __stdcall V48() = 0; virtual long __stdcall V4C() = 0;
    virtual long __stdcall V50() = 0; virtual long __stdcall V54() = 0; virtual long __stdcall V58() = 0; virtual long __stdcall V5C() = 0;
    virtual long __stdcall V60() = 0; virtual long __stdcall V64() = 0; virtual long __stdcall V68() = 0; virtual long __stdcall V6C() = 0;
    virtual long __stdcall V70() = 0; virtual long __stdcall V74() = 0; virtual long __stdcall V78() = 0; virtual long __stdcall V7C() = 0;
    virtual long __stdcall V80() = 0; virtual long __stdcall V84() = 0; virtual long __stdcall V88() = 0; virtual long __stdcall V8C() = 0;
    virtual long __stdcall V90() = 0; virtual long __stdcall V94() = 0; virtual long __stdcall V98() = 0; virtual long __stdcall V9C() = 0;
    virtual long __stdcall VA0() = 0; virtual long __stdcall VA4() = 0; virtual long __stdcall VA8() = 0; virtual long __stdcall VAC() = 0;
    virtual long __stdcall VB0() = 0; virtual long __stdcall VB4() = 0; virtual long __stdcall VB8() = 0; virtual long __stdcall VBC() = 0;
    virtual long __stdcall VC0() = 0; virtual long __stdcall VC4() = 0; virtual long __stdcall VC8() = 0; virtual long __stdcall VCC() = 0;
    virtual long __stdcall VD0() = 0; virtual long __stdcall VD4() = 0; virtual long __stdcall VD8() = 0; virtual long __stdcall VDC() = 0;
    virtual long __stdcall VE0() = 0; virtual long __stdcall VE4() = 0; virtual long __stdcall VE8() = 0; virtual long __stdcall VEC() = 0;
    virtual long __stdcall VF0() = 0; virtual long __stdcall VF4() = 0; virtual long __stdcall VF8() = 0; virtual long __stdcall VFC() = 0;
    virtual long __stdcall V100() = 0; virtual long __stdcall V104() = 0; virtual long __stdcall V108() = 0; virtual long __stdcall V10C() = 0;
    virtual long __stdcall V110() = 0; virtual long __stdcall V114() = 0; virtual long __stdcall V118() = 0; virtual long __stdcall V11C() = 0;
    virtual long __stdcall V120() = 0; virtual long __stdcall V124() = 0; virtual long __stdcall V128() = 0; virtual long __stdcall V12C() = 0;
    virtual long __stdcall V130() = 0; virtual long __stdcall V134() = 0; virtual long __stdcall V138() = 0; virtual long __stdcall V13C() = 0;
    virtual long __stdcall V140() = 0; virtual long __stdcall V144() = 0; virtual long __stdcall V148() = 0; virtual long __stdcall V14C() = 0;
    virtual long __stdcall DrawIndexedPrimitiveUP(
        unsigned int nPrimType,
        unsigned int nMinVertIdx,
        unsigned int nNumVertices,
        unsigned int nPrimCount,
        const void* pIndexData,
        unsigned int nIndexFormat,
        const void* pVertexData,
        unsigned int nVertexStride) = 0;
};

extern CQuadShaderProgram* g_pQuadShader;
extern ID3DDevice9Stub* g_pD3DDevice;
extern unsigned short g_aQuadIndexBuffer[];

extern "C" {
    void PrepareQuadRenderState();
    void CheckD3DResult(long hr, const char* szFile, int nLine);
}

void DrawQuadPrimitiveBatch(const void* pVertices, int nVertexCount) {
    if (!nVertexCount) {
        return;
    }

    g_pQuadShader->Bind();
    PrepareQuadRenderState();
    if (nVertexCount > 60000) {
        nVertexCount = 60000;
    }

    unsigned short nIndexPos = 0;
    for (unsigned short v = 0; v < (unsigned short)nVertexCount; v += 4) {
        g_aQuadIndexBuffer[nIndexPos] = v;
        g_aQuadIndexBuffer[nIndexPos + 1] = v + 1;
        g_aQuadIndexBuffer[nIndexPos + 2] = v + 2;
        g_aQuadIndexBuffer[nIndexPos + 3] = v;
        g_aQuadIndexBuffer[nIndexPos + 4] = v + 2;
        g_aQuadIndexBuffer[nIndexPos + 5] = v + 3;
        nIndexPos += 6;
    }

    long hr = g_pD3DDevice->DrawIndexedPrimitiveUP(
        4,
        0,
        nVertexCount,
        nVertexCount / 2,
        g_aQuadIndexBuffer,
        0x65,
        pVertices,
        0x18);
    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0xd05);
}
