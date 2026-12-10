// Function: je_crt_0045a280
// Address:  0x0045a280 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:31:58.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a280
/*
 * Notes:
 * Subsystem: Quest / Journal Entry Activation & Notification (Engine_Runtime_CRT.cpp).
 * Role: Updates a journal entry's active bitfield flag (`+0x16` bit 1) and, when activated while its parent journal manager is unlocked, pushes the first sub-entry's localized notification text to the manager and marks the manager dirty.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CJournalEntry*` in `ecx`):
 *   - `+0x10`: `CJournalManager* m_pManager` (parent manager; `+0x38` bit 2 = `m_bLocked`, `+0x38` bit 4 = `m_bDirty`).
 *   - `+0x16`: packed bitfield byte where bit 1 (`0x02`) is `m_bActive`.
 *   - `+0x18..+0x20`: `CCharArray m_aEntryKeys` (`+0x18` = `int m_nNum`, `+0x1c` = `int m_nAlloc`, `+0x20` = `char* m_pElements`, with `exobase.h:1835` bounds-checking `operator[]`).
 * - `CJournalSubEntry`: `+0x28` embeds `CExoLocString m_locText` (`+0x28` = `char* m_sText`, `+0x34` = `int m_nStrRef`).
 * - `bActive` (`bool`, `[esp+0x4]`): new active bit value.
 * 
 * Algorithm & Codegen Details:
 * Updates bit 1 of `[esi+0x16]` via MSVC's standard bitfield idiom (`add al, al; xor; and 2; xor`). If `m_bActive` is now set, `m_pManager != 0`, and `!m_pManager->m_bLocked`, calls the same-TU sibling `GetSubEntry(0)` (`0x45a230`), which inlines here and constant-folds the `operator[]` bounds-check assert away (while still preventing early CSE of `m_pManager` into `ecx`, keeping `eax` for the lock check and reloading `ecx` for `0x459df0`). If the returned `CJournalSubEntry*` is non-null and its localized text is non-empty (`m_nStrRef != -1 || (m_sText && m_sText[0])`), passes `&pSub->m_locText` to `m_pManager->SetNotificationText` (`0x459a00`). Finally sets `m_pManager->m_bDirty` (`or BYTE PTR [esi+0x38], 0x10`). Modders suppressing or customizing quest-update banners can hook `SetNotificationText` (`0x459a00`).
 */

struct CAssertHandler {
    void Assert(int nLine, const char* sFile, int nFlag);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

struct CExoLocString {
    char* m_sText;
    unsigned char m_pad04[0x8];
    int m_nStrRef;
    __forceinline bool HasText() const {
        return m_nStrRef != -1 || (m_sText != 0 && m_sText[0] != '\0');
    }
};

struct CJournalSubEntry {
    unsigned char m_pad00[0x28];
    CExoLocString m_locText;
};

class CJournalManager {
public:
    unsigned char m_pad00[0x38];
    unsigned char m_bBit0 : 1;
    unsigned char m_bBit1 : 1;
    unsigned char m_bLocked : 1;
    unsigned char m_bBit3 : 1;
    unsigned char m_bDirty : 1;

    CJournalSubEntry* GetSubEntry(int nKey);
    void SetNotificationText(CExoLocString* pText);
};

class CCharArray {
public:
    int m_nNum;
    int m_nAlloc;
    char* m_pElements;

    char& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pApp->m_pAssert->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CJournalEntry {
public:
    unsigned char m_pad00[0x10];
    CJournalManager* m_pManager;
    unsigned char m_pad14[0x2];
    unsigned char m_bBit0 : 1;
    unsigned char m_bActive : 1;
    unsigned char m_pad17[0x1];
    CCharArray m_aEntryKeys;

    CJournalSubEntry* GetSubEntry(int nIndex);
    void SetActive(bool bActive);
};

CJournalSubEntry* CJournalEntry::GetSubEntry(int nIndex) {
    if (nIndex >= m_aEntryKeys.m_nNum) {
        return 0;
    }
    return m_pManager->GetSubEntry(m_aEntryKeys[nIndex]);
}

void CJournalEntry::SetActive(bool bActive) {
    m_bActive = bActive;
    if (m_bActive && m_pManager != 0 && !m_pManager->m_bLocked) {
        CJournalSubEntry* pSub = GetSubEntry(0);
        if (pSub != 0 && pSub->m_locText.HasText()) {
            m_pManager->SetNotificationText(&pSub->m_locText);
        }
        m_pManager->m_bDirty = 1;
    }
}
