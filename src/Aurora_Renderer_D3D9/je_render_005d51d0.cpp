// Function: je_render_005d51d0
// Address:  0x005d51d0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:13:20.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d51d0
/*
 * Notes:
 * ClearRenderBuckets (VA 0x005d51d0, Aurora_Renderer_D3D9.cpp) is a __cdecl renderer cleanup routine that releases all queued items in two global render-bucket CExoArrayList<void*> arrays and frees their backing storage.
 * 
 * Globals:
 * - g_aRenderBuckets[2] (0x0079bb5c..0x0079bb74, 2 x 12-byte CExoArrayList<void*>): each entry holds T* m_pElements (+0x0), int m_nNumElements (+0x4), and int m_nArraySize (+0x8).
 * 
 * Algorithm & Side Effects:
 * For each bucket i in [0, 1]:
 * 1. Iterates j from 0 to m_nNumElements - 1 and calls ReleaseRenderItem(m_pElements[j]) (VA 0x00599690).
 * 2. Calls inline CExoArrayList::Allocate(0), which clears m_nArraySize and m_pElements to 0 and frees the previous buffer via free() (VA 0x006b423a) if non-null.
 * 3. Resets m_nNumElements to 0.
 * 
 * Codegen Notes:
 * Inlining CExoArrayList::Allocate(0) with the standard nCopy = (0 < m_nNumElements) ? 0 : m_nNumElements guard reproduces MSVC 7.1's exact setg cl; sub ecx, 1; and ecx, eax sequence and matches all 53 instructions (stack_delta=0) on the first pass.
 */

extern "C" void free(void* p);
extern void ReleaseRenderItem(void* pItem);

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    inline void Allocate(int nNewSize) {
        int nCopy = (nNewSize < m_nNumElements) ? nNewSize : m_nNumElements;
        T* pOld = m_pElements;
        m_nArraySize = nNewSize;
        if (nNewSize != 0) {
            m_pElements = new T[nNewSize];
        } else {
            m_pElements = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld != 0) {
            free(pOld);
        }
    }
};

extern CExoArrayList<void*> g_aRenderBuckets[2];

void ClearRenderBuckets() {
    for (int i = 0; i < 2; ++i) {
        int nCount = g_aRenderBuckets[i].m_nNumElements;
        for (int j = 0; j < nCount; ++j) {
            ReleaseRenderItem(g_aRenderBuckets[i].m_pElements[j]);
        }
        g_aRenderBuckets[i].Allocate(0);
        g_aRenderBuckets[i].m_nNumElements = 0;
    }
}
