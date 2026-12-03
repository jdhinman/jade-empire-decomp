// Function: je_render_00593b60
// Address:  0x00593b60 (596 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:12:16.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593b60
/*
 * Notes:
 * Purpose: DynamicVertexBufferD3D9::sub_00593b60 (Aurora_Renderer_D3D9.cpp) is the End/Flush draw submission routine for Jade Empire's D3D9 dynamic/immediate-mode vertex buffer wrapper. It fetches the active IDirect3DDevice9* from the global renderer singleton (g_pRenderer ? g_pRenderer->m_pDevice : NULL, device pointer at offset +0x5e8). If the buffer is currently locked (m_pLockedData at +0x08 != NULL), it calls IDirect3DVertexBuffer9::Unlock (vtable +0x30) on m_pVertexBuffer (+0x04), logs/checks the HRESULT via je_render_00596e00(hr, file, 0xa7), clears m_pLockedData to NULL, and binds stream 0 via IDirect3DDevice9::SetStreamSource (vtable +0x190) using m_nVertexStride (+0x0c) and checks HRESULT at line 0x99. If the stack parameter nVertexCount != 0xFFFFFFFF, it overwrites m_nVertexCount (+0x10). It then switches on m_ePrimitiveType (+0x18, values 0..7): 0=PointList (D3DPT 1, count=N), 1=LineList (2, N/2), 2=LineStrip (3, N-1), 3=TriangleList (4, N/3), 4=TriangleStrip (5, N-2), 5=TriangleFan (6, N-2), 6=QuadList (if N==4 draws single quad as TriangleFan of 2 tris; otherwise calls je_render_005c8180(N/4) to bind/resize the shared quad index buffer and calls DrawIndexedPrimitive at vtable +0x148 with D3DPT_TRIANGLELIST and N/2 triangles), and 7=SingleQuad/Sprite (TriangleFan of 2 tris). ABI/Codegen: __thiscall with 1 stack arg (ret 0x4); each D3D call checks HRESULT via a two-statement macro so line/file args are pushed after the COM call. Edge cases: returns immediately without drawing if m_pLockedData is NULL or m_ePrimitiveType > 7; note SetStreamSource dereferences g_pRenderer without a null check (assuming renderer exists whenever a buffer was locked) and primitive counts underflow if N is smaller than required for strip/fan types.
 */

#include "je_common.h"

struct IDirect3DVertexBuffer9 {
    virtual void __stdcall S00() = 0; virtual void __stdcall S01() = 0; virtual void __stdcall S02() = 0; virtual void __stdcall S03() = 0;
    virtual void __stdcall S04() = 0; virtual void __stdcall S05() = 0; virtual void __stdcall S06() = 0; virtual void __stdcall S07() = 0;
    virtual void __stdcall S08() = 0; virtual void __stdcall S09() = 0; virtual void __stdcall S10() = 0; virtual void __stdcall S11() = 0;
    virtual int32_t __stdcall Unlock() = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall S00() = 0; virtual void __stdcall S01() = 0; virtual void __stdcall S02() = 0; virtual void __stdcall S03() = 0;
    virtual void __stdcall S04() = 0; virtual void __stdcall S05() = 0; virtual void __stdcall S06() = 0; virtual void __stdcall S07() = 0;
    virtual void __stdcall S08() = 0; virtual void __stdcall S09() = 0; virtual void __stdcall S10() = 0; virtual void __stdcall S11() = 0;
    virtual void __stdcall S12() = 0; virtual void __stdcall S13() = 0; virtual void __stdcall S14() = 0; virtual void __stdcall S15() = 0;
    virtual void __stdcall S16() = 0; virtual void __stdcall S17() = 0; virtual void __stdcall S18() = 0; virtual void __stdcall S19() = 0;
    virtual void __stdcall S20() = 0; virtual void __stdcall S21() = 0; virtual void __stdcall S22() = 0; virtual void __stdcall S23() = 0;
    virtual void __stdcall S24() = 0; virtual void __stdcall S25() = 0; virtual void __stdcall S26() = 0; virtual void __stdcall S27() = 0;
    virtual void __stdcall S28() = 0; virtual void __stdcall S29() = 0; virtual void __stdcall S30() = 0; virtual void __stdcall S31() = 0;
    virtual void __stdcall S32() = 0; virtual void __stdcall S33() = 0; virtual void __stdcall S34() = 0; virtual void __stdcall S35() = 0;
    virtual void __stdcall S36() = 0; virtual void __stdcall S37() = 0; virtual void __stdcall S38() = 0; virtual void __stdcall S39() = 0;
    virtual void __stdcall S40() = 0; virtual void __stdcall S41() = 0; virtual void __stdcall S42() = 0; virtual void __stdcall S43() = 0;
    virtual void __stdcall S44() = 0; virtual void __stdcall S45() = 0; virtual void __stdcall S46() = 0; virtual void __stdcall S47() = 0;
    virtual void __stdcall S48() = 0; virtual void __stdcall S49() = 0; virtual void __stdcall S50() = 0; virtual void __stdcall S51() = 0;
    virtual void __stdcall S52() = 0; virtual void __stdcall S53() = 0; virtual void __stdcall S54() = 0; virtual void __stdcall S55() = 0;
    virtual void __stdcall S56() = 0; virtual void __stdcall S57() = 0; virtual void __stdcall S58() = 0; virtual void __stdcall S59() = 0;
    virtual void __stdcall S60() = 0; virtual void __stdcall S61() = 0; virtual void __stdcall S62() = 0; virtual void __stdcall S63() = 0;
    virtual void __stdcall S64() = 0; virtual void __stdcall S65() = 0; virtual void __stdcall S66() = 0; virtual void __stdcall S67() = 0;
    virtual void __stdcall S68() = 0; virtual void __stdcall S69() = 0; virtual void __stdcall S70() = 0; virtual void __stdcall S71() = 0;
    virtual void __stdcall S72() = 0; virtual void __stdcall S73() = 0; virtual void __stdcall S74() = 0; virtual void __stdcall S75() = 0;
    virtual void __stdcall S76() = 0; virtual void __stdcall S77() = 0; virtual void __stdcall S78() = 0; virtual void __stdcall S79() = 0;
    virtual void __stdcall S80() = 0;
    virtual int32_t __stdcall DrawPrimitive(uint32_t primitiveType, uint32_t startVertex, uint32_t primitiveCount) = 0;
    virtual int32_t __stdcall DrawIndexedPrimitive(uint32_t primitiveType, int32_t baseVertexIndex, uint32_t minVertexIndex, uint32_t numVertices, uint32_t startIndex, uint32_t primCount) = 0;
    virtual void __stdcall S83() = 0; virtual void __stdcall S84() = 0; virtual void __stdcall S85() = 0; virtual void __stdcall S86() = 0;
    virtual void __stdcall S87() = 0; virtual void __stdcall S88() = 0; virtual void __stdcall S89() = 0; virtual void __stdcall S90() = 0;
    virtual void __stdcall S91() = 0; virtual void __stdcall S92() = 0; virtual void __stdcall S93() = 0; virtual void __stdcall S94() = 0;
    virtual void __stdcall S95() = 0; virtual void __stdcall S96() = 0; virtual void __stdcall S97() = 0; virtual void __stdcall S98() = 0;
    virtual void __stdcall S99() = 0;
    virtual int32_t __stdcall SetStreamSource(uint32_t streamNumber, IDirect3DVertexBuffer9* pStreamData, uint32_t offsetInBytes, uint32_t stride) = 0;
};

struct AuroraRendererD3D9 {
    uint8_t pad0[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern AuroraRendererD3D9* g_pRenderer;
extern "C" void __cdecl je_render_00596e00(int32_t hr, const char* file, int32_t line);
extern "C" void __cdecl je_render_005c8180(uint32_t numQuads);

static const char kSourceFile[] = "Aurora_Renderer_D3D9.cpp";

#define D3D_CHECK(expr, line) do { int32_t hr = (expr); je_render_00596e00(hr, kSourceFile, (line)); } while (0)

static inline IDirect3DDevice9* GetD3DDevice() {
    return (g_pRenderer != 0) ? g_pRenderer->m_pDevice : 0;
}

class DynamicVertexBufferD3D9 {
public:
    uint32_t m_nReserved00;
    IDirect3DVertexBuffer9* m_pVertexBuffer;
    void* m_pLockedData;
    uint32_t m_nVertexStride;
    uint32_t m_nVertexCount;
    uint32_t m_nReserved14;
    uint32_t m_ePrimitiveType;

    void sub_00593b60(uint32_t nVertexCount);
};

void DynamicVertexBufferD3D9::sub_00593b60(uint32_t nVertexCount) {
    IDirect3DDevice9* pDevice = GetD3DDevice();
    if (m_pLockedData != 0) {
        D3D_CHECK(m_pVertexBuffer->Unlock(), 0xa7);
        uint32_t nStride = m_nVertexStride;
        IDirect3DVertexBuffer9* pVB = m_pVertexBuffer;
        m_pLockedData = 0;
        D3D_CHECK(g_pRenderer->m_pDevice->SetStreamSource(0, pVB, 0, nStride), 0x99);
        if (nVertexCount != 0xffffffffu) {
            m_nVertexCount = nVertexCount;
        }
        switch (m_ePrimitiveType) {
        case 0:
            D3D_CHECK(pDevice->DrawPrimitive(1, 0, m_nVertexCount), 0xba);
            break;
        case 1:
            D3D_CHECK(pDevice->DrawPrimitive(2, 0, m_nVertexCount / 2), 0xc1);
            break;
        case 2:
            D3D_CHECK(pDevice->DrawPrimitive(3, 0, m_nVertexCount - 1), 0xc8);
            break;
        case 3:
            D3D_CHECK(pDevice->DrawPrimitive(4, 0, m_nVertexCount / 3), 0xcf);
            break;
        case 4:
            D3D_CHECK(pDevice->DrawPrimitive(5, 0, m_nVertexCount - 2), 0xd6);
            break;
        case 5:
            D3D_CHECK(pDevice->DrawPrimitive(6, 0, m_nVertexCount - 2), 0xdd);
            break;
        case 6:
            if (m_nVertexCount == 4) {
                D3D_CHECK(pDevice->DrawPrimitive(6, 0, 2), 0xe6);
            } else {
                je_render_005c8180(m_nVertexCount / 4);
                D3D_CHECK(pDevice->DrawIndexedPrimitive(4, 0, 0, m_nVertexCount, 0, m_nVertexCount / 2), 0xec);
            }
            break;
        case 7:
            D3D_CHECK(pDevice->DrawPrimitive(6, 0, 2), 0x101);
            break;
        }
    }
}
