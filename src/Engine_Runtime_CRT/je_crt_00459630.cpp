// Function: je_crt_00459630
// Address:  0x00459630 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:24:47.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459630
/*
 * Notes:
 * CTaskQueueManager::ClearPendingTasks drains the global pending task list by repeatedly popping and deleting the front CDeferredTask element, then clears the manager's active flag if any tasks were removed.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args, saved in `ebx`): `CTaskQueueManager*` exposing `SetActiveFlag(int bActive)` (`0x4594a0`).
 * - `g_aPendingTasks` (`0x76c624` count, `0x76c62c` element buffer): global `CExoArrayList<CDeferredTask*>` storing queued tasks.
 * - `CDeferredTask`: class with non-trivial destructor (`0x4593a0`), freed via `operator delete` (`0x6b2306`).
 * 
 * Algorithm and Side Effects:
 * 1. Checks `g_aPendingTasks.m_nCount > 0`. If empty, returns immediately without modifying the active flag.
 * 2. Loops while `g_aPendingTasks.m_nCount > 0`:
 *    - Reads `pTask = g_aPendingTasks.m_pElements[0]`.
 *    - Calls inlined `g_aPendingTasks.RemoveAt(0)`, which asserts `0 < m_nCount` (`exobase.h` line `0x7ee`), decrements `m_nCount`, shifts remaining elements left, and asserts `m_nCount >= 0` (`exobase.h` line `0x7f5`).
 *    - Invokes `delete pTask` (null-checked destructor + `operator delete`).
 * 3. After draining all entries, calls `SetActiveFlag(0)`.
 * 
 * Edge Cases and Compiler Details:
 * - Declaring `int i = nIndex;` before the bounds-check assert in `RemoveAt` matches the exact BioWare `exobase.h` idiom: MSVC 7.1 `/G7` initializes `esi = 0` before the check, reuses `push esi` as the third argument to `Assert(0x7ee)`, aligns the shift loop with `lea ebx, [ebx+0x0]`, and shrink-wraps `push esi; push edi` inside the non-empty guard.
 */

struct CDebugService {
    void Assert(int nLine, const char* szFile, int nExtra);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CDeferredTask {
    ~CDeferredTask();
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void RemoveAt(int nIndex) {
        int i = nIndex;
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
        }
        m_nCount--;
        for (; i < m_nCount; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
        if (m_nCount < 0) {
            g_pExoBase->m_pDebug->Assert(0x7f5, "../commoninclude\\exobase.h", 0);
        }
    }
};

extern CExoArrayList<CDeferredTask*> g_aPendingTasks;

class CTaskQueueManager {
public:
    void SetActiveFlag(int bActive);
    void ClearPendingTasks();
};

void CTaskQueueManager::ClearPendingTasks() {
    if (g_aPendingTasks.m_nCount > 0) {
        do {
            CDeferredTask* pTask = g_aPendingTasks.m_pElements[0];
            g_aPendingTasks.RemoveAt(0);
            delete pTask;
        } while (g_aPendingTasks.m_nCount > 0);
        SetActiveFlag(0);
    }
}
