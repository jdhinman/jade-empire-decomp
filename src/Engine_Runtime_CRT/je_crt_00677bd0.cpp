// Function: je_crt_00677bd0
// Address:  0x00677bd0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:55:55.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00677bd0
/*
 * Notes:
 * Subsystem & Role:
 * CExoRefManager::ReleaseHandle() is a reference-counted handle release helper in Engine_Runtime_CRT.cpp. Given a pointer to an object handle pointer, it safely decrements the target object's reference count (if non-zero) and clears the caller's pointer to null.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (1 stack argument CExoRefObject** ppObj at [esp+0x4], callee cleans 4 bytes via ret 0x4, void return; does not read this).
 * - CExoRefObject layout:
 *   - +0x08: int m_nRefCount (non-negative reference count).
 * 
 * Algorithm & Side Effects:
 * 1. If ppObj is null, returns immediately.
 * 2. Loads pObj = *ppObj; if pObj is null, returns immediately.
 * 3. If pObj->m_nRefCount != 0, decrements pObj->m_nRefCount by 1.
 * 4. Clears *ppObj = 0 regardless of whether m_nRefCount was already zero. Does not free or destroy the target object directly.
 * 
 * Compiler Codegen Notes:
 * Caching *ppObj in a local pointer variable shifts MSVC 7.1's scratch register round-robin phase so ppObj is assigned to EDX, *ppObj to EAX, and m_nRefCount to ECX. Under /O2 /G7 (Pentium 4 tuning), MSVC emits add ecx, -1 (0xffffffff) instead of dec ecx for the reference-count decrement to avoid partial-flags stalls.
 */

struct CExoRefObject {
    int m_nField00;
    int m_nField04;
    int m_nRefCount;
};

class CExoRefManager {
public:
    void ReleaseHandle(CExoRefObject** ppObj);
};

void CExoRefManager::ReleaseHandle(CExoRefObject** ppObj) {
    if (ppObj != 0) {
        CExoRefObject* pObj = *ppObj;
        if (pObj != 0) {
            if (pObj->m_nRefCount != 0) {
                pObj->m_nRefCount--;
            }
            *ppObj = 0;
        }
    }
}
