// Function: je_render_006161f0
// Address:  0x006161f0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:51:46.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006161f0
/*
 * Notes:
 * QueueRenderResource (VA 0x006161f0, Aurora_Renderer_D3D9.cpp) is a __stdcall (ret 0x8) helper in the Aurora D3D9 renderer that attempts immediate processing of a render resource and falls back to deferred queueing if processing does not succeed.
 * 
 * Parameters:
 * - pResource (esp+0x4): opaque pointer to the render resource (e.g., texture or shader object) to process or enqueue.
 * - nParam (esp+0x8): integer parameter forwarded to ProcessRenderResource (VA 0x00614910).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes ProcessRenderResource(pResource, nParam). If it returns a non-zero status, the resource was handled immediately and QueueRenderResource returns without modifying global state.
 * 2. Otherwise, appends pResource uniquely to the global CExoArrayList<void*> g_aDeferredRenderResources (at 0x0079e900: m_pElements at +0x0, m_nNumElements at +0x4, m_nArraySize at +0x8). The linear scan counts matching pointers rather than breaking early, and only appends when the match count is zero.
 * 3. When m_nNumElements equals m_nArraySize, capacity grows via Allocate (VA 0x0059a2d0) to max(8, m_nArraySize * 2), after which pResource is stored at m_pElements[m_nNumElements++] and m_nNumElements is incremented.
 * 
 * Codegen Notes:
 * Marking CExoArrayList::AddUnique __forceinline under MSVC 7.1 (/O2 /Ob2 /G7) reproduces the exact 42-instruction body, including reusing eax==0 from the failed ProcessRenderResource call as the initial loop index and emitting lea ebx, [ebx+0x0] loop alignment.
 */

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nSize);

    __forceinline void AddUnique(T item) {
        int nMatches = 0;
        for (int i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == item) {
                nMatches++;
            }
        }
        if (nMatches == 0) {
            if (m_nNumElements == m_nArraySize) {
                Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
            }
            m_pElements[m_nNumElements++] = item;
        }
    }
};

extern CExoArrayList<void*> g_aDeferredRenderResources;
extern int ProcessRenderResource(void* pResource, int nParam);

void __stdcall QueueRenderResource(void* pResource, int nParam) {
    if (!ProcessRenderResource(pResource, nParam)) {
        g_aDeferredRenderResources.AddUnique(pResource);
    }
}
