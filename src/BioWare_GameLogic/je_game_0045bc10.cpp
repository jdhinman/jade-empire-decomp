// Function: je_game_0045bc10
// Address:  0x0045bc10 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:08:47.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045bc10
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine quest journal accessor CJournal::GetQuest in BioWare_GameLogic.cpp (.\cjournal.cpp). Retrieves a CQuest* entry by zero-based index from either the raw quest array or the sorted quest array, lazily rebuilding the sorted array when its element count is out of sync, and logging a formatted debug assertion if the requested index is out of bounds.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CJournal* containing:
 *   - +0x04: CQuestArray m_aSortedQuests (12-byte container with int m_nCount at +0x04).
 *   - +0x10: CQuestArray m_aQuests (12-byte container with int m_nCount at +0x10).
 * - nIndex ([esp+0x5C] after frame/save): int zero-based quest index.
 * - bUseSorted ([esp+0x60]): int boolean flag selecting between m_aQuests (0) and m_aSortedQuests (non-zero).
 * - g_pExoBase->m_pDebug (+0x08): CExoDebug* for WriteAssert(0x385, ".\\cjournal.cpp", szMsg).
 * 
 * Algorithm & Side Effects:
 * 1. Validates 0 <= nIndex < m_aQuests.m_nCount. If out of range, formats "CJournal::GetQuest(): \"%d\" Invalid Quest Index!\n" into a local char szMsg[80] via _snprintf, explicitly null-terminates szMsg[79] = 0, calls WriteAssert at line 901 (0x385), and returns NULL.
 * 2. If bUseSorted == 0, returns *m_aQuests.GetAt(nIndex).
 * 3. Otherwise checks if m_aSortedQuests.m_nCount != m_aQuests.m_nCount; if out of sync, calls SortQuests(-1) to refresh the sorted view, then returns *m_aSortedQuests.GetAt(nIndex).
 * 
 * Compiler Codegen Notes:
 * The 80-byte local char buffer triggers MSVC 7.1 /GS stack cookie protection (0x54-byte frame with __security_check_cookie in all three return epilogues) and matches all 59 instructions identically.
 */

extern "C" int __cdecl _snprintf(char* szBuf, uint32_t nCount, const char* szFmt, ...);

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CQuest;

struct CQuestArray {
    int m_nCount;
    unsigned char m_pad04[0x8];

    CQuest** GetAt(int nIndex);
};

class CJournal {
public:
    unsigned char m_pad00[0x4];
    CQuestArray m_aSortedQuests;
    CQuestArray m_aQuests;

    void SortQuests(int nSortMode);
    CQuest* GetQuest(int nIndex, int bUseSorted);
};

CQuest* CJournal::GetQuest(int nIndex, int bUseSorted) {
    if (nIndex < 0 || nIndex >= m_aQuests.m_nCount) {
        char szMsg[80];
        _snprintf(szMsg, 80, "CJournal::GetQuest(): \"%d\" Invalid Quest Index!\n", nIndex);
        szMsg[79] = 0;
        g_pExoBase->m_pDebug->WriteAssert(0x385, ".\\cjournal.cpp", szMsg);
        return 0;
    }

    if (!bUseSorted) {
        return *m_aQuests.GetAt(nIndex);
    }

    if (m_aSortedQuests.m_nCount != m_aQuests.m_nCount) {
        SortQuests(-1);
    }
    return *m_aSortedQuests.GetAt(nIndex);
}
