// Function: je_crt_00459df0
// Address:  0x00459df0 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:57:03.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459df0
/*
 * Notes:
 * CJournal::GetTask retrieves a journal task pointer by integer task index from the journal's bounds-checked task list m_aTasks (+0x48: m_nCount at +0x48, m_nAllocated at +0x4c, m_pElements at +0x50).
 * 
 * It checks nTaskId >= 0 && nTaskId <= m_aTasks.m_nCount (faithfully reproducing the original inclusive upper bound) and returns m_aTasks[nTaskId]. Because m_aTasks::operator[] enforces nIndex < m_nCount, MSVC 7.1 folds the redundant lower-bound test and emits a single jl check that triggers the exobase.h line 0x72b assertion only if nTaskId == m_nCount. When nTaskId falls outside [0, m_nCount], it formats "GetTask(): Task \"%d\" Not Found!\n" into an 80-byte stack buffer (triggering MSVC's /GS stack cookie and 0x54-byte frame) via _snprintf, explicitly null-terminates szBuffer[79], logs the error via g_pExoBase->m_pDebug->LogError(0x1df, ".\\cjournal.cpp", szBuffer), and returns null.
 */

#include <stdio.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
    void LogError(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CJournalTask;

class CJournalTaskArray {
public:
    int m_nCount;
    int m_nAllocated;
    CJournalTask** m_pElements;

    CJournalTask*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CJournal {
public:
    unsigned char m_pad00[0x48];
    CJournalTaskArray m_aTasks;

    CJournalTask* GetTask(int nTaskId);
};

CJournalTask* CJournal::GetTask(int nTaskId) {
    if (nTaskId >= 0 && nTaskId <= m_aTasks.m_nCount) {
        return m_aTasks[nTaskId];
    }

    char szBuffer[80];
    _snprintf(szBuffer, 80, "GetTask(): Task \"%d\" Not Found!\n", nTaskId);
    szBuffer[79] = '\0';
    g_pExoBase->m_pDebug->LogError(0x1df, ".\\cjournal.cpp", szBuffer);
    return 0;
}
