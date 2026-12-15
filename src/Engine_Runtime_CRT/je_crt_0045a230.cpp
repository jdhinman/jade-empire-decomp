// Function: je_crt_0045a230
// Address:  0x0045a230 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:30:49.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a230
/*
 * Notes:
 * CJournalEntry::GetTask(int32_t nIndex) retrieves the quest task object corresponding to the Nth active task slot recorded in a player's journal entry (Engine_Runtime_CRT.cpp, VA 0x0045a230, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): journal entry instance tracking a quest's unlocked/active tasks:
 *   - `+0x10` (`CQuest* m_pQuest`): pointer to the owning quest definition object (whose `GetTask(int32_t)` method resides at 0x00459df0).
 *   - `+0x18` (`CExoArrayList<signed char> m_aTaskIds`): Aurora dynamic array of 8-bit signed task indices (`+0x18` `int32_t m_nNum`, `+0x1c` `int32_t m_nArraySize`, `+0x20` `signed char* m_pElement`).
 * - `nIndex` (`[esp+0x4]`, 32-bit signed int): zero-based index into `m_aTaskIds`.
 * 
 * Algorithm & Side Effects:
 * 1. Bounds-checks `nIndex >= m_aTaskIds.m_nNum` and returns `NULL` (0) immediately if out of upper bounds.
 * 2. Indexes `m_aTaskIds[nIndex]` via `CExoArrayList<signed char>::operator[]`, which performs the standard Aurora bounds assertion (`nIndex < 0 || nIndex >= m_nNum`), calling `g_pExoBase->m_pcExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` (0x006531f0) on failure.
 * 3. Sign-extends the `signed char` task ID (`movsx edx, BYTE PTR [ecx+edi]`) and delegates to `m_pQuest->GetTask(taskId)` (0x00459df0), returning the resulting `CQuestTask*`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` preserves the redundant upper-bound check inside the inlined `CExoArrayList::operator[]` after the early `nIndex >= m_nNum` guard, keeping `this` in `esi` and `nIndex` in `edi` across the assertion call, matching all 28 instructions verbatim.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElement;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pcExoDebug->Assert(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElement[nIndex];
    }
};

class CQuestTask;

class CQuest {
public:
    CQuestTask* GetTask(int32_t nTaskId);
};

class CJournalEntry {
public:
    unsigned char m_pad00[0x10];
    CQuest* m_pQuest;
    unsigned char m_pad14[0x4];
    CExoArrayList<signed char> m_aTaskIds;

    CQuestTask* GetTask(int32_t nIndex);
};

CQuestTask* CJournalEntry::GetTask(int32_t nIndex) {
    if (nIndex >= m_aTaskIds.m_nNum) {
        return 0;
    }
    return m_pQuest->GetTask(m_aTaskIds[nIndex]);
}
