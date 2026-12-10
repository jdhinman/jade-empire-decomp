// Function: je_render_00613da0
// Address:  0x00613da0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:27:15.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613da0
/*
 * Notes:
 * Subsystem: Global Renderer Listener Registry (Aurora_Renderer_D3D9.cpp).
 * Role: Unregisters a listener pointer from the global `CExoArrayList<void*> g_aRenderListeners` array by shifting subsequent entries down and freeing the backing buffer when the list becomes empty.
 * 
 * Globals & Struct Layout (`CExoArrayList<void*>` at `0x79e864`):
 * - `0x79e864`: `void** m_pElements` (dynamically allocated listener pointer array).
 * - `0x79e868`: `int m_nNum` (current listener count).
 * - `0x79e86c`: `int m_nAlloc` (allocated capacity; reset to `0` when emptied).
 * - `pListener` (`[esp+0x4]`, `__cdecl`): pointer to remove.
 * 
 * Algorithm & Side Effects:
 * Early-exits if `m_nNum <= 0`. Otherwise linearly scans `i = 0 .. m_nNum - 1` for `m_pElements[i] == pListener`. On match, decrements `m_nNum`, shifts `m_pElements[j] = m_pElements[j + 1]` for `j = i .. m_nNum - 1`, and if `m_nNum == 0`, clears `m_nAlloc = 0` and `m_pElements = 0`, frees the old array via `delete[]` (`0x6b2306`), and re-zeroes `m_nNum = 0`. Removes at most the first matching entry per call. Modders registering custom render callbacks should pair every registration with `RemoveRenderListener` on shutdown to avoid dangling pointers during render-loop dispatch.
 */

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nNum;
    int m_nAlloc;

    __forceinline void Remove(T element) {
        for (int i = 0; i < m_nNum; i++) {
            if (element == m_pElements[i]) {
                m_nNum--;
                for (int j = i; j < m_nNum; j++) {
                    m_pElements[j] = m_pElements[j + 1];
                }
                if (m_nNum == 0) {
                    T* pOld = m_pElements;
                    m_nAlloc = 0;
                    m_pElements = 0;
                    if (pOld != 0) {
                        delete[] pOld;
                    }
                    m_nNum = 0;
                }
                return;
            }
        }
    }
};

extern CExoArrayList<void*> g_aRenderListeners;

void __cdecl RemoveRenderListener(void* pListener) {
    g_aRenderListeners.Remove(pListener);
}
