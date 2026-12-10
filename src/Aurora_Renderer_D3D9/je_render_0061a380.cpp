// Function: je_render_0061a380
// Address:  0x0061a380 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:50:41.005Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a380
/*
 * Notes:
 * Subsystem: Aurora D3D9 animation/vertex buffer allocator (Aurora_Renderer_D3D9 / CAurAnimBuffer).
 * Role: CAurAnimBuffer::AllocateBuffers() releases any previously allocated buffer, computes the byte size from the attached CAurTrackSource's stride and element count, allocates primary and secondary working buffers, and initializes both via virtual InitializeBuffer.
 * Parameters and struct layout:
 * - this (ecx): CAurAnimBuffer with virtual ReleaseBuffers() at vtable +0x18 and InitializeBuffer(void*, int) at vtable +0x1C.
 * - Fields: m_pSource (+0x04), m_pExistingBuffer (+0x0C), m_pPrimaryBuffer (+0x38), m_pSecondaryBuffer (+0x3C), m_nCurrentOffset (+0x40).
 * - CAurTrackSource vtable: GetElementCount() at +0x68, GetElementStride() at +0x6C.
 * Algorithm and side effects:
 * If m_pExistingBuffer (+0x0C) is non-null, calls virtual ReleaseBuffers(). Resets m_nCurrentOffset (+0x40) to 0, computes nBytes = pSrc->GetElementStride() * pSrc->GetElementCount(), allocates m_pPrimaryBuffer and m_pSecondaryBuffer via CRT operator new[], and initializes each buffer by calling virtual InitializeBuffer(pBuf, m_pSource->GetElementCount()).
 * Modding hooks and codegen details:
 * High-poly model or custom animation buffer mods can trace double-buffered track allocation sizes here. MSVC 7.1 caches `this` in esi, keeps nBytes in ebx across both allocations, and delays `add esp, 8` until both operator new[] calls finish.
 */

#include "je_common.h"

class CAurTrackSource {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual int GetElementCount();
    virtual int GetElementStride();
};

class CAurAnimBuffer {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void ReleaseBuffers();
    virtual void InitializeBuffer(void* pBuffer, int nCount);

    CAurTrackSource* m_pSource;
    unsigned char m_pad08[0x4];
    void* m_pExistingBuffer;
    unsigned char m_pad10[0x28];
    void* m_pPrimaryBuffer;
    void* m_pSecondaryBuffer;
    int m_nCurrentOffset;

    void AllocateBuffers();
};

void CAurAnimBuffer::AllocateBuffers() {
    if (m_pExistingBuffer != 0) {
        ReleaseBuffers();
    }
    m_nCurrentOffset = 0;
    int nBytes = m_pSource->GetElementStride() * m_pSource->GetElementCount();
    m_pPrimaryBuffer = new unsigned char[nBytes];
    m_pSecondaryBuffer = new unsigned char[nBytes];
    InitializeBuffer(m_pPrimaryBuffer, m_pSource->GetElementCount());
    InitializeBuffer(m_pSecondaryBuffer, m_pSource->GetElementCount());
}
