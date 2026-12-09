// Function: je_render_0063dea0
// Address:  0x0063dea0 (774 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:28:31.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063dea0
/*
 * Notes:
 * Role & Subsystem:
 * CD3D9VertexBufferPool::CreateBuffer (__thiscall, 5 stack args, ret 0x14) in the Aurora Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Allocates a tracked vertex buffer slot (D3D9 hardware buffer plus a shadow system-memory copy) and returns its integer handle.
 * 
 * Parameters & Key Struct Offsets:
 * - `nSizeBytes` ([esp+0xc]): byte size of vertex buffer (returns -1 and writes -1 to `*pOutHandle` if 0).
 * - `nUsageFlags` ([esp+0x10]): engine buffer usage flags; bit 0x80 skips D3D9 allocation (system-memory only), otherwise `nUsageFlags | 0x40` is converted via `ConvertD3DUsageFlags` and passed to `IDirect3DDevice9::CreateVertexBuffer` (vtable +0x6c, pool 0).
 * - `nFVF` ([esp+0x14]), `pOutHandle` ([esp+0x18]), `pDevice` ([esp+0x1c]).
 * - Pool layout: `m_nCapacity` (+0x20), `CFreeIndexArray m_freeIndices` (+0x24: data, count, allocated), `m_ppBuffers` (+0x30), `m_pSizes` (+0x38), `m_pLockOffsets` (+0x3c), `m_pLockFlags` (+0x40), `m_ppSysMemBackups` (+0x44).
 * 
 * Algorithm & Side Effects:
 * Updates global byte counters (`0x76f8a4` exact, `0x76f8a8` 4-byte aligned). If `m_freeIndices.m_nCount > 0`, pops the top free index, stores the D3D buffer/size, zeros lock fields, allocates `new unsigned char[nSizeBytes]`, writes `*pOutHandle`, and returns the index. Otherwise, pushes indices `m_nCapacity + 1 .. 2*m_nCapacity - 1` onto `m_freeIndices`, doubles all five parallel arrays via `new[]`/`memset`/`memcpy`/`delete[]`, stores the new entry at `m_nCapacity`, doubles `m_nCapacity`, and returns `*pOutHandle`.
 * 
 * Codegen Details:
 * Intrinsic `memset`/`memcpy` expand to `rep stos`/`rep movs`, `nUsageFlags & 0x80` compiles to `test al,al; jns`, and MSVC 7.1 coalesces all 11 `__cdecl` `new`/`delete` cleanups into a single `add esp, 0x2c`.
 */

#include "je_common.h"
#include <string.h>

extern unsigned int g_nTotalVBBytes;
extern unsigned int g_nTotalAlignedVBBytes;

extern unsigned int ConvertD3DUsageFlags(unsigned int nFlags);

struct IDirect3DVertexBuffer9;

struct IDirect3DDevice9 {
    virtual void __stdcall VFunc00();
    virtual void __stdcall VFunc01();
    virtual void __stdcall VFunc02();
    virtual void __stdcall VFunc03();
    virtual void __stdcall VFunc04();
    virtual void __stdcall VFunc05();
    virtual void __stdcall VFunc06();
    virtual void __stdcall VFunc07();
    virtual void __stdcall VFunc08();
    virtual void __stdcall VFunc09();
    virtual void __stdcall VFunc10();
    virtual void __stdcall VFunc11();
    virtual void __stdcall VFunc12();
    virtual void __stdcall VFunc13();
    virtual void __stdcall VFunc14();
    virtual void __stdcall VFunc15();
    virtual void __stdcall VFunc16();
    virtual void __stdcall VFunc17();
    virtual void __stdcall VFunc18();
    virtual void __stdcall VFunc19();
    virtual void __stdcall VFunc20();
    virtual void __stdcall VFunc21();
    virtual void __stdcall VFunc22();
    virtual void __stdcall VFunc23();
    virtual void __stdcall VFunc24();
    virtual void __stdcall VFunc25();
    virtual void __stdcall VFunc26();
    virtual int __stdcall CreateVertexBuffer(
        unsigned int nLength,
        unsigned int nUsage,
        unsigned int nFVF,
        unsigned int nPool,
        IDirect3DVertexBuffer9** ppVertexBuffer,
        void** ppSharedHandle); // +0x6c (slot 27)
};

struct CFreeIndexArray {
    unsigned int* m_pData;
    int m_nCount;
    int m_nAllocated;

    void RemoveAt(int nIndex);
    void SetCapacity(int nNewCap);

    void Add(unsigned int nVal) {
        if (m_nCount == m_nAllocated) {
            SetCapacity(m_nAllocated ? (m_nAllocated * 2) : 8);
        }
        m_pData[m_nCount] = nVal;
        m_nCount++;
    }
};

struct CD3D9VertexBufferPool {
    unsigned char m_pad00[0x20];
    unsigned int m_nCapacity;                    // 0x20
    CFreeIndexArray m_freeIndices;               // 0x24 (+0x24 data, +0x28 count, +0x2c alloc)
    IDirect3DVertexBuffer9** m_ppBuffers;        // 0x30
    unsigned char m_pad34[0x4];
    unsigned int* m_pSizes;                      // 0x38
    unsigned int* m_pLockOffsets;                // 0x3c
    unsigned int* m_pLockFlags;                  // 0x40
    unsigned char** m_ppSysMemBackups;           // 0x44

    int CreateBuffer(unsigned int nSizeBytes, unsigned int nUsageFlags, unsigned int nFVF, int* pOutHandle, IDirect3DDevice9* pDevice);
};

int CD3D9VertexBufferPool::CreateBuffer(unsigned int nSizeBytes, unsigned int nUsageFlags, unsigned int nFVF, int* pOutHandle, IDirect3DDevice9* pDevice) {
    if (nSizeBytes == 0) {
        *pOutHandle = -1;
        return -1;
    }

    g_nTotalVBBytes += nSizeBytes;
    g_nTotalAlignedVBBytes += (nSizeBytes + 3) & ~3u;

    IDirect3DVertexBuffer9* pVertexBuffer;
    if ((nUsageFlags & 0x80) != 0) {
        pVertexBuffer = 0;
    } else {
        unsigned int nD3DUsage = ConvertD3DUsageFlags(nUsageFlags | 0x40);
        if (pDevice->CreateVertexBuffer(nSizeBytes, nD3DUsage, nFVF, 0, &pVertexBuffer, 0) < 0) {
            *pOutHandle = -1;
            return -1;
        }
    }

    if (m_freeIndices.m_nCount > 0) {
        int nIndex = m_freeIndices.m_pData[m_freeIndices.m_nCount - 1];
        m_freeIndices.RemoveAt(m_freeIndices.m_nCount - 1);
        m_ppBuffers[nIndex] = pVertexBuffer;
        m_pSizes[nIndex] = nSizeBytes;
        m_pLockOffsets[nIndex] = 0;
        m_pLockFlags[nIndex] = 0;
        m_ppSysMemBackups[nIndex] = new unsigned char[nSizeBytes];
        *pOutHandle = nIndex;
        return nIndex;
    }

    for (unsigned int i = 1; i < m_nCapacity; i++) {
        m_freeIndices.Add(m_nCapacity + i);
    }

    IDirect3DVertexBuffer9** pNewBuffers = new IDirect3DVertexBuffer9*[m_nCapacity * 2];
    memset(pNewBuffers, 0, m_nCapacity * 2 * sizeof(IDirect3DVertexBuffer9*));
    memcpy(pNewBuffers, m_ppBuffers, m_nCapacity * sizeof(IDirect3DVertexBuffer9*));
    delete[] m_ppBuffers;
    m_ppBuffers = pNewBuffers;
    m_ppBuffers[m_nCapacity] = pVertexBuffer;

    unsigned int* pNewSizes = new unsigned int[m_nCapacity * 2];
    memset(pNewSizes, 0, m_nCapacity * 2 * sizeof(unsigned int));
    memcpy(pNewSizes, m_pSizes, m_nCapacity * sizeof(unsigned int));
    delete[] m_pSizes;
    m_pSizes = pNewSizes;
    m_pSizes[m_nCapacity] = nSizeBytes;

    unsigned int* pNewLockOffsets = new unsigned int[m_nCapacity * 2];
    memset(pNewLockOffsets, 0, m_nCapacity * 2 * sizeof(unsigned int));
    memcpy(pNewLockOffsets, m_pLockOffsets, m_nCapacity * sizeof(unsigned int));
    delete[] m_pLockOffsets;
    m_pLockOffsets = pNewLockOffsets;

    unsigned int* pNewLockFlags = new unsigned int[m_nCapacity * 2];
    memset(pNewLockFlags, 0, m_nCapacity * 2 * sizeof(unsigned int));
    memcpy(pNewLockFlags, m_pLockFlags, m_nCapacity * sizeof(unsigned int));
    delete[] m_pLockFlags;
    m_pLockFlags = pNewLockFlags;

    unsigned char** pNewBackups = new unsigned char*[m_nCapacity * 2];
    memset(pNewBackups, 0, m_nCapacity * 2 * sizeof(unsigned char*));
    memcpy(pNewBackups, m_ppSysMemBackups, m_nCapacity * sizeof(unsigned char*));
    delete[] m_ppSysMemBackups;
    m_ppSysMemBackups = pNewBackups;
    m_ppSysMemBackups[m_nCapacity] = new unsigned char[nSizeBytes];

    *pOutHandle = m_nCapacity;
    m_nCapacity *= 2;
    return *pOutHandle;
}
