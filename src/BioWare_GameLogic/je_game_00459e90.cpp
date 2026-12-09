// Function: je_game_00459e90
// Address:  0x00459e90 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:41:53.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00459e90
/*
 * Notes:
 * Looks up a journal task entry by numeric identifier within a CJournalQuest's task list (BioWare_GameLogic.cpp / cjournal.cpp:0x204), asserting with a formatted diagnostic message if no matching task exists.
 * 
 * Parameters and Struct Layout (CJournalQuest::GetTaskByIdentifier, __thiscall, ret 0x4):
 * - nIdentifier (int, [esp+0x4]): target task identifier compared against each task's 16-bit signed m_nIdentifier.
 * - CJournalQuest: +0x28 CJournalResRef m_cQuestTag (16-byte CResRef, GetResRefStr at 0x00654ea0), +0x48 CExoArrayList<CJournalTask*> m_aTasks (m_nNum at +0x48, m_nArraySize at +0x4c, m_pElement at +0x50).
 * - CJournalTask: +0x54 short m_nIdentifier.
 * - Global g_pExoBase (0x0076c588) -> +0x8 CExoDebug*.
 * 
 * Algorithm and Side Effects:
 * - Iterates i = 0 .. m_aTasks.m_nNum - 1 using CExoArrayList::operator[] (bounds-checked against [0, m_nNum) with assert at exobase.h:0x72b via 0x006531f0).
 * - When m_aTasks[i]->m_nIdentifier == nIdentifier, returns m_aTasks[i] (performing a second inlined operator[] lookup on the return path).
 * - If no task matches, formats an 80-byte /GS-protected stack buffer via _snprintf (0x006b2ed4) with nIdentifier and m_cQuestTag.GetResRefStr(), explicitly null-terminates szError[79] = '\0', invokes g_pExoBase->m_pDebug->AssertMsg(0x204, ".\\cjournal.cpp", szError) (0x005a3290), and returns NULL.
 * 
 * Compiler Codegen Notes:
 * - Inlining CExoArrayList<CJournalTask*>::operator[] into both the loop comparison and return statement reproduces the two bounds-assert blocks, 0x54-byte /GS frame, and dual /GS-checked epilogues under MSVC 7.1 (/O2 /GS).
 */

#include <stdio.h>

struct CExoDebug {
    void AssertBounds(int nLine, const char* szFile, const char* szMsg);
    void AssertMsg(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x8
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertBounds(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CJournalResRef {
    char m_resRef[16];

    const char* GetResRefStr() const;
};

struct CJournalTask {
    unsigned char m_pad00[0x54];
    short m_nIdentifier; // +0x54
};

struct CJournalQuest {
    unsigned char m_pad00[0x28];
    CJournalResRef m_cQuestTag;            // +0x28
    unsigned char m_pad38[0x10];
    CExoArrayList<CJournalTask*> m_aTasks; // +0x48

    CJournalTask* GetTaskByIdentifier(int nIdentifier);
};

CJournalTask* CJournalQuest::GetTaskByIdentifier(int nIdentifier)
{
    for (int i = 0; i < m_aTasks.m_nNum; ++i) {
        if (m_aTasks[i]->m_nIdentifier == nIdentifier) {
            return m_aTasks[i];
        }
    }

    char szError[80];
    _snprintf(szError, 80, "GetTaskByIdentifier(): Task \"%d\" in Quest \"%s\" Not Found.", nIdentifier, m_cQuestTag.GetResRefStr());
    szError[79] = '\0';
    g_pExoBase->m_pDebug->AssertMsg(0x204, ".\\cjournal.cpp", szError);
    return 0;
}
