// Function: je_crt_0050f2d0
// Address:  0x0050f2d0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:21:36.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f2d0
/*
 * Notes:
 * Appends a default-weighted object entry to the global visibility/render work queue (`g_aVisibilityQueue`) and accumulates its weight into `g_nTotalVisibilityWeight` (`EnqueueVisibilityItem`, `0x0050f2d0`).
 * 
 * Parameters & Struct Layout:
 * - `pObject` (`void*`, `__cdecl`): Pointer to the object being enqueued for processing.
 * - `CVisibilityQueueItem` (12 bytes): `{ int m_nType; void* m_pObject; int m_nWeight; }`, initialized to `{ 0, pObject, 1 }`.
 * - `CVisibilityQueueArray` (`g_aVisibilityQueue`): Standard `CExoArrayList<CVisibilityQueueItem>` layout (`m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, `m_pElements` at `+0x08`) with bounds-checked `operator[]` asserting at `../commoninclude\exobase.h:1835` via `g_pExoDebug->m_pInternal->Assert`.
 * - `g_bVisibilityQueueLocked` (`int`): Guard flag; when non-zero, enqueue requests are ignored.
 * - `g_nTotalVisibilityWeight` (`int`): Running sum incremented by the newly added element's `m_nWeight`.
 * 
 * Algorithm & Codegen Notes:
 * Checks `g_bVisibilityQueueLocked == 0`, constructs a 12-byte `CVisibilityQueueItem` on the stack, invokes `g_aVisibilityQueue.Add(item)`, and indexes the last element via `g_aVisibilityQueue[g_aVisibilityQueue.m_nNum - 1]` (preserving the inlined bounds assertion) to add its `m_nWeight` to `g_nTotalVisibilityWeight`.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoDebug {
public:
    unsigned char m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

struct CVisibilityQueueItem {
    int m_nType;
    void* m_pObject;
    int m_nWeight;
};

class CVisibilityQueueArray {
public:
    int m_nNum;
    int m_nArraySize;
    CVisibilityQueueItem* m_pElements;

    void Add(const CVisibilityQueueItem& rItem);

    inline CVisibilityQueueItem& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern int g_nTotalVisibilityWeight;
extern int g_bVisibilityQueueLocked;
extern CVisibilityQueueArray g_aVisibilityQueue;

void __cdecl EnqueueVisibilityItem(void* pObject) {
    if (g_bVisibilityQueueLocked == 0) {
        CVisibilityQueueItem item;
        item.m_nType = 0;
        item.m_pObject = pObject;
        item.m_nWeight = 1;
        g_aVisibilityQueue.Add(item);
        g_nTotalVisibilityWeight += g_aVisibilityQueue[g_aVisibilityQueue.m_nNum - 1].m_nWeight;
    }
}
