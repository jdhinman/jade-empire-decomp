// Function: je_render_0059b390
// Address:  0x0059b390 (573 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:32.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b390
/*
 * Notes:
 * Purpose: sub_0059b390 (Aurora_Renderer_D3D9.cpp) performs two-mode teardown of renderer-tracked texture and resource lists controlled by a global mode flag (g_bFullShutdown). On full shutdown (g_bFullShutdown != 0), it invokes je_render_005d5120 twice, repeatedly deletes g_aTextures.element[0] while g_aTextures.num > 0 (relying on the virtual destructor of CTextureResource to unregister itself from g_aTextures), deletes and clears the global CManagedObject singleton pointer if non-null, and releases all five global CExoArrayList buffers via Allocate(0) followed by num = 0. On soft release / device reset (g_bFullShutdown == 0), it iterates g_aTextures[0..num-1]; for each texture with a non-null pixel buffer at +0x34, it calls je_render_0059a3b0(m_nHeight * m_nWidth, m_pPixelData), frees the buffer with delete[], clears +0x34 to 0, and unconditionally clears the handle/state dword at +0x4c to 0.
 * 
 * Struct layouts & offsets:
 * - CTextureResource: +0x00 vtable (virtual destructor at slot 0, invoked via scalar deleting destructor flag 1), +0x34 uint8_t* m_pPixelData, +0x4c uint32_t m_nDeviceHandle, +0x96 int16_t m_nWidth, +0x98 int16_t m_nHeight.
 * - CExoArrayList<T>: +0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size.
 * 
 * ABI & codegen rationale: Takes zero stack arguments and does not read ECX (compiles identically as a zero-arg __cdecl function or an unused-this member method). Calling CExoArrayList::Allocate(0) directly without an extra wrapper lets MSVC .NET 2003 (/O2 /Ob2) inline all five calls; constant-propagating s = 0 turns nCopy = (num > s) ? s : num into the branchless sequence xor ecx,ecx; cmp eax,ebp; setg cl; sub ecx,1; and ecx,eax while retaining the copy loop (with 2-byte mov edi,edi loop alignment on the first list). Each list's post-delete[] num = 0 store is scheduled into the subsequent list's zero-store block, with the fifth list's num = 0 placed immediately before pop ebp; ret. In the soft-release path, both je_render_0059a3b0 and operator delete[] use __cdecl, so MSVC batches their stack cleanup into a single add esp, 0xc.
 * 
 * Edge cases: Null elements in g_aTextures during full shutdown skip the virtual destructor without reloading num (preserving EAX); a null g_pResourceManager skips both deletion and the g_aTextures.num reload; empty CExoArrayLists skip delete[] when element is null; textures with null m_pPixelData still have m_nDeviceHandle cleared to 0.
 */

#include "je_common.h"

struct RenderResource {
    virtual ~RenderResource();
    uint8_t m_pad04[0x30];
    uint8_t* m_pPixelData;
    uint8_t m_pad38[0x14];
    uint32_t m_nState4C;
    uint8_t m_pad50[0x46];
    int16_t m_nWidth;
    int16_t m_nHeight;
};

struct RenderManager {
    virtual ~RenderManager();
};

template <typename T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocSize;

    void Allocate(int32_t newSize) {
        T* oldData = m_pData;
        if (newSize > 0) {
            m_pData = new T[newSize];
        } else {
            m_pData = 0;
        }
        m_nAllocSize = newSize;
        int32_t copyCount = (m_nCount > newSize) ? newSize : m_nCount;
        for (int32_t i = 0; i < copyCount; i++) {
            m_pData[i] = oldData[i];
        }
        if (oldData != 0) {
            delete[] oldData;
        }
    }

    void SetSize(int32_t newSize) {
        Allocate(newSize);
        m_nCount = newSize;
    }
};

extern int32_t g_bFullShutdown;
extern RenderManager* g_pRenderManager;
extern CExoArrayList<RenderResource*> g_aResources;
extern CExoArrayList<void*> g_aList1;
extern CExoArrayList<void*> g_aList2;
extern CExoArrayList<void*> g_aList3;
extern CExoArrayList<void*> g_aList4;

extern void FlushRenderQueue();
extern void ReleaseResourcePixels(int32_t count, void* data);

void sub_0059b390() {
    if (g_bFullShutdown != 0) {
        FlushRenderQueue();
        FlushRenderQueue();
        while (g_aResources.m_nCount > 0) {
            delete g_aResources.m_pData[0];
        }
        if (g_pRenderManager != 0) {
            delete g_pRenderManager;
            g_pRenderManager = 0;
        }
        g_aResources.SetSize(0);
        g_aList1.SetSize(0);
        g_aList2.SetSize(0);
        g_aList3.SetSize(0);
        g_aList4.SetSize(0);
    } else {
        for (int32_t i = 0; i < g_aResources.m_nCount; i++) {
            RenderResource* res = g_aResources.m_pData[i];
            if (res->m_pPixelData != 0) {
                ReleaseResourcePixels(res->m_nHeight * res->m_nWidth, res->m_pPixelData);
                delete[] res->m_pPixelData;
                res->m_pPixelData = 0;
            }
            res->m_nState4C = 0;
        }
    }
}
