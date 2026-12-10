// Function: je_render_0063d340
// Address:  0x0063d340 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:14:52.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d340
/*
 * Notes:
 * CDx9BufferBackupManager::RestoreManagedBuffers (0x0063D340, 396 bytes, Aurora_Renderer_D3D9.cpp) recreates Direct3D9 vertex and index buffers after a device reset and restores their backed-up contents from system memory.
 * 
 * Parameters & Layout:
 * - this (CDx9BufferBackupManager*): buffer tracking manager with m_nNumVertexBuffers (+0x00), m_ppVertexBuffers (+0x10), m_pnVertexBufferSizes (+0x18), m_ppVertexBackupData (+0x1C), m_nNumIndexBuffers (+0x20), m_ppIndexBuffers (+0x30), m_pnIndexBufferSizes (+0x38), m_ppIndexBackupData (+0x44), m_pVBDescs (+0x48, SD3DVertexBufferDesc*, 0x18-byte D3DVERTEXBUFFER_DESC array), and m_pIBDescs (+0x4C, SD3DIndexBufferDesc*, 0x14-byte D3DINDEXBUFFER_DESC array).
 * - Global g_pD3D9Device (0x0076F4F8): active IDirect3DDevice9* used to invoke CreateVertexBuffer (vtable +0x68) and CreateIndexBuffer (vtable +0x6C).
 * 
 * Algorithm & Side Effects:
 * Caches g_pD3D9Device locally and exits immediately if m_pVBDescs (+0x48) is null. Otherwise, loops over all m_nNumVertexBuffers entries: whenever m_pVBDescs[i].m_nSize > 0, creates a new D3D9 vertex buffer using m_pnVertexBufferSizes[i] and the saved Usage, FVF, and Pool descriptors, locks the entire buffer (vtable +0x2C), copies m_ppVertexBackupData[i] into the locked pointer via inline rep movsd/movsb memcpy, unlocks (vtable +0x30), and stores the new handle into m_ppVertexBuffers[i]. Performs the symmetrical restore loop over m_nNumIndexBuffers using m_pIBDescs[i] (Usage, Format, Pool) and m_ppIndexBackupData[i]. Finally frees both m_pVBDescs and m_pIBDescs via delete[] and clears both pointers to null.
 * 
 * Modding & Codegen Notes:
 * Part of Jade Empire's Alt-Tab / D3D9 device-lost recovery pipeline; graphics wrapper mods (DXVK/D3D9Ex) interact closely with this restore pass. Caching g_pD3D9Device before the null guard and declaring pIB, pLockedData, and pVB before both loops reproduces the exact 0x14-byte stack frame and slot offsets.
 */

#include "je_common.h"
#include <string.h>

struct SD3DVertexBufferDesc {
    unsigned int m_nFormat;
    unsigned int m_nType;
    unsigned long m_nUsage;
    unsigned int m_nPool;
    unsigned int m_nSize;
    unsigned long m_nFVF;
};

struct SD3DIndexBufferDesc {
    unsigned int m_nFormat;
    unsigned int m_nType;
    unsigned long m_nUsage;
    unsigned int m_nPool;
    unsigned int m_nSize;
};

class ID3D9VertexBuffer {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0;
    virtual long __stdcall Lock(unsigned int nOffset, unsigned int nSize, void** ppData, unsigned long nFlags) = 0;
    virtual long __stdcall Unlock() = 0;
};

class ID3D9IndexBuffer {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0;
    virtual long __stdcall Lock(unsigned int nOffset, unsigned int nSize, void** ppData, unsigned long nFlags) = 0;
    virtual long __stdcall Unlock() = 0;
};

class ID3D9Device {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0;
    virtual long __stdcall CreateVertexBuffer(unsigned int nLength, unsigned long nUsage, unsigned long nFVF, unsigned int nPool, ID3D9VertexBuffer** ppVB, void** pSharedHandle) = 0;
    virtual long __stdcall CreateIndexBuffer(unsigned int nLength, unsigned long nUsage, unsigned int nFormat, unsigned int nPool, ID3D9IndexBuffer** ppIB, void** pSharedHandle) = 0;
};

extern ID3D9Device* g_pD3D9Device;

class CDx9BufferBackupManager {
public:
    unsigned int m_nNumVertexBuffers;
    unsigned char m_pad04[0x0C];
    ID3D9VertexBuffer** m_ppVertexBuffers;
    unsigned char m_pad14[0x04];
    unsigned int* m_pnVertexBufferSizes;
    void** m_ppVertexBackupData;
    unsigned int m_nNumIndexBuffers;
    unsigned char m_pad24[0x0C];
    ID3D9IndexBuffer** m_ppIndexBuffers;
    unsigned char m_pad34[0x04];
    unsigned int* m_pnIndexBufferSizes;
    unsigned char m_pad3C[0x08];
    void** m_ppIndexBackupData;
    SD3DVertexBufferDesc* m_pVBDescs;
    SD3DIndexBufferDesc* m_pIBDescs;

    void RestoreManagedBuffers();
};

void CDx9BufferBackupManager::RestoreManagedBuffers() {
    ID3D9Device* pDevice = g_pD3D9Device;
    if (m_pVBDescs != 0) {
        unsigned int i;
        ID3D9IndexBuffer* pIB;
        void* pLockedData;
        ID3D9VertexBuffer* pVB;
        for (i = 0; i < m_nNumVertexBuffers; ++i) {
            if (m_pVBDescs[i].m_nSize > 0) {
                pDevice->CreateVertexBuffer(
                    m_pnVertexBufferSizes[i],
                    m_pVBDescs[i].m_nUsage,
                    m_pVBDescs[i].m_nFVF,
                    m_pVBDescs[i].m_nPool,
                    &pVB,
                    0
                );
                pVB->Lock(0, 0, &pLockedData, 0);
                memcpy(pLockedData, m_ppVertexBackupData[i], m_pnVertexBufferSizes[i]);
                pVB->Unlock();
                m_ppVertexBuffers[i] = pVB;
            }
        }
        for (i = 0; i < m_nNumIndexBuffers; ++i) {
            if (m_pIBDescs[i].m_nSize > 0) {
                pDevice->CreateIndexBuffer(
                    m_pnIndexBufferSizes[i],
                    m_pIBDescs[i].m_nUsage,
                    m_pIBDescs[i].m_nFormat,
                    m_pIBDescs[i].m_nPool,
                    &pIB,
                    0
                );
                pIB->Lock(0, 0, &pLockedData, 0);
                memcpy(pLockedData, m_ppIndexBackupData[i], m_pnIndexBufferSizes[i]);
                pIB->Unlock();
                m_ppIndexBuffers[i] = pIB;
            }
        }
        if (m_pVBDescs) {
            delete[] m_pVBDescs;
            m_pVBDescs = 0;
        }
        if (m_pIBDescs) {
            delete[] m_pIBDescs;
            m_pIBDescs = 0;
        }
    }
}
