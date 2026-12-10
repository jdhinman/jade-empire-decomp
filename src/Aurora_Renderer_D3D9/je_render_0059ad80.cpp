// Function: je_render_0059ad80
// Address:  0x0059ad80 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:39:53.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ad80
/*
 * Notes:
 * AllocateD3DTextureIds implements the D3D9 OpenGL-wrapper texture handle allocator (analogous to glGenTextures), generating nCount unique 1-based texture IDs into pOutIds. For each requested handle, it linearly scans g_aD3DTextures starting at index 1 for a recycled null slot; if found, it records the slot index into pOutIds[i], allocates a 40-byte CD3DTextureSlot (zeroing +0x00..+0x0c, setting filter modes +0x10..+0x18 to 3 and wrap modes +0x1c..+0x24 to 5), and breaks. If no free slot exists (nSlot == g_aD3DTextures.m_nCount), it allocates a fresh CD3DTextureSlot, appends it to g_aD3DTextures and a null entry to the parallel g_aD3DTextureAux array (growing capacity via Reserve(cap ? cap * 2 : 8)), and writes nSlot to pOutIds[i].
 */

struct CD3DTextureSlot {
    unsigned int m_nField00;
    unsigned int m_nField04;
    unsigned int m_nField08;
    unsigned int m_nField0C;
    unsigned int m_nFilterA;
    unsigned int m_nFilterB;
    unsigned int m_nFilterC;
    unsigned int m_nWrapA;
    unsigned int m_nWrapB;
    unsigned int m_nWrapC;

    CD3DTextureSlot() {
        m_nField00 = 0;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nFilterA = 3;
        m_nFilterB = 3;
        m_nFilterC = 3;
        m_nWrapA = 5;
        m_nWrapB = 5;
        m_nWrapC = 5;
    }
};

template <typename T>
struct CSimpleArray {
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Reserve(int nNewCap);
    void PushBack(T val) {
        if (m_nCount == m_nCapacity) {
            Reserve(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount] = val;
        ++m_nCount;
    }
};

extern CSimpleArray<CD3DTextureSlot*> g_aD3DTextures;
extern CSimpleArray<void*> g_aD3DTextureAux;

void AllocateD3DTextureIds(unsigned int nCount, unsigned int* pOutIds) {
    for (unsigned int i = 0; i < nCount; ++i) {
        int nSlot;
        for (nSlot = 1; nSlot < g_aD3DTextures.m_nCount; ++nSlot) {
            if (g_aD3DTextures.m_pData[nSlot] == 0) {
                pOutIds[i] = nSlot;
                g_aD3DTextures.m_pData[nSlot] = new CD3DTextureSlot();
                break;
            }
        }
        if (nSlot == g_aD3DTextures.m_nCount) {
            CD3DTextureSlot* pNewSlot = new CD3DTextureSlot();
            g_aD3DTextures.PushBack(pNewSlot);
            g_aD3DTextureAux.PushBack(0);
            pOutIds[i] = nSlot;
        }
    }
}
