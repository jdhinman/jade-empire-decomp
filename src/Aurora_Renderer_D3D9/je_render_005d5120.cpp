// Function: je_render_005d5120
// Address:  0x005d5120 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:06.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5120
/*
 * Notes:
 * BioWare Aurora Engine D3D9 renderer deferred resource cleanup routine `SwapAndFlushDeferredReleaseList()` (163 bytes, `__cdecl`, `ret`).
 * 
 * Role & Subsystem:
 * Double-buffered deferred release queue swapper in the D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Swaps between two global `CExoArrayList<void*>`-style queues so resources queued during the previous frame are safely released on the next frame boundary after GPU consumption.
 * 
 * Parameters & Key Globals / Struct Offsets:
 * - `g_nDeferredBufferIndex` (`0x0079BB58`): Active double-buffer slot index (`0` or `1`).
 * - `g_aDeferredReleaseLists[2]` (`0x0079BB5C`): Two 12-byte dynamic array descriptors:
 *   - `+0x00`: `void** m_pElements`
 *   - `+0x04`: `int m_nNum`
 *   - `+0x08`: `int m_nArraySize`
 * - `ReleaseDeferredResource(void*)` (`0x00599690`): Releases/destroys a single queued renderer resource.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nNextIndex = 1 - g_nDeferredBufferIndex`.
 * 2. Iterates `i = 0 .. m_nNum - 1` over `g_aDeferredReleaseLists[nNextIndex]`, invoking `ReleaseDeferredResource(m_pElements[i])` for each queued item.
 * 3. Calls inlined `Allocate(0)` on the flushed list: zeroes `m_nArraySize` and `m_pElements`, performs the dead-unless-negative copy loop (`(nOldNum > 0) ? 0 : nOldNum`), and frees the old backing array via `delete[]` (`0x006B423A`) if non-null.
 * 4. Resets `m_nNum = 0` and stores `g_nDeferredBufferIndex = nNextIndex`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` computes the 12-byte array stride via `lea esi, [ebx+ebx*2]; add esi, esi; mov ebp, [esi+esi+0x79bb60]; add esi, esi`, and compiles `(nOldNum > 0) ? 0 : nOldNum` branchlessly with `cmp edi, ebp; setg dl; sub edx, 1; and edx, edi`.
 */

#include <stdlib.h>

extern void ReleaseDeferredResource(void* pResource);

struct CDeferredResourceList
{
    void** m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize)
    {
        int nOldNum = m_nNum;
        void** pOldElements = m_pElements;
        m_nArraySize = nSize;
        if (nSize > 0)
        {
            m_pElements = new void*[nSize];
        }
        else
        {
            m_pElements = 0;
        }

        int nCopyCount = (nOldNum > nSize) ? nSize : nOldNum;
        for (int i = 0; i < nCopyCount; ++i)
        {
            m_pElements[i] = pOldElements[i];
        }

        if (pOldElements != 0)
        {
            delete[] pOldElements;
        }
    }
};

extern int g_nDeferredBufferIndex;
extern CDeferredResourceList g_aDeferredReleaseLists[2];

void SwapAndFlushDeferredReleaseList()
{
    int nNextIndex = 1 - g_nDeferredBufferIndex;
    int nCount = g_aDeferredReleaseLists[nNextIndex].m_nNum;
    for (int i = 0; i < nCount; ++i)
    {
        ReleaseDeferredResource(g_aDeferredReleaseLists[nNextIndex].m_pElements[i]);
    }
    g_aDeferredReleaseLists[nNextIndex].Allocate(0);
    g_aDeferredReleaseLists[nNextIndex].m_nNum = 0;
    g_nDeferredBufferIndex = nNextIndex;
}
