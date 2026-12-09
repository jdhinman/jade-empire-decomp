// Function: je_crt_00505290
// Address:  0x00505290 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:13:16.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00505290
/*
 * Notes:
 * FlushTimersForObject (0x00505290, 171 bytes, __cdecl, 1 stack arg, plain ret) scans the global scheduled-timer CExoArrayList in reverse order, removing and re-dispatching every timer entry owned by the given object ID.
 * 
 * Parameters & object layout:
 * - oidTarget (CObjectID, [esp+4]): 4-byte object ID value with self-check copy constructor (`if (this != &rhs) m_nID = rhs.m_nID;`).
 * - g_aScheduledTimers (CExoArrayList<CScriptTimerEntry*> at 0x0076cab0): m_nNum (+0x00), m_pElement (+0x08), DelIndex(int) (0x00471480).
 * - CScriptTimerEntry: int m_nEventID (+0x0C), int m_nSubType (+0x10), CObjectID m_oidOwner (+0x18, returned by value via GetOwnerID()), int m_nPriority (+0x34).
 * - Global helpers: __cdecl ReleaseTimerEntry(CScriptTimerEntry*) (0x00504330), __cdecl RescheduleTimerEvent(int, CObjectID, int, int, int, int, int) (0x00504c20).
 * 
 * Algorithm & side effects:
 * 1. Loops index i downward from g_aScheduledTimers.m_nNum - 1 to 0.
 * 2. Fetches pEntry = g_aScheduledTimers[i] (with bounds assertion at exobase.h:0x72B).
 * 3. If pEntry->GetOwnerID() == oidTarget, removes index i via DelIndex(i), captures m_nEventID and m_nSubType, calls ReleaseTimerEntry(pEntry), reads nPriority = pEntry->m_nPriority, and calls RescheduleTimerEvent(nEventID, oidTarget, nPriority, nSubType, 1, 0, 1).
 * 
 * Compiler codegen:
 * - Returning CObjectID by value from inline GetOwnerID() creates the 4-byte stack temporary (`push ecx`) with the self-check copy constructor at [esp+0x10].
 * - Caching `int nPriority = pEntry->m_nPriority` after ReleaseTimerEntry allocates nPriority to ESI and aligns the edx/ecx scratch phase for the outgoing CObjectID copy.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() : m_nID(0) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
    bool operator==(const CObjectID& rhs) const {
        return m_nID == rhs.m_nID;
    }
};

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CScriptTimerEntry {
    uint8_t m_pad00[0x0C];
    int m_nEventID;        // +0x0C
    int m_nSubType;        // +0x10
    uint8_t m_pad14[0x04];
    CObjectID m_oidOwner;  // +0x18
    uint8_t m_pad1C[0x18];
    int m_nPriority;       // +0x34

    CObjectID GetOwnerID() const { return m_oidOwner; }
};

extern CExoArrayList<CScriptTimerEntry*> g_aScheduledTimers;
extern void ReleaseTimerEntry(CScriptTimerEntry* pEntry);
extern void RescheduleTimerEvent(int nEventID, CObjectID oidOwner, int nPriority, int nSubType, int bFlag1, int bFlag2, int bFlag3);

void FlushTimersForObject(CObjectID oidTarget) {
    for (int i = g_aScheduledTimers.m_nNum - 1; i >= 0; --i) {
        CScriptTimerEntry* pEntry = g_aScheduledTimers[i];
        if (pEntry->GetOwnerID() == oidTarget) {
            g_aScheduledTimers.DelIndex(i);
            int nEventID = pEntry->m_nEventID;
            int nSubType = pEntry->m_nSubType;
            ReleaseTimerEntry(pEntry);
            int nPriority = pEntry->m_nPriority;
            RescheduleTimerEvent(nEventID, oidTarget, nPriority, nSubType, 1, 0, 1);
        }
    }
}
