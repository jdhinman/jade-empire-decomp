// Function: je_crt_0045a450
// Address:  0x0045a450 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:57:22.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a450
/*
 * Notes:
 * CJournal::GetTaskFromTaskGroup looks up a CJournalTask inside a specified CJournalTaskGroup by integer group index (nGroupId) and task index (nTaskId). On CJournal, m_aTaskGroups is a bounds-checked dynamic array at +0x54 (m_nCount at +0x54, m_nAllocated at +0x58, m_pElements at +0x5c).
 * 
 * The method validates nGroupId >= 0 && nGroupId <= m_aTaskGroups.m_nCount (preserving the original inclusive upper bound) and delegates to m_aTaskGroups[nGroupId]->GetTask(nTaskId). As with CJournal::GetTask, the inlined bounds-checked operator[] causes MSVC 7.1 to retain a single jl check for nGroupId == m_nCount that asserts exobase.h line 0x72b. When nGroupId is out of range, it formats "GetTaskFromTaskGroup(): Task \"%d\" in TaskGroup \"%d\" Not Found!\n" with (nTaskId, nGroupId) into an 80-byte /GS-protected stack buffer via _snprintf, null-terminates szBuffer[79], logs the failure via g_pExoBase->m_pDebug->LogError(0x1bd, ".\\cjournal.cpp", szBuffer), and returns null.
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

class CJournalTaskGroup {
public:
    CJournalTask* GetTask(int nTaskId);
};

class CJournalGroupArray {
public:
    int m_nCount;
    int m_nAllocated;
    CJournalTaskGroup** m_pElements;

    CJournalTaskGroup*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CJournal {
public:
    unsigned char m_pad00[0x54];
    CJournalGroupArray m_aTaskGroups;

    CJournalTask* GetTaskFromTaskGroup(int nGroupId, int nTaskId);
};

CJournalTask* CJournal::GetTaskFromTaskGroup(int nGroupId, int nTaskId) {
    if (nGroupId >= 0 && nGroupId <= m_aTaskGroups.m_nCount) {
        return m_aTaskGroups[nGroupId]->GetTask(nTaskId);
    }

    char szBuffer[80];
    _snprintf(szBuffer, 80, "GetTaskFromTaskGroup(): Task \"%d\" in TaskGroup \"%d\" Not Found!\n", nTaskId, nGroupId);
    szBuffer[79] = '\0';
    g_pExoBase->m_pDebug->LogError(0x1bd, ".\\cjournal.cpp", szBuffer);
    return 0;
}
