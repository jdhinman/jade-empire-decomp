// Function: je_crt_0045a030
// Address:  0x0045a030 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:14:22.493Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a030
/*
 * Notes:
 * CJournal::GetQuestByName(const CExoLocString& sName) searches the player journal's quest array for a quest matching the localized display name sName, logging an error and returning null if no match exists.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CJournal* with embedded CExoArrayList<CJournalQuest*> m_aQuests at +0x10 (m_nNum at +0x10, m_nArraySize at +0x14, m_pElements at +0x18).
 * - sName ([esp+0x8c]): const CExoLocString& target quest name.
 * - CJournalQuest has its CExoLocString m_sName field at offset +0x0.
 * - Global g_pExoDebug (+0x8 -> CExoDebugInternal*) provides Assert (line 0x72b in exobase.h) and LogError (line 0x3ca in .\cjournal.cpp).
 * 
 * Algorithm & Side Effects:
 * - Extracts the default-gender string CExoString sTargetName = sName.GetString(0).
 * - Loops i = 0..m_aQuests.m_nNum-1, fetching m_aQuests[i] (with bounds-checked operator[]) and comparing m_aQuests[i]->m_sName.GetString(0) == sTargetName; on match, returns m_aQuests[i] (re-indexing m_aQuests[i] and destroying sTargetName).
 * - If not found, formats `GetQuestByName(): Quest "%s" Not Found!\n` into a stack buffer char szError[80] via _snprintf(szError, 80, ..., sName.GetString(0).CStr()), null-terminates szError[79] = '\0', logs it via g_pExoDebug->GetInternal()->LogError(0x3ca, ".\cjournal.cpp", szError), destroys sTargetName, and returns 0.
 * 
 * Codegen Details:
 * - Local char szError[80] triggers a /GS stack security cookie (+0x6c frame) alongside C++ EH (fs:0x0) for sTargetName and the two GetString(0) temporaries; inline CExoDebug::GetInternal() aligns the eax/edx scratch register phase at LogError.
 */

extern "C" int _snprintf(char* buffer, size_t count, const char* format, ...);

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    ~CExoString();
    int32_t operator==(const CExoString& other) const;
    const char* CStr() const;
};

class CExoLocString {
public:
    CExoString GetString(int32_t nGender) const;
};

class CExoDebugInternal {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
    void LogError(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoDebug {
public:
    uint8_t m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
    CExoDebugInternal* GetInternal() { return m_pInternal; }
};

extern CExoDebug* g_pExoDebug;

class CJournalQuest {
public:
    CExoLocString m_sName;
};

class CExoArrayListQuest {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    CJournalQuest** m_pElements;

    __forceinline CJournalQuest*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CJournal {
public:
    uint8_t m_pad00[0x10];
    CExoArrayListQuest m_aQuests;

    CJournalQuest* GetQuestByName(const CExoLocString& sName);
};

CJournalQuest* CJournal::GetQuestByName(const CExoLocString& sName) {
    CExoString sTargetName = sName.GetString(0);

    for (int32_t i = 0; i < m_aQuests.m_nNum; ++i) {
        if (m_aQuests[i]->m_sName.GetString(0) == sTargetName) {
            return m_aQuests[i];
        }
    }

    char szError[80];
    _snprintf(szError, 80, "GetQuestByName(): Quest \"%s\" Not Found!\n", sName.GetString(0).CStr());
    szError[79] = '\0';
    g_pExoDebug->GetInternal()->LogError(0x3ca, ".\\cjournal.cpp", szError);
    return 0;
}
