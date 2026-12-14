// Function: je_crt_00459d70
// Address:  0x00459d70 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:46:04.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459d70
/*
 * Notes:
 * Retrieves a CTaskGroup* by index from the player's quest journal in CJournal::GetTaskGroup (cjournal.cpp), logging an error message and returning NULL if the index is out of range.
 * 
 * Parameters & Struct Layout:
 * - this (CJournal* in ECX): embeds CExoArrayList<CTaskGroup*> m_aTaskGroups at offset +0x54 (int m_nCount at +0x54, int m_nAllocated at +0x58, CTaskGroup** m_pElements at +0x5c).
 * - nIndex (int): zero-based task group index to look up.
 * - g_pDebugSystem (global CDebugSystem*): CDebugLog* m_pLog at +0x8.
 * 
 * Algorithm & Side Effects:
 * - If nIndex >= 0 && nIndex < m_aTaskGroups.m_nCount, returns m_aTaskGroups[nIndex].
 * - Otherwise formats "GetTaskGroup(): TaskGroup \"%d\" Not Found!\n" into a local 80-byte buffer via _snprintf, explicitly null-terminates szBuffer[79] = '\0', logs it via g_pDebugSystem->m_pLog->LogError(0x1a7, ".\\cjournal.cpp", szBuffer), and returns NULL.
 * 
 * Compiler Codegen:
 * - Using CExoArrayList::operator[] (whose internal bounds-check assert is proven dead by the outer range check) causes MSVC 7.1 to allocate callee-saved ESI for nIndex and EDI for this, while the 80-byte char buffer triggers a /GS stack cookie (0x54-byte frame).
 */

#include "je_common.h"
#include <stdio.h>

struct CDebugLog {
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogError(0x72b, "exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

struct CTaskGroup;

class CJournal {
public:
    unsigned char m_pad00[0x54];
    CExoArrayList<CTaskGroup*> m_aTaskGroups;

    CTaskGroup* GetTaskGroup(int nIndex);
};

CTaskGroup* CJournal::GetTaskGroup(int nIndex) {
    if (nIndex >= 0 && nIndex < m_aTaskGroups.m_nCount) {
        return m_aTaskGroups[nIndex];
    }

    char szBuffer[80];
    _snprintf(szBuffer, 80, "GetTaskGroup(): TaskGroup \"%d\" Not Found!\n", nIndex);
    szBuffer[79] = '\0';
    g_pDebugSystem->m_pLog->LogError(0x1a7, ".\\cjournal.cpp", szBuffer);
    return NULL;
}
