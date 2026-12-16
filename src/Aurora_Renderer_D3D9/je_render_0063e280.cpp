// Function: je_render_0063e280
// Address:  0x0063e280 (473 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:56:40.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e280
/*
 * Notes:
 * CBufferPoolManager::ReleaseBuffer (0x0063e280, 473 bytes, Aurora_Renderer_D3D9.cpp) releases a pooled Direct3D 9 vertex buffer or index buffer handle allocated by CVertexBufferManager (0x0063dc40) and its index-buffer counterpart, called by AuroraReleaseDeviceResource (0x005c80a0). Calling convention is __thiscall with CBufferPoolManager* this in ECX, 1 stack argument (`int nHandle` at [esp+4], callee cleans via `ret 0x4`), and void return. Key struct layouts & globals: CBufferPoolManager holds two parallel pools — vertex buffers (`m_aFreeVBHandles` CExoArrayList<int> at +0x04, `IUnknown** m_apVertexBuffers` at +0x10, `unsigned int* m_anVBSize` at +0x18, `void** m_apVBShadow` at +0x1C) and index buffers (`m_aFreeIBHandles` at +0x24, `IUnknown** m_apIndexBuffers` at +0x30, `unsigned int* m_anIBSize` at +0x38, `unsigned int* m_anIBField3c` at +0x3C, `unsigned int* m_anIBField40` at +0x40, `void** m_apIBShadow` at +0x44). Globals include `g_aActiveBuffers` (16-byte SActiveBufferEntry array with RemoveAt at 0x0063d540), `g_pD3DDevice` (IDirect3DDevice9* with SetStreamSource at vtable +0x190 and SetIndices at +0x1A0), and four memory telemetry counters (`g_nVBTotalBytes`, `g_nVBPageAlignedBytes`, `g_nIBTotalBytes`, `g_nIBAlignedBytes`). Behavior & edge cases: returns immediately if `nHandle == -1`. Scans `g_aActiveBuffers` linearly for `nHandle` and removes the first matching entry via 0x0063d540. Bit 31 (`0x80000000`) distinguishes vertex-buffer handles from index-buffer handles: VB handles strip bit 31 (`nIndex = nHandle & 0x7fffffff`), unbind streams 0..2 (`SetStreamSource(i, 0, 0, 0)`), free the 16-byte-aligned shadow copy via `_aligned_free` (0x006b4f79), call `IUnknown::Release()` (+0x08) on the D3D9 VB, decrement raw and 4KB-page-aligned VB byte counters, clear `m_anVBSize[nIndex]`, and push `nIndex` onto `m_aFreeVBHandles` (inlined `Add` growing via `Allocate` at 0x0059a2d0). IB handles unbind indices (`SetIndices(0)`), release the D3D9 IB, `delete` the shadow copy (0x006b2306), zero auxiliary metadata slots (+0x3C/+0x40), decrement raw and 4-byte-aligned IB byte counters, clear `m_anIBSize[nHandle]`, and return `nHandle` to `m_aFreeIBHandles`. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen note: binding `int nIndex = nHandle & 0x7fffffff;` as a separate local inside the VB branch (rather than mutating `nHandle` in place) prevents c2.dll from degrading the `/G7` instruction selection when both `m_anVBSize[nIndex]` and `m_anIBSize[nHandle]` are reloaded across aliasing global `-=` updates, yielding an exact 152/152 instruction match.
 */

extern "C" void _aligned_free(void* pMem);

struct IUnknown {
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

struct IDirect3DDevice9 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual long __stdcall SetStreamSource(unsigned int nStream, IUnknown* pVB, unsigned int nOffset, unsigned int nStride);
    virtual void V101(); virtual void V102(); virtual void V103();
    virtual long __stdcall SetIndices(IUnknown* pIB);
};

struct SActiveBufferEntry {
    int m_nHandle;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
};

struct CActiveBufferList {
    SActiveBufferEntry* m_pData;
    int m_nCount;

    void RemoveAt(int nIndex);
};

struct CFreeHandleList {
    int* m_pData;
    int m_nCount;
    int m_nAlloc;

    void Reserve(int nNewAlloc);

    void Add(int nHandle) {
        if (m_nCount == m_nAlloc) {
            int nNewAlloc = (m_nAlloc != 0) ? (m_nAlloc * 2) : 8;
            Reserve(nNewAlloc);
        }
        m_pData[m_nCount] = nHandle;
        m_nCount++;
    }
};

extern CActiveBufferList g_aActiveBuffers;
extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned int g_nVBTotalBytes;
extern unsigned int g_nVBPageAlignedBytes;
extern unsigned int g_nIBTotalBytes;
extern unsigned int g_nIBAlignedBytes;

struct CBufferPoolManager {
    unsigned char m_pad00[0x04];
    CFreeHandleList m_aFreeVBHandles;
    IUnknown** m_apVertexBuffers;
    unsigned char m_pad14[0x04];
    unsigned int* m_anVBSize;
    void** m_apVBShadow;
    unsigned char m_pad20[0x04];
    CFreeHandleList m_aFreeIBHandles;
    IUnknown** m_apIndexBuffers;
    unsigned char m_pad34[0x04];
    unsigned int* m_anIBSize;
    unsigned int* m_anIBField3c;
    unsigned int* m_anIBField40;
    void** m_apIBShadow;

    void ReleaseBuffer(int nHandle);
};

void CBufferPoolManager::ReleaseBuffer(int nHandle) {
    if (nHandle == -1) {
        return;
    }

    int nFound = -1;
    for (int i = 0; i < g_aActiveBuffers.m_nCount; i++) {
        if (g_aActiveBuffers.m_pData[i].m_nHandle == nHandle) {
            nFound = i;
            break;
        }
    }
    if (nFound >= 0) {
        g_aActiveBuffers.RemoveAt(nFound);
    }

    if (nHandle & 0x80000000) {
        int nIndex = nHandle & 0x7fffffff;
        g_pD3DDevice->SetStreamSource(0, 0, 0, 0);
        g_pD3DDevice->SetStreamSource(1, 0, 0, 0);
        g_pD3DDevice->SetStreamSource(2, 0, 0, 0);
        if (m_apVBShadow[nIndex] != 0) {
            _aligned_free(m_apVBShadow[nIndex]);
            m_apVBShadow[nIndex] = 0;
        }
        if (m_apVertexBuffers[nIndex] != 0) {
            m_apVertexBuffers[nIndex]->Release();
            m_apVertexBuffers[nIndex] = 0;
        }
        g_nVBTotalBytes -= m_anVBSize[nIndex];
        g_nVBPageAlignedBytes -= (m_anVBSize[nIndex] + 0xfff) & ~0xfff;
        m_anVBSize[nIndex] = 0;
        m_aFreeVBHandles.Add(nIndex);
    } else {
        g_pD3DDevice->SetIndices(0);
        if (m_apIndexBuffers[nHandle] != 0) {
            m_apIndexBuffers[nHandle]->Release();
            m_apIndexBuffers[nHandle] = 0;
        }
        if (m_apIBShadow[nHandle] != 0) {
            delete m_apIBShadow[nHandle];
            m_apIBShadow[nHandle] = 0;
        }
        m_anIBField3c[nHandle] = 0;
        m_anIBField40[nHandle] = 0;
        g_nIBTotalBytes -= m_anIBSize[nHandle];
        g_nIBAlignedBytes -= (m_anIBSize[nHandle] + 3) & ~3;
        m_anIBSize[nHandle] = 0;
        m_aFreeIBHandles.Add(nHandle);
    }
}
