// Function: je_render_005d1f10
// Address:  0x005d1f10 (1307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:57:57.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d1f10
/*
 * Notes:
 * DrawFromVerts (0x005d1f10, 1,307 bytes, .\aurdxcore.cpp) is the Direct3D 9 immediate-mode debug primitive renderer for the Aurora Engine, uploading a CExoArrayList of 3D positions into a persistent dynamic vertex buffer and dispatching DrawPrimitive according to the requested primitive mode.
 * 
 * Function-Local Statics & EH Unwind Frame:
 * Three function-local static variables guarded by a shared init bitmask (0x0079bb20, bits 0x1, 0x2, 0x4) lazily acquire the CVertexBufferManager singleton, allocate a D3DUSAGE_DYNAMIC (0x200) vertex buffer with FVF D3DFVF_XYZ | D3DFVF_DIFFUSE (0x42, stride 16 bytes) sized to pVerts->m_nCount * 16, and record its initial vertex capacity. Under /EHsc, MSVC 7.1 wraps the two call-initialized statics in an fs:[0] EH frame (states 0 and 1).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pVerts->m_nCount == 0.
 * 2. Packs global float draw color channels (g_fDrawRed, g_fDrawAlpha, g_fDrawGreen, g_fDrawBlue scaled by 255.0f via inline x87 control-word fistp) into an ARGB DWORD, clears the active texture stage via IDirect3DDevice9::SetTexture(g_nCurrentTextureStage, NULL), and nulls g_apBoundTextures[g_nCurrentTextureStage].
 * 3. Branches on nPrimType != 9 vs nPrimType == 9 (closed line loop requiring nCount + 1 vertices): resizes the dynamic vertex buffer when s_nVBCapacity is insufficient (returning early on failure), locks with D3DLOCK_DISCARD (0x2000), copies XYZ positions + packed diffuse color (appending vertex 0 again for mode 9), and unlocks (including the redundant post-branch UnlockVertexBuffer call present in the original binary).
 * 4. Optionally emits the "  DrawFromVerts()\n" trace log, binds the vertex buffer via SetStreamSource (checked with ..\commoninclude\Lti\Dx9_State.h line 0x99), flushes pending D3D9 states and transforms, clears the pixel shader, and dispatches DrawPrimitive for modes 4 (triangle strip), 6 (quad loop emitting triangle fans), 8 (triangle fan), 9 (closed line strip), 3 (triangle list), 0 (point list with D3DRS_POINTSIZE = 4.0f), 1 (line list), and 2 (open line strip), followed by CheckD3DResult(hr, ".\aurdxcore.cpp", 0x16ad).
 */

#include "je_common.h"

struct CDebugVertexPos {
    float x;
    float y;
    float z;
};

struct CColoredVertex {
    float x;
    float y;
    float z;
    unsigned long color;
};

struct CDebugVertexArray {
    CDebugVertexPos* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

struct IDirect3DDevice9 {
    virtual long __stdcall V000() = 0;
    virtual long __stdcall V004() = 0;
    virtual long __stdcall V008() = 0;
    virtual long __stdcall V00C() = 0;
    virtual long __stdcall V010() = 0;
    virtual long __stdcall V014() = 0;
    virtual long __stdcall V018() = 0;
    virtual long __stdcall V01C() = 0;
    virtual long __stdcall V020() = 0;
    virtual long __stdcall V024() = 0;
    virtual long __stdcall V028() = 0;
    virtual long __stdcall V02C() = 0;
    virtual long __stdcall V030() = 0;
    virtual long __stdcall V034() = 0;
    virtual long __stdcall V038() = 0;
    virtual long __stdcall V03C() = 0;
    virtual long __stdcall V040() = 0;
    virtual long __stdcall V044() = 0;
    virtual long __stdcall V048() = 0;
    virtual long __stdcall V04C() = 0;
    virtual long __stdcall V050() = 0;
    virtual long __stdcall V054() = 0;
    virtual long __stdcall V058() = 0;
    virtual long __stdcall V05C() = 0;
    virtual long __stdcall V060() = 0;
    virtual long __stdcall V064() = 0;
    virtual long __stdcall V068() = 0;
    virtual long __stdcall V06C() = 0;
    virtual long __stdcall V070() = 0;
    virtual long __stdcall V074() = 0;
    virtual long __stdcall V078() = 0;
    virtual long __stdcall V07C() = 0;
    virtual long __stdcall V080() = 0;
    virtual long __stdcall V084() = 0;
    virtual long __stdcall V088() = 0;
    virtual long __stdcall V08C() = 0;
    virtual long __stdcall V090() = 0;
    virtual long __stdcall V094() = 0;
    virtual long __stdcall V098() = 0;
    virtual long __stdcall V09C() = 0;
    virtual long __stdcall V0A0() = 0;
    virtual long __stdcall V0A4() = 0;
    virtual long __stdcall V0A8() = 0;
    virtual long __stdcall V0AC() = 0;
    virtual long __stdcall V0B0() = 0;
    virtual long __stdcall V0B4() = 0;
    virtual long __stdcall V0B8() = 0;
    virtual long __stdcall V0BC() = 0;
    virtual long __stdcall V0C0() = 0;
    virtual long __stdcall V0C4() = 0;
    virtual long __stdcall V0C8() = 0;
    virtual long __stdcall V0CC() = 0;
    virtual long __stdcall V0D0() = 0;
    virtual long __stdcall V0D4() = 0;
    virtual long __stdcall V0D8() = 0;
    virtual long __stdcall V0DC() = 0;
    virtual long __stdcall V0E0() = 0;
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0; // +0xe4
    virtual long __stdcall V0E8() = 0;
    virtual long __stdcall V0EC() = 0;
    virtual long __stdcall V0F0() = 0;
    virtual long __stdcall V0F4() = 0;
    virtual long __stdcall V0F8() = 0;
    virtual long __stdcall V0FC() = 0;
    virtual long __stdcall V100() = 0;
    virtual long __stdcall SetTexture(unsigned long Stage, void* pTexture) = 0; // +0x104
    virtual long __stdcall V108() = 0;
    virtual long __stdcall V10C() = 0;
    virtual long __stdcall V110() = 0;
    virtual long __stdcall V114() = 0;
    virtual long __stdcall V118() = 0;
    virtual long __stdcall V11C() = 0;
    virtual long __stdcall V120() = 0;
    virtual long __stdcall V124() = 0;
    virtual long __stdcall V128() = 0;
    virtual long __stdcall V12C() = 0;
    virtual long __stdcall V130() = 0;
    virtual long __stdcall V134() = 0;
    virtual long __stdcall V138() = 0;
    virtual long __stdcall V13C() = 0;
    virtual long __stdcall V140() = 0;
    virtual long __stdcall DrawPrimitive(int PrimitiveType, unsigned int StartVertex, unsigned int PrimitiveCount) = 0; // +0x144
    virtual long __stdcall V148() = 0;
    virtual long __stdcall V14C() = 0;
    virtual long __stdcall V150() = 0;
    virtual long __stdcall V154() = 0;
    virtual long __stdcall V158() = 0;
    virtual long __stdcall V15C() = 0;
    virtual long __stdcall V160() = 0;
    virtual long __stdcall V164() = 0;
    virtual long __stdcall V168() = 0;
    virtual long __stdcall V16C() = 0;
    virtual long __stdcall V170() = 0;
    virtual long __stdcall V174() = 0;
    virtual long __stdcall V178() = 0;
    virtual long __stdcall V17C() = 0;
    virtual long __stdcall V180() = 0;
    virtual long __stdcall V184() = 0;
    virtual long __stdcall V188() = 0;
    virtual long __stdcall V18C() = 0;
    virtual long __stdcall SetStreamSource(unsigned int StreamNumber, void* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) = 0; // +0x190
    virtual long __stdcall V194() = 0;
    virtual long __stdcall V198() = 0;
    virtual long __stdcall V19C() = 0;
    virtual long __stdcall V1A0() = 0;
    virtual long __stdcall V1A4() = 0;
    virtual long __stdcall V1A8() = 0;
    virtual long __stdcall SetPixelShader(void* pShader) = 0; // +0x1ac
};

class CVertexBufferManager {
public:
    int CreateVertexBuffer(int nSizeBytes, unsigned long dwUsage, unsigned long dwFVF, int* pOutHandle, IDirect3DDevice9* pDevice);
    bool ResizeVertexBuffer(int nHandle, int nSizeBytes, IDirect3DDevice9* pDevice);
    CColoredVertex* LockVertexBuffer(int nHandle, unsigned int nOffset, unsigned int nSize, unsigned long dwFlags);
    void UnlockVertexBuffer(int nHandle);
    void* GetD3DVertexBuffer(int nHandle);
};

class CRenderDeviceHolder {
public:
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

class CDx9StateTracker {
public:
    void ApplyPendingStates();
};

extern CVertexBufferManager* GetVertexBufferManager();
extern void LogRenderTrace(const char* szMessage);
extern void CheckD3DResult(long hr, const char* szFile, int nLine);
extern void ApplyRenderTransforms();

extern IDirect3DDevice9* g_pD3DDevice;
extern float g_fDrawRed;
extern float g_fDrawGreen;
extern float g_fDrawBlue;
extern float g_fDrawAlpha;
extern int g_nCurrentTextureStage;
extern void* g_apBoundTextures[8];
extern unsigned char g_bTraceRenderer;
extern CRenderDeviceHolder* g_pRenderState;
extern CDx9StateTracker* g_pStateTracker;

void DrawFromVerts(int nPrimType, CDebugVertexArray* pVerts) {
    static CVertexBufferManager* s_pVBMgr = GetVertexBufferManager();
    static int s_nVBHandle = 0;
    static int s_bVBCreated = s_pVBMgr->CreateVertexBuffer(pVerts->m_nCount * 16, 0x200, 0x42, &s_nVBHandle, g_pD3DDevice);
    static int s_nVBCapacity = pVerts->m_nCount;

    if (pVerts->m_nCount == 0) {
        return;
    }

    unsigned long dwColor =
        ((((int)(g_fDrawRed * 255.0f)) & 0xff) << 16) |
        ((((int)(g_fDrawAlpha * 255.0f)) & 0xff) << 24) |
        ((((int)(g_fDrawGreen * 255.0f)) & 0xff) << 8) |
        (((int)(g_fDrawBlue * 255.0f)) & 0xff);

    g_pD3DDevice->SetTexture(g_nCurrentTextureStage, 0);
    g_apBoundTextures[g_nCurrentTextureStage] = 0;

    if (nPrimType != 9) {
        if (s_nVBCapacity < pVerts->m_nCount) {
            if (!s_pVBMgr->ResizeVertexBuffer(s_nVBHandle, pVerts->m_nCount * 16, g_pD3DDevice)) {
                return;
            }
            s_nVBCapacity = pVerts->m_nCount;
        }
        CColoredVertex* pDst = s_pVBMgr->LockVertexBuffer(s_nVBHandle, 0, 0, 0x2000);
        for (int i = 0; i < pVerts->m_nCount; ++i) {
            pDst[i].x = pVerts->m_pElements[i].x;
            pDst[i].y = pVerts->m_pElements[i].y;
            pDst[i].z = pVerts->m_pElements[i].z;
            pDst[i].color = dwColor;
        }
        s_pVBMgr->UnlockVertexBuffer(s_nVBHandle);
    } else {
        if (s_nVBCapacity < pVerts->m_nCount + 1) {
            if (!s_pVBMgr->ResizeVertexBuffer(s_nVBHandle, (pVerts->m_nCount + 1) * 16, g_pD3DDevice)) {
                return;
            }
            s_nVBCapacity = pVerts->m_nCount + 1;
        }
        CColoredVertex* pDst = s_pVBMgr->LockVertexBuffer(s_nVBHandle, 0, 0, 0x2000);
        for (int i = 0; i < pVerts->m_nCount; ++i) {
            pDst[i].x = pVerts->m_pElements[i].x;
            pDst[i].y = pVerts->m_pElements[i].y;
            pDst[i].z = pVerts->m_pElements[i].z;
            pDst[i].color = dwColor;
        }
        pDst[pVerts->m_nCount].x = pVerts->m_pElements[0].x;
        pDst[pVerts->m_nCount].y = pVerts->m_pElements[0].y;
        pDst[pVerts->m_nCount].z = pVerts->m_pElements[0].z;
        pDst[pVerts->m_nCount].color = dwColor;
        s_pVBMgr->UnlockVertexBuffer(s_nVBHandle);
    }

    s_pVBMgr->UnlockVertexBuffer(s_nVBHandle);
    void* pD3DVB = s_pVBMgr->GetD3DVertexBuffer(s_nVBHandle);

    if (g_bTraceRenderer) {
        LogRenderTrace("  DrawFromVerts()\n");
    }

    long hrStream = g_pRenderState->m_pDevice->SetStreamSource(0, pD3DVB, 0, 0x10);
    CheckD3DResult(hrStream, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);

    g_pStateTracker->ApplyPendingStates();
    ApplyRenderTransforms();
    g_pD3DDevice->SetPixelShader(0);

    long hr;
    if (nPrimType == 4) {
        hr = g_pD3DDevice->DrawPrimitive(5, 0, pVerts->m_nCount - 2);
    } else if (nPrimType == 6) {
        for (int i = 0; i < pVerts->m_nCount; i += 4) {
            hr = g_pD3DDevice->DrawPrimitive(6, 0, 2);
        }
    } else if (nPrimType == 8) {
        hr = g_pD3DDevice->DrawPrimitive(6, 0, pVerts->m_nCount - 2);
    } else if (nPrimType == 9) {
        hr = g_pD3DDevice->DrawPrimitive(3, 0, pVerts->m_nCount);
    } else if (nPrimType == 3) {
        hr = g_pD3DDevice->DrawPrimitive(4, 0, pVerts->m_nCount / 3);
    } else if (nPrimType == 0) {
        float fPointSize = 4.0f;
        g_pD3DDevice->SetRenderState(0x9a, *(unsigned long*)&fPointSize);
        hr = g_pD3DDevice->DrawPrimitive(1, 0, pVerts->m_nCount);
    } else if (nPrimType == 1) {
        hr = g_pD3DDevice->DrawPrimitive(2, 0, pVerts->m_nCount / 2);
    } else if (nPrimType == 2) {
        hr = g_pD3DDevice->DrawPrimitive(3, 0, pVerts->m_nCount - 1);
    }

    CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x16ad);
}
