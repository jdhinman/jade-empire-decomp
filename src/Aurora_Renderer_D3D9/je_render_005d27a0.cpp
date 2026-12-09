// Function: je_render_005d27a0
// Address:  0x005d27a0 (769 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:24:31.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d27a0
/*
 * Notes:
 * ReleaseDx9Resources tears down Direct3D 9 render state, COM resources, dynamic buffer pools, post-processing targets, and cached render handle arrays during device loss or renderer shutdown (769 bytes, __cdecl, 0 stack parameters, zero local stack frame).
 * 
 * Key Subsystem & Operations:
 * - Device state unbinding: when `g_pD3DDevice` (`0x76f4f8`) is non-null, clears pixel shader (`+0x1ac`), vertex shader (`+0x170`), vertex declaration (`+0x15c`), stream sources 0 and 1 via `g_pDxStateContext->m_pDevice->SetStreamSource` (`[0x76ea40]+0x5e8`, vslot `+0x190`, checking each HRESULT with `CheckDxStateResult` at `"..\\commoninclude\\Lti\\Dx9_State.h"` line `0x99`), index buffer (`+0x1a0`), and texture stages 0 through 3 (`+0x104`).
 * - Shader & resource cleanup: invokes `g_shaderPoolManager.ReleaseAll()` (`0x76f948`), iterates the 56-entry `g_aShaderResourceSlots` table (`0x75d120`, stride `0xc`, upper bound `0x2a0`) calling `IUnknown::Release()` on each non-null indirect COM pointer, releases five global dynamic buffer pools (`0x76faa0`, `0x76f928`, `0x76fa68`, `0x76fac8`, `0x76fa84`), releases and nulls three global render surfaces (`0x76f750`, `0x76f754`, `0x76f758`), and calls `ReleasePostProcessBuffers()`.
 * - Reset vs. full shutdown: if `g_bDeviceResetPending` (`0x76ea48`) is non-zero, calls `PreserveManagedResources()` and tail-calls `ReleaseSwapChainTargets()`. Otherwise resizes four global `CRenderArray` containers to 0 — three `uint32_t` arrays (`0x76fafc`, `0x76fabc`, `0x76fae4`) and one 24-byte `CVertexDeclRecord` array (`0x76faf0`) — freeing their heap buffers via `operator delete[]`, and tail-calls `ReleaseSwapChainTargets()`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) caches zero in `ebx` across the entire function, inlines `CRenderArray::Resize(0)` with the `cmp eax, ebx; setg cl; sub ecx, 1; and ecx, eax` branchless `min(m_nCount, 0)` idiom and 6-dword unrolled struct copy for the 24-byte record array, and emits `jmp` tail calls to `ReleaseSwapChainTargets` on both exit paths.
 */

#include "je_common.h"

struct IUnknownObj {
    virtual int32_t __stdcall QueryInterface(void* riid, void** ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0; // +0x08
};

struct IDirect3DDeviceObj {
    virtual void __stdcall V000() = 0;
    virtual void __stdcall V004() = 0;
    virtual void __stdcall V008() = 0;
    virtual void __stdcall V00c() = 0;
    virtual void __stdcall V010() = 0;
    virtual void __stdcall V014() = 0;
    virtual void __stdcall V018() = 0;
    virtual void __stdcall V01c() = 0;
    virtual void __stdcall V020() = 0;
    virtual void __stdcall V024() = 0;
    virtual void __stdcall V028() = 0;
    virtual void __stdcall V02c() = 0;
    virtual void __stdcall V030() = 0;
    virtual void __stdcall V034() = 0;
    virtual void __stdcall V038() = 0;
    virtual void __stdcall V03c() = 0;
    virtual void __stdcall V040() = 0;
    virtual void __stdcall V044() = 0;
    virtual void __stdcall V048() = 0;
    virtual void __stdcall V04c() = 0;
    virtual void __stdcall V050() = 0;
    virtual void __stdcall V054() = 0;
    virtual void __stdcall V058() = 0;
    virtual void __stdcall V05c() = 0;
    virtual void __stdcall V060() = 0;
    virtual void __stdcall V064() = 0;
    virtual void __stdcall V068() = 0;
    virtual void __stdcall V06c() = 0;
    virtual void __stdcall V070() = 0;
    virtual void __stdcall V074() = 0;
    virtual void __stdcall V078() = 0;
    virtual void __stdcall V07c() = 0;
    virtual void __stdcall V080() = 0;
    virtual void __stdcall V084() = 0;
    virtual void __stdcall V088() = 0;
    virtual void __stdcall V08c() = 0;
    virtual void __stdcall V090() = 0;
    virtual void __stdcall V094() = 0;
    virtual void __stdcall V098() = 0;
    virtual void __stdcall V09c() = 0;
    virtual void __stdcall V0a0() = 0;
    virtual void __stdcall V0a4() = 0;
    virtual void __stdcall V0a8() = 0;
    virtual void __stdcall V0ac() = 0;
    virtual void __stdcall V0b0() = 0;
    virtual void __stdcall V0b4() = 0;
    virtual void __stdcall V0b8() = 0;
    virtual void __stdcall V0bc() = 0;
    virtual void __stdcall V0c0() = 0;
    virtual void __stdcall V0c4() = 0;
    virtual void __stdcall V0c8() = 0;
    virtual void __stdcall V0cc() = 0;
    virtual void __stdcall V0d0() = 0;
    virtual void __stdcall V0d4() = 0;
    virtual void __stdcall V0d8() = 0;
    virtual void __stdcall V0dc() = 0;
    virtual void __stdcall V0e0() = 0;
    virtual void __stdcall V0e4() = 0;
    virtual void __stdcall V0e8() = 0;
    virtual void __stdcall V0ec() = 0;
    virtual void __stdcall V0f0() = 0;
    virtual void __stdcall V0f4() = 0;
    virtual void __stdcall V0f8() = 0;
    virtual void __stdcall V0fc() = 0;
    virtual void __stdcall V100() = 0;
    virtual int32_t __stdcall SetTexture(uint32_t stage, void* pTexture) = 0; // +0x104
    virtual void __stdcall V108() = 0;
    virtual void __stdcall V10c() = 0;
    virtual void __stdcall V110() = 0;
    virtual void __stdcall V114() = 0;
    virtual void __stdcall V118() = 0;
    virtual void __stdcall V11c() = 0;
    virtual void __stdcall V120() = 0;
    virtual void __stdcall V124() = 0;
    virtual void __stdcall V128() = 0;
    virtual void __stdcall V12c() = 0;
    virtual void __stdcall V130() = 0;
    virtual void __stdcall V134() = 0;
    virtual void __stdcall V138() = 0;
    virtual void __stdcall V13c() = 0;
    virtual void __stdcall V140() = 0;
    virtual void __stdcall V144() = 0;
    virtual void __stdcall V148() = 0;
    virtual void __stdcall V14c() = 0;
    virtual void __stdcall V150() = 0;
    virtual void __stdcall V154() = 0;
    virtual void __stdcall V158() = 0;
    virtual int32_t __stdcall SetVertexDeclaration(void* pDecl) = 0; // +0x15c
    virtual void __stdcall V160() = 0;
    virtual void __stdcall V164() = 0;
    virtual void __stdcall V168() = 0;
    virtual void __stdcall V16c() = 0;
    virtual int32_t __stdcall SetVertexShader(void* pShader) = 0; // +0x170
    virtual void __stdcall V174() = 0;
    virtual void __stdcall V178() = 0;
    virtual void __stdcall V17c() = 0;
    virtual void __stdcall V180() = 0;
    virtual void __stdcall V184() = 0;
    virtual void __stdcall V188() = 0;
    virtual void __stdcall V18c() = 0;
    virtual int32_t __stdcall SetStreamSource(uint32_t stream, void* pVB, uint32_t offset, uint32_t stride) = 0; // +0x190
    virtual void __stdcall V194() = 0;
    virtual void __stdcall V198() = 0;
    virtual void __stdcall V19c() = 0;
    virtual int32_t __stdcall SetIndices(void* pIB) = 0; // +0x1a0
    virtual void __stdcall V1a4() = 0;
    virtual void __stdcall V1a8() = 0;
    virtual int32_t __stdcall SetPixelShader(void* pShader) = 0; // +0x1ac
};

struct CDxStateContext {
    uint8_t m_pad000[0x5e8];
    IDirect3DDeviceObj* m_pDevice; // +0x5e8
};

struct CShaderPoolManager {
    void ReleaseAll();
};

struct CBufferPool {
    void Release();
};

struct CShaderResourceSlot {
    IUnknownObj** m_ppResource;
    uint32_t m_nTag;
    uint32_t m_nFlags;
};

struct CVertexDeclRecord {
    uint32_t m_data[6];
};

template <typename T>
struct CRenderArray {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    __forceinline void Resize(int32_t nNewSize) {
        T* pOld = m_pData;
        m_nCapacity = nNewSize;
        m_pData = (nNewSize > 0) ? new T[nNewSize] : NULL;
        int32_t nCopy = (m_nCount > nNewSize) ? nNewSize : m_nCount;
        for (int32_t i = 0; i < nCopy; i++) {
            m_pData[i] = pOld[i];
        }
        if (pOld != NULL) {
            delete[] pOld;
        }
        m_nCount = nNewSize;
    }
};

extern IDirect3DDeviceObj* g_pD3DDevice;
extern CDxStateContext* g_pDxStateContext;
extern CShaderPoolManager g_shaderPoolManager;
extern CShaderResourceSlot g_aShaderResourceSlots[56];
extern CBufferPool g_bufferPoolA;
extern CBufferPool g_bufferPoolB;
extern CBufferPool g_bufferPoolC;
extern CBufferPool g_bufferPoolD;
extern CBufferPool g_bufferPoolE;
extern IUnknownObj* g_pRenderSurfaceA;
extern IUnknownObj* g_pRenderSurfaceB;
extern IUnknownObj* g_pRenderSurfaceC;
extern uint8_t g_bDeviceResetPending;

extern CRenderArray<uint32_t> g_aRenderHandlesA;
extern CRenderArray<uint32_t> g_aRenderHandlesB;
extern CRenderArray<uint32_t> g_aRenderHandlesC;
extern CRenderArray<CVertexDeclRecord> g_aVertexDeclRecords;

extern "C" bool CheckDxStateResult(int32_t hr, const char* szFile, int32_t nLine);
extern "C" void ReleasePostProcessBuffers();
extern "C" void PreserveManagedResources();
extern "C" void ReleaseSwapChainTargets();

void ReleaseDx9Resources() {
    if (g_pD3DDevice != NULL) {
        g_pD3DDevice->SetPixelShader(NULL);
        g_pD3DDevice->SetVertexShader(NULL);
        g_pD3DDevice->SetVertexDeclaration(NULL);
        int32_t hr0 = g_pDxStateContext->m_pDevice->SetStreamSource(0, NULL, 0, 0);
        CheckDxStateResult(hr0, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);
        int32_t hr1 = g_pDxStateContext->m_pDevice->SetStreamSource(1, NULL, 0, 0);
        CheckDxStateResult(hr1, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);
        g_pD3DDevice->SetIndices(NULL);
        g_pD3DDevice->SetTexture(0, NULL);
        g_pD3DDevice->SetTexture(1, NULL);
        g_pD3DDevice->SetTexture(2, NULL);
        g_pD3DDevice->SetTexture(3, NULL);
    }

    g_shaderPoolManager.ReleaseAll();

    for (uint32_t i = 0; i < 56; i++) {
        IUnknownObj* pRes = *g_aShaderResourceSlots[i].m_ppResource;
        if (pRes != NULL) {
            pRes->Release();
        }
    }

    g_bufferPoolA.Release();
    g_bufferPoolB.Release();
    g_bufferPoolC.Release();
    g_bufferPoolD.Release();
    g_bufferPoolE.Release();

    if (g_pRenderSurfaceA != NULL) {
        g_pRenderSurfaceA->Release();
        g_pRenderSurfaceA = NULL;
    }
    if (g_pRenderSurfaceB != NULL) {
        g_pRenderSurfaceB->Release();
        g_pRenderSurfaceB = NULL;
    }
    if (g_pRenderSurfaceC != NULL) {
        g_pRenderSurfaceC->Release();
        g_pRenderSurfaceC = NULL;
    }

    ReleasePostProcessBuffers();

    if (g_bDeviceResetPending != 0) {
        PreserveManagedResources();
        ReleaseSwapChainTargets();
        return;
    }

    g_aRenderHandlesA.Resize(0);
    g_aRenderHandlesB.Resize(0);
    g_aRenderHandlesC.Resize(0);
    g_aVertexDeclRecords.Resize(0);

    ReleaseSwapChainTargets();
}
