// Function: je_render_005d2430
// Address:  0x005d2430 (601 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:09:37.385Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d2430
/*
 * Notes:
 * Function purpose: Renderer state initialization routine in Aurora_Renderer_D3D9.cpp (VA 0x005d2430, 601 bytes, called by je_render_005ff4f0). It creates four global Direct3D matrix stacks via D3DXCreateMatrixStack(0, &stack) with immediate early return on any negative HRESULT failure, initializes all four stacks to the identity matrix via ID3DXMatrixStack::LoadIdentity(), sets a global default RGBA Vector4 color constant to (0.8f, 0.8f, 0.8f, 1.0f), clears three global CExoArrayList containers (two 4-byte integer/handle lists sharing Allocate instantiation je_render_0059a2d0 and one 4-byte pointer list using je_render_00648350) via SetSize(0), and appends 16 zero-initialized entries to each list via Add(0).
 * 
 * Struct layouts and offsets:
 * - ID3DXMatrixStack (COM interface): vtable +0x00 QueryInterface, +0x04 AddRef, +0x08 Release, +0x0C Pop, +0x10 Push, +0x14 LoadIdentity (__stdcall, pushes interface pointer on stack).
 * - CExoArrayList<T> (12 bytes): +0x00 T* m_pData, +0x04 int32_t m_nLength, +0x08 int32_t m_nAllocatedSize.
 * - Vector4 (16 bytes): +0x00 x (0.8f / 0x3f4ccccd), +0x04 y (0.8f), +0x08 z (0.8f), +0x0C w (1.0f / 0x3f800000).
 * 
 * ABI and codegen rationale: Takes no stack arguments and does not read ECX; returns void. MSVC .NET 2003 shrink-wraps ebx/ebp/esi pushes past the four FAILED(hr) early returns while keeping edi=0 live across the entire function. Under /O2 /Ob2 /G7, SetSize(0)->Allocate(0) is inlined because nSize==0 eliminates operator new[], leaving the branchless min(nOld, 0) idiom (setg/sub 1/and), the residual copy loop, and conditional operator delete[] (je_crt_006b423a), while Add(0) retains out-of-line __thiscall Allocate calls with geometric growth (0 -> 8 -> 16) and uses ebp=1 with add/sub instead of inc/dec.
 * 
 * Edge cases and modding notes: If any of the four D3DXCreateMatrixStack calls fails (HRESULT < 0), previously created matrix stacks are not released before returning, and neither the default color nor the three 16-entry arrays are initialized. Modders increasing texture stage or renderer slot counts beyond 16 should update the 16-iteration pre-population loop here in tandem with callers in je_render_005ff4f0.
 */

#include "je_common.h"

struct ID3DXMatrixStack {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual long __stdcall Pop() = 0;
    virtual long __stdcall Push() = 0;
    virtual long __stdcall LoadIdentity() = 0;
};

extern "C" long __stdcall D3DXCreateMatrixStack(uint32_t flags, ID3DXMatrixStack** ppStack);

template <typename T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nLength;
    int32_t m_nAllocatedSize;

    void Allocate(int32_t nSize) {
        T* pOld = m_pData;
        int32_t nOld = m_nAllocatedSize;
        if (nSize > 0) {
            m_pData = new T[nSize];
        } else {
            m_pData = 0;
        }
        m_nAllocatedSize = nSize;
        int32_t nCopy = (nOld > nSize) ? nSize : nOld;
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nLength = nSize;
    }

    void Add(T value) {
        if (m_nLength == m_nAllocatedSize) {
            Allocate(m_nAllocatedSize ? m_nAllocatedSize * 2 : 8);
        }
        m_pData[m_nLength] = value;
        ++m_nLength;
    }
};

ID3DXMatrixStack* g_pMatrixStack0;
ID3DXMatrixStack* g_pMatrixStack1;
ID3DXMatrixStack* g_pMatrixStack2;
ID3DXMatrixStack* g_pMatrixStack3;

Vector4 g_vDefaultColor;

CExoArrayList<uint32_t> g_arrList0;
CExoArrayList<uint32_t> g_arrList1;
CExoArrayList<void*> g_arrList2;

void sub_005d2430() {
    if (D3DXCreateMatrixStack(0, &g_pMatrixStack0) < 0) {
        return;
    }
    if (D3DXCreateMatrixStack(0, &g_pMatrixStack1) < 0) {
        return;
    }
    if (D3DXCreateMatrixStack(0, &g_pMatrixStack2) < 0) {
        return;
    }
    if (D3DXCreateMatrixStack(0, &g_pMatrixStack3) < 0) {
        return;
    }

    g_pMatrixStack0->LoadIdentity();
    g_pMatrixStack1->LoadIdentity();
    g_pMatrixStack2->LoadIdentity();
    g_pMatrixStack3->LoadIdentity();

    g_vDefaultColor.x = 0.8f;
    g_vDefaultColor.y = 0.8f;
    g_vDefaultColor.z = 0.8f;
    g_vDefaultColor.w = 1.0f;

    g_arrList0.SetSize(0);
    g_arrList1.SetSize(0);
    g_arrList2.SetSize(0);

    for (int32_t i = 0; i < 16; ++i) {
        g_arrList0.Add(0);
        g_arrList1.Add(0);
        g_arrList2.Add(0);
    }
}
