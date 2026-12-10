// Function: je_render_0063d620
// Address:  0x0063d620 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:02:50.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d620
/*
 * Notes:
 * CD3DBufferPoolManager::UnlockBuffer finalizes a pending shadow-buffer lock on either a Direct3D 8 vertex buffer (sign bit set in nHandle) or index buffer, uploading modified shadow bytes to the hardware buffer unless locked read-only, and removes the lock entry.
 * 
 * Parameters & Layout:
 * - this (ECX): CD3DBufferPoolManager* containing m_ppVertexBuffers (+0x10), m_ppVBShadowData (+0x1C), m_ppIndexBuffers (+0x30), and m_ppIBShadowData (+0x44).
 * - nHandle ([esp+4]): uint32_t buffer handle (0xFFFFFFFF invalid; bit 31 = 1 denotes vertex buffer indexed by nHandle & 0x7FFFFFFF; bit 31 = 0 denotes index buffer).
 * - Global CBufferLockArray g_aPendingBufferLocks stores 16-byte CBufferLockRecord entries (m_nHandle, m_nLockFlags, m_nOffset, m_nSize).
 * 
 * Algorithm & Side Effects:
 * 1. Linearly searches g_aPendingBufferLocks for nHandle via FindByHandle(nHandle); returns immediately if nHandle == 0xFFFFFFFF or not found.
 * 2. Unless lock flags contain D3DLOCK_READONLY (0x10), locks the target hardware buffer at (m_nOffset, m_nSize), copies m_nSize bytes from the shadow buffer + m_nOffset into the locked memory, unlocks the COM buffer, and for index buffers calls OnIndexBufferUnlocked(nHandle).
 * 3. Removes the lock record via g_aPendingBufferLocks.RemoveAt(nLockIndex).
 * 
 * Codegen Details:
 * Inlining FindByHandle(), testing (nHandle & 0x80000000) for jns, and declaring pLockedData locally inside each branch assigns pLockedData to -0x4 and nLockIndex to the dead +0x8 parameter slot while still hoisting all four Lock() arguments, matching all 99 instructions identically.
 */

#include <string.h>

struct CBufferLockRecord {
    uint32_t m_nHandle;
    uint32_t m_nLockFlags;
    uint32_t m_nOffset;
    uint32_t m_nSize;
};

class CBufferLockArray {
public:
    CBufferLockRecord* m_pElements;
    int32_t m_nNumUsed;
    int32_t m_nArraySize;

    int32_t FindByHandle(uint32_t nHandle) {
        for (int32_t i = 0; i < m_nNumUsed; ++i) {
            if (m_pElements[i].m_nHandle == nHandle) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int32_t nIndex);
};

extern CBufferLockArray g_aPendingBufferLocks;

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
    virtual int32_t __stdcall Lock(uint32_t nOffset, uint32_t nSize, uint8_t** ppData, uint32_t nFlags) = 0;
    virtual int32_t __stdcall Unlock() = 0;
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
    virtual int32_t __stdcall Lock(uint32_t nOffset, uint32_t nSize, uint8_t** ppData, uint32_t nFlags) = 0;
    virtual int32_t __stdcall Unlock() = 0;
};

class CD3DBufferPoolManager {
public:
    uint8_t m_pad00[0x10];
    IDirect3DVertexBuffer8** m_ppVertexBuffers;
    uint8_t m_pad14[0x08];
    uint8_t** m_ppVBShadowData;
    uint8_t m_pad20[0x10];
    IDirect3DIndexBuffer8** m_ppIndexBuffers;
    uint8_t m_pad34[0x10];
    uint8_t** m_ppIBShadowData;

    void OnIndexBufferUnlocked(uint32_t nIndex);
    void UnlockBuffer(uint32_t nHandle);
};

void CD3DBufferPoolManager::UnlockBuffer(uint32_t nHandle) {
    int32_t nLockIndex = g_aPendingBufferLocks.FindByHandle(nHandle);

    if (nHandle == 0xFFFFFFFF || nLockIndex < 0) {
        return;
    }

    CBufferLockRecord* pLock = &g_aPendingBufferLocks.m_pElements[nLockIndex];
    if (!(pLock->m_nLockFlags & 0x10)) {
        if (nHandle & 0x80000000) {
            uint8_t* pLockedData;
            uint32_t nVBIndex = nHandle & 0x7FFFFFFF;
            m_ppVertexBuffers[nVBIndex]->Lock(pLock->m_nOffset, pLock->m_nSize, &pLockedData, pLock->m_nLockFlags);
            memcpy(pLockedData, m_ppVBShadowData[nVBIndex] + pLock->m_nOffset, pLock->m_nSize);
            m_ppVertexBuffers[nVBIndex]->Unlock();
        } else {
            uint8_t* pLockedData;
            m_ppIndexBuffers[nHandle]->Lock(pLock->m_nOffset, pLock->m_nSize, &pLockedData, pLock->m_nLockFlags);
            memcpy(pLockedData, m_ppIBShadowData[nHandle] + pLock->m_nOffset, pLock->m_nSize);
            m_ppIndexBuffers[nHandle]->Unlock();
            OnIndexBufferUnlocked(nHandle);
        }
    }

    g_aPendingBufferLocks.RemoveAt(nLockIndex);
}
