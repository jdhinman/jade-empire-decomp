// Function: je_crt_00580b50
// Address:  0x00580b50 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:34:05.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580b50
/*
 * Notes:
 * CGuiNotificationManager::NotifyJournalEntry(unsigned int nIndex) displays an on-screen HUD notification when the player unlocks a new journal entry that has not yet been marked as discovered.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, saved at [esp+0x0c]): CGuiNotificationManager instance.
 * - `nIndex` ([esp+0x50], ESI): Unsigned zero-based index into the journal entry list.
 * - `g_pAppManager` (0x76c924): Global application manager holding `CJournalManager*` at +0xac and `CTlkTable*` at +0xbc.
 * - `CJournalManager`: holds `CJournalEntryList*` at +0x0c; `CJournalEntryList` stores `CJournalEntry* m_pEntries` at +0x4c and `uint32_t m_nCount` at +0x50, with each `CJournalEntry` being 0xbc (188) bytes and `m_bDiscovered` at +0x44.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `pJournal->m_pEntryList->GetEntry(nIndex)` twice via short-circuit `&&`: if the entry exists and `m_bDiscovered` is non-zero, returns early without queueing a notification.
 * 2. Fetches the entry's title StrRef via `GetEntryTitleStrRef(nIndex)` and constructs a 12-byte `CExoString sIcon` from `GetEntryIconResRef(nIndex)->GetResRefStr()`.
 * 3. Looks up prefix StrRef `0x1f806` (129030) from `CTlkTable::GetSimpleString`, concatenates the localized entry title via `CExoString::operator+` and `operator=`, and passes both `sMessage` and `sIcon` by value to `QueueNotification(sMessage, sIcon)`.
 * 
 * Codegen Notes:
 * Using an `if`-statement `GetEntry` helper and inline `GetTlkTable()`/`GetJournalManager()` accessors aligns MSVC 7.1's scratch register allocation (`ecx`/`edx`/`eax`) across all 107 instructions, with exact 0x38 local frame and 5 EH states (0..4).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString(const char* szSource);
    CExoString(const CExoString& sOther);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    CExoString operator+(const CExoString& sOther) const;
};

class CResRef {
public:
    char m_resRef[16];
    const char* GetResRefStr() const;
};

class CTlkTable {
public:
    CExoString GetSimpleString(unsigned int nStrRef, int bUseGender, int bAllowEmpty);
};

struct CJournalEntry {
    unsigned char m_pad00[0x44];
    int m_bDiscovered;
    unsigned char m_pad48[0x74];
};

struct CJournalEntryList {
    unsigned char m_pad00[0x4c];
    CJournalEntry* m_pEntries;
    unsigned int m_nCount;

    CJournalEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

class CJournalManager {
public:
    unsigned char m_pad00[0x0c];
    CJournalEntryList* m_pEntryList;

    unsigned int GetEntryTitleStrRef(unsigned int nIndex);
    CResRef* GetEntryIconResRef(unsigned int nIndex);
};

class CAppManager {
public:
    unsigned char m_pad00[0xac];
    CJournalManager* m_pJournalManager;
    unsigned char m_padB0[0x0c];
    CTlkTable* m_pTlkTable;

    CJournalManager* GetJournalManager() { return m_pJournalManager; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CAppManager* g_pAppManager;

class CGuiNotificationManager {
public:
    void QueueNotification(CExoString sMessage, CExoString sIcon);
    void NotifyJournalEntry(unsigned int nIndex);
};

void CGuiNotificationManager::NotifyJournalEntry(unsigned int nIndex) {
    CJournalManager* pJournal = g_pAppManager->GetJournalManager();
    if (pJournal->m_pEntryList->GetEntry(nIndex) &&
        pJournal->m_pEntryList->GetEntry(nIndex)->m_bDiscovered) {
        return;
    }

    unsigned int nTitleStrRef = pJournal->GetEntryTitleStrRef(nIndex);
    CExoString sIcon(pJournal->GetEntryIconResRef(nIndex)->GetResRefStr());
    CExoString sMessage = g_pAppManager->GetTlkTable()->GetSimpleString(0x1f806, 1, 0);
    sMessage = sMessage + g_pAppManager->GetTlkTable()->GetSimpleString(nTitleStrRef, 1, 0);
    QueueNotification(sMessage, sIcon);
}
