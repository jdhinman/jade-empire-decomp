// Function: je_render_0063cef0
// Address:  0x0063cef0 (601 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:11:25.392Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063cef0
/*
 * Notes:
 * Resizes an existing vertex or index buffer managed by the Direct3D 9 renderer buffer pool (Aurora_Renderer_D3D9.cpp), preserving existing data up to min(oldSize, newSize).
 * 
 * Handle encoding and early exit:
 * - handle == 0xFFFFFFFF (-1) is treated as an invalid/sentinel handle and immediately returns true without side effects.
 * - Bit 31 (0x80000000) selects the buffer kind: set means a vertex buffer (index = handle & 0x7FFFFFFF), clear means an index buffer (index = handle).
 * 
 * Struct layout (this in ECX):
 * - +0x10: IDirect3DVertexBuffer9** m_pVertexBuffers (GPU vertex buffer array)
 * - +0x18: uint32_t* m_pVertexBufferSizes (byte sizes of vertex buffers)
 * - +0x1C: void** m_pVertexBufferSysMem (16-byte aligned system-memory mirror buffers)
 * - +0x30: IDirect3DIndexBuffer9** m_pIndexBuffers (GPU index buffer array)
 * - +0x38: uint32_t* m_pIndexBufferSizes (byte sizes of index buffers)
 * - +0x44: uint8_t** m_pIndexBufferSysMem (heap-allocated system-memory mirror buffers)
 * 
 * Behavior and edge cases:
 * - Vertex buffer path: if m_pVertexBuffers[index] is non-null, queries its D3DVERTEXBUFFER_DESC (zero-initialized via memset) via GetDesc (vtable +0x34), allocates a replacement via IDirect3DDevice9::CreateVertexBuffer (vtable +0x68) with the same Usage, FVF, and Pool, locks it (+0x2C), copies copySize bytes from the system-memory mirror, unlocks (+0x30), and releases the old buffer (+0x08). If CreateVertexBuffer returns a negative HRESULT, returns false without modifying any pool arrays. Regardless of whether the D3D VB existed, reallocates the 16-byte aligned system-memory mirror with _aligned_malloc/_aligned_free, copies copySize bytes, and updates m_pVertexBufferSysMem, m_pVertexBuffers (writing NULL if none existed), and m_pVertexBufferSizes.
 * - Index buffer path: if m_pIndexBuffers[handle] is non-null, queries D3DINDEXBUFFER_DESC (uninitialized prior to GetDesc), creates a replacement with hardcoded D3DFMT_INDEX16 (0x65) via CreateIndexBuffer (vtable +0x6C), copies copySize bytes from the system-memory mirror, releases the old buffer, and updates m_pIndexBuffers and m_pIndexBufferSizes inside the non-null check (note: if the D3D IB slot is null, m_pIndexBufferSizes is not updated). Always reallocates the system-memory mirror using operator new[]/delete[] and updates m_pIndexBufferSysMem.
 * 
 * ABI & codegen notes:
 * - __thiscall method with 3 stack arguments (ret 0xC) and 0x24-byte local frame (copySize, lockedData, oldVB/oldIB, and 24-byte D3DVERTEXBUFFER_DESC/20-byte D3DINDEXBUFFER_DESC).
 * - Testing handle & 0x80000000 emits test ebp, ebp / jns instead of signed cmp, keeping register allocation aligned. Using the ternary min expression for copySize and memset(&desc, 0, sizeof(desc)) matches all 223 instructions exactly.
 */

#include "je_common.h"
#include <string.h>

extern "C" void* __cdecl _aligned_malloc(size_t size, size_t alignment);
extern "C" void __cdecl _aligned_free(void* memblock);

struct D3DVERTEXBUFFER_DESC {
    uint32_t Format;
    uint32_t Type;
    uint32_t Usage;
    uint32_t Pool;
    uint32_t Size;
    uint32_t FVF;
};

struct D3DINDEXBUFFER_DESC {
    uint32_t Format;
    uint32_t Type;
    uint32_t Usage;
    uint32_t Pool;
    uint32_t Size;
};

struct IDirect3DVertexBuffer9 {
    virtual int32_t __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall GetDevice(void**) = 0;
    virtual int32_t __stdcall SetPrivateData() = 0;
    virtual int32_t __stdcall GetPrivateData() = 0;
    virtual int32_t __stdcall FreePrivateData() = 0;
    virtual uint32_t __stdcall SetPriority(uint32_t) = 0;
    virtual uint32_t __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual uint32_t __stdcall GetType() = 0;
    virtual int32_t __stdcall Lock(uint32_t OffsetToLock, uint32_t SizeToLock, void** ppbData, uint32_t Flags) = 0;
    virtual int32_t __stdcall Unlock() = 0;
    virtual int32_t __stdcall GetDesc(D3DVERTEXBUFFER_DESC* pDesc) = 0;
};

struct IDirect3DIndexBuffer9 {
    virtual int32_t __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall GetDevice(void**) = 0;
    virtual int32_t __stdcall SetPrivateData() = 0;
    virtual int32_t __stdcall GetPrivateData() = 0;
    virtual int32_t __stdcall FreePrivateData() = 0;
    virtual uint32_t __stdcall SetPriority(uint32_t) = 0;
    virtual uint32_t __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual uint32_t __stdcall GetType() = 0;
    virtual int32_t __stdcall Lock(uint32_t OffsetToLock, uint32_t SizeToLock, void** ppbData, uint32_t Flags) = 0;
    virtual int32_t __stdcall Unlock() = 0;
    virtual int32_t __stdcall GetDesc(D3DINDEXBUFFER_DESC* pDesc) = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0;
    virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0;
    virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0;
    virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0;
    virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0;
    virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0;
    virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0;
    virtual void __stdcall Slot25() = 0;
    virtual int32_t __stdcall CreateVertexBuffer(uint32_t Length, uint32_t Usage, uint32_t FVF, uint32_t Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle) = 0;
    virtual int32_t __stdcall CreateIndexBuffer(uint32_t Length, uint32_t Usage, uint32_t Format, uint32_t Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void** pSharedHandle) = 0;
};

struct AuroraBufferPool {
    uint32_t pad00[4];
    IDirect3DVertexBuffer9** m_pVertexBuffers;
    uint32_t pad14;
    uint32_t* m_pVertexBufferSizes;
    void** m_pVertexBufferSysMem;
    uint32_t pad20[4];
    IDirect3DIndexBuffer9** m_pIndexBuffers;
    uint32_t pad34;
    uint32_t* m_pIndexBufferSizes;
    uint32_t pad3C[2];
    uint8_t** m_pIndexBufferSysMem;

    bool sub_0063cef0(uint32_t handle, uint32_t newSize, IDirect3DDevice9* device);
};

bool AuroraBufferPool::sub_0063cef0(uint32_t handle, uint32_t newSize, IDirect3DDevice9* device) {
    if (handle == 0xffffffff) {
        return true;
    }
    if (handle & 0x80000000) {
        uint32_t index = handle & 0x7fffffff;
        IDirect3DVertexBuffer9* newVB = 0;
        uint32_t copySize = (m_pVertexBufferSizes[index] < newSize) ? m_pVertexBufferSizes[index] : newSize;
        if (m_pVertexBuffers[index] != 0) {
            IDirect3DVertexBuffer9* oldVB = m_pVertexBuffers[index];
            D3DVERTEXBUFFER_DESC desc;
            memset(&desc, 0, sizeof(desc));
            oldVB->GetDesc(&desc);
            if (device->CreateVertexBuffer(newSize, desc.Usage, desc.FVF, desc.Pool, &newVB, 0) < 0) {
                return false;
            }
            void* lockedData;
            newVB->Lock(0, 0, &lockedData, 0);
            memcpy(lockedData, m_pVertexBufferSysMem[index], copySize);
            newVB->Unlock();
            oldVB->Release();
        }
        void* newSysMem = _aligned_malloc(newSize, 16);
        memcpy(newSysMem, m_pVertexBufferSysMem[index], copySize);
        _aligned_free(m_pVertexBufferSysMem[index]);
        m_pVertexBufferSysMem[index] = newSysMem;
        m_pVertexBuffers[index] = newVB;
        m_pVertexBufferSizes[index] = newSize;
        return true;
    } else {
        uint32_t copySize = (m_pIndexBufferSizes[handle] < newSize) ? m_pIndexBufferSizes[handle] : newSize;
        if (m_pIndexBuffers[handle] != 0) {
            IDirect3DIndexBuffer9* oldIB = m_pIndexBuffers[handle];
            D3DINDEXBUFFER_DESC desc;
            oldIB->GetDesc(&desc);
            IDirect3DIndexBuffer9* newIB;
            if (device->CreateIndexBuffer(newSize, desc.Usage, 0x65, desc.Pool, &newIB, 0) < 0) {
                return false;
            }
            void* lockedData;
            newIB->Lock(0, 0, &lockedData, 0);
            memcpy(lockedData, m_pIndexBufferSysMem[handle], copySize);
            newIB->Unlock();
            oldIB->Release();
            m_pIndexBuffers[handle] = newIB;
            m_pIndexBufferSizes[handle] = newSize;
        }
        uint8_t* newSysMem = new uint8_t[newSize];
        memcpy(newSysMem, m_pIndexBufferSysMem[handle], copySize);
        delete[] m_pIndexBufferSysMem[handle];
        m_pIndexBufferSysMem[handle] = newSysMem;
        return true;
    }
}
