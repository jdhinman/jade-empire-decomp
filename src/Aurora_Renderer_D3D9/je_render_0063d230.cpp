// Function: je_render_0063d230
// Address:  0x0063d230 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:44:15.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d230
/*
 * Notes:
 * CD3DBufferPoolManager::ReleaseManagedBuffersForDeviceReset snapshots the Direct3D 8 descriptor metadata for all active vertex and index buffers and releases their COM objects prior to a graphics device reset.
 * 
 * Parameters & Layout:
 * - this (ECX): CD3DBufferPoolManager* containing m_nNumVertexBuffers (uint32_t at +0x00), m_ppVertexBuffers (IDirect3DVertexBuffer8** at +0x10), m_nNumIndexBuffers (uint32_t at +0x20), m_ppIndexBuffers (IDirect3DIndexBuffer8** at +0x30), m_pVBDescs (CD3DVertexBufferDesc* at +0x48, stride 0x18 bytes), and m_pIBDescs (CD3DIndexBufferDesc* at +0x4C, stride 0x14 bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates m_pVBDescs = new CD3DVertexBufferDesc[m_nNumVertexBuffers] and zero-initializes it with memset.
 * 2. Allocates m_pIBDescs = new CD3DIndexBufferDesc[m_nNumIndexBuffers] and zero-initializes it with memset.
 * 3. Loops i over 0..m_nNumVertexBuffers - 1: for each non-null vertex buffer, calls COM vtable slot +0x34 (GetDesc) into &m_pVBDescs[i], then performs a SAFE_RELEASE (re-checking non-null, calling COM Release at vtable +0x8, and zeroing m_ppVertexBuffers[i]).
 * 4. Repeats the same descriptor backup and SAFE_RELEASE pass for all index buffers 0..m_nNumIndexBuffers - 1 into m_pIBDescs.
 * 
 * Codegen Details:
 * Declaring the COM methods with __stdcall and expanding the redundant null check inside the SAFE_RELEASE block reproduces both inline rep stosd/stosb memsets, the 0x18 and 0x14 induction strides, and all 109 instructions identically.
 */

#include <string.h>

struct CD3DVertexBufferDesc {
    uint32_t m_aFields[6];
};

struct CD3DIndexBufferDesc {
    uint32_t m_aFields[5];
};

class IDirect3DVertexBuffer8 {
public:
    virtual int32_t __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall Slot0C() = 0;
    virtual int32_t __stdcall Slot10() = 0;
    virtual int32_t __stdcall Slot14() = 0;
    virtual int32_t __stdcall Slot18() = 0;
    virtual int32_t __stdcall Slot1C() = 0;
    virtual int32_t __stdcall Slot20() = 0;
    virtual int32_t __stdcall Slot24() = 0;
    virtual int32_t __stdcall Slot28() = 0;
    virtual int32_t __stdcall Slot2C() = 0;
    virtual int32_t __stdcall Slot30() = 0;
    virtual int32_t __stdcall GetDesc(CD3DVertexBufferDesc* pDesc) = 0;
};

class IDirect3DIndexBuffer8 {
public:
    virtual int32_t __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall Slot0C() = 0;
    virtual int32_t __stdcall Slot10() = 0;
    virtual int32_t __stdcall Slot14() = 0;
    virtual int32_t __stdcall Slot18() = 0;
    virtual int32_t __stdcall Slot1C() = 0;
    virtual int32_t __stdcall Slot20() = 0;
    virtual int32_t __stdcall Slot24() = 0;
    virtual int32_t __stdcall Slot28() = 0;
    virtual int32_t __stdcall Slot2C() = 0;
    virtual int32_t __stdcall Slot30() = 0;
    virtual int32_t __stdcall GetDesc(CD3DIndexBufferDesc* pDesc) = 0;
};

class CD3DBufferPoolManager {
public:
    uint32_t m_nNumVertexBuffers;
    uint8_t m_pad04[0x0C];
    IDirect3DVertexBuffer8** m_ppVertexBuffers;
    uint8_t m_pad14[0x0C];
    uint32_t m_nNumIndexBuffers;
    uint8_t m_pad24[0x0C];
    IDirect3DIndexBuffer8** m_ppIndexBuffers;
    uint8_t m_pad34[0x14];
    CD3DVertexBufferDesc* m_pVBDescs;
    CD3DIndexBufferDesc* m_pIBDescs;

    void ReleaseManagedBuffersForDeviceReset();
};

void CD3DBufferPoolManager::ReleaseManagedBuffersForDeviceReset() {
    m_pVBDescs = new CD3DVertexBufferDesc[m_nNumVertexBuffers];
    memset(m_pVBDescs, 0, sizeof(CD3DVertexBufferDesc) * m_nNumVertexBuffers);

    m_pIBDescs = new CD3DIndexBufferDesc[m_nNumIndexBuffers];
    memset(m_pIBDescs, 0, sizeof(CD3DIndexBufferDesc) * m_nNumIndexBuffers);

    for (uint32_t i = 0; i < m_nNumVertexBuffers; ++i) {
        if (m_ppVertexBuffers[i]) {
            m_ppVertexBuffers[i]->GetDesc(&m_pVBDescs[i]);
            if (m_ppVertexBuffers[i]) {
                m_ppVertexBuffers[i]->Release();
                m_ppVertexBuffers[i] = 0;
            }
        }
    }

    for (uint32_t i = 0; i < m_nNumIndexBuffers; ++i) {
        if (m_ppIndexBuffers[i]) {
            m_ppIndexBuffers[i]->GetDesc(&m_pIBDescs[i]);
            if (m_ppIndexBuffers[i]) {
                m_ppIndexBuffers[i]->Release();
                m_ppIndexBuffers[i] = 0;
            }
        }
    }
}
