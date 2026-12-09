// Function: je_crt_0057fa10
// Address:  0x0057fa10 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:51:53.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fa10
/*
 * Notes:
 * Role & Subsystem: CHudNotificationManager::UpdateNotifications iterates through the active HUD notification list and removes timed entries whose expiration timestamp has elapsed, while triggering a release-elided pending-update hook on remaining entries marked as pending update.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CHudNotificationManager instance.
 *   - +0x4b4: CExoArrayList<CHudNotificationEntry*> m_aNotifications:
 *     - +0x4b4 (+0x00): int m_nNumElements
 *     - +0x4b8 (+0x04): int m_nAllocatedSize
 *     - +0x4bc (+0x08): CHudNotificationEntry** m_pElements
 * - nCurrentTime ([esp+0x4] low32, [esp+0x8] high32): 64-bit unsigned current engine timestamp passed by value from the caller's timer query (callee cleans 8 bytes via ret 0x8).
 * - CHudNotificationEntry fields:
 *   - +0x1f8: uint64_t m_nExpireTime (low 32 bits at +0x1f8, high 32 bits at +0x1fc).
 *   - +0x200: int m_bPendingUpdate (non-zero triggers the pending-update branch).
 * - Global g_pExoBase -> m_pDebug (+0x08) -> CExoDebug::WriteToErrorFile(int, const char*, int).
 * 
 * Algorithm & Side Effects:
 * Loops i from 0 while i < m_aNotifications.m_nNumElements. For each index, evaluates m_aNotifications[i]->m_nExpireTime <= nCurrentTime using unsigned 64-bit comparison (high dword first, then low dword). When expired, calls RemoveNotification(i) and decrements i so the shifted successor element is revisited on the next iteration. Otherwise checks m_aNotifications[i]->m_bPendingUpdate != 0 and invokes m_aNotifications[i]->OnPendingUpdate().
 * 
 * Compiler Codegen Details:
 * CExoArrayList::operator[] performs an inline bounds assertion against [0, m_nNumElements), logging line 0x72b of "../commoninclude\\exobase.h" via g_pExoBase->m_pDebug->WriteToErrorFile on failure. Because OnPendingUpdate() is an empty inline method in release builds, MSVC 7.1 (/O2 /Ob2 /G7) eliminates the dereference itself while preserving the third operator[] bounds-check side effect, emits add/sub esi, 1 under /G7 tuning, and inserts a 16-byte loop-header alignment nop (lea esp, [esp+0x0]).
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNumElements;
    int m_nAllocatedSize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->WriteToErrorFile(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CHudNotificationEntry {
    unsigned char m_pad00[0x1f8];
    uint64_t m_nExpireTime;
    int m_bPendingUpdate;

    void OnPendingUpdate() {}
};

class CHudNotificationManager {
public:
    unsigned char m_pad00[0x4b4];
    CExoArrayList<CHudNotificationEntry*> m_aNotifications;

    void RemoveNotification(int nIndex);
    void UpdateNotifications(uint64_t nCurrentTime);
};

void CHudNotificationManager::UpdateNotifications(uint64_t nCurrentTime) {
    for (int i = 0; i < m_aNotifications.m_nNumElements; ++i) {
        if (m_aNotifications[i]->m_nExpireTime <= nCurrentTime) {
            RemoveNotification(i);
            --i;
        } else if (m_aNotifications[i]->m_bPendingUpdate != 0) {
            m_aNotifications[i]->OnPendingUpdate();
        }
    }
}
