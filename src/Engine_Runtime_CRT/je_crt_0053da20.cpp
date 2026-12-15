// Function: je_crt_0053da20
// Address:  0x0053da20 (342 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:52:11.366Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053da20
/*
 * Notes:
 * CGuiSelectScreen::OnCommand (VA 0x0053DA20, 342 bytes) handles confirmation input on the character/item selection screen in Jade Empire's GUI subsystem.
 * 
 * Parameters and key layout:
 * - this (ECX): CGuiSelectScreen instance:
 *   - +0x28: CGuiManager* m_pGuiManager (screen GUI manager for playing confirm sound 0)
 *   - +0xD8: int32_t m_nSelectedIndex (currently highlighted entry index)
 *   - +0x40E4: CSelectEntryArray m_aEntries (CExoArrayList<CSelectEntry*>, m_nNum at +0x00, m_pElements at +0x08)
 * - CSelectEntry: +0x1C uint8_t m_nFlags, +0x20 uint32_t m_nStrRef, +0x50 int32_t m_bEnabled.
 * - Stack args (ret 0x8): pSender (unused), pCommand (checked against (void*)1 or &g_kConfirmCommand).
 * 
 * Behavior and side effects:
 * 1. Returns immediately unless pCommand matches 1 or the confirm command symbol.
 * 2. Validates selection: if g_bDemoMode is active, m_nSelectedIndex must be in [0, 2]; additionally m_aEntries[m_nSelectedIndex]->m_bEnabled must be non-zero (with inline bounds assertion referencing ../commoninclude\exobase.h line 0x72B).
 * 3. If invalid or disabled, plays error sound 1 via g_pClientApp->m_pGuiManager->PlaySound(1) and returns.
 * 4. Otherwise plays confirm sound 0, looks up the selected CSelectEntry, and fetches its localized name string via g_pExoBase->GetTlkTable()->GetSimpleString(pEntry->m_nStrRef, 1, 0) into a 12-byte CJadeString (EH state 0).
 * 5. If g_bSkipConfirm == 1 or g_bDemoMode != 0, calls SelectDirect(sName) by const reference; otherwise passes sName by value (copy-constructed on stack) and zero-extended pEntry->m_nFlags to ShowConfirmDialog. Destroys sName before returning.
 * 
 * Codegen note: Using the inline CExoBase::GetTlkTable() getter loads m_pTlkTable into ECX prior to pushing GetSimpleString arguments, matching the exact scratch-register allocation (EDX/ECX/EAX) and 0x0C-byte local frame.
 */

class CJadeString {
public:
    CJadeString(const CJadeString& other);
    ~CJadeString();

    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CTlkTable {
public:
    CJadeString GetSimpleString(uint32_t nStrRef, int32_t bFlag1, int32_t bFlag2);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
    unsigned char m_pad0C[0x04];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

class CGuiManager {
public:
    void PlaySound(int32_t nSoundId);
};

class CClientApp {
public:
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

struct CSelectEntry {
    unsigned char m_pad00[0x1C];
    uint8_t m_nFlags;
    unsigned char m_pad1D[0x03];
    uint32_t m_nStrRef;
    unsigned char m_pad24[0x2C];
    int32_t m_bEnabled;
};

extern CExoBase* g_pExoBase;

class CSelectEntryArray {
public:
    CSelectEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    CSelectEntry*& GetElement(int32_t nIndex);

    int32_t m_nNum;
    int32_t m_nArraySize;
    CSelectEntry** m_pElements;
};

extern CClientApp* g_pClientApp;
extern int32_t g_bDemoMode;
extern int32_t g_bSkipConfirm;
extern int32_t g_kConfirmCommand;

class CGuiSelectScreen {
public:
    void OnCommand(void* pSender, void* pCommand);
    void ShowConfirmDialog(CJadeString sName, int32_t nFlags);
    void SelectDirect(const CJadeString& sName);

    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2C[0xAC];
    int32_t m_nSelectedIndex;
    unsigned char m_padDC[0x4008];
    CSelectEntryArray m_aEntries;
};

void CGuiSelectScreen::OnCommand(void* pSender, void* pCommand) {
    if (pCommand != (void*)1 && pCommand != (void*)&g_kConfirmCommand) {
        return;
    }

    if ((!g_bDemoMode || (m_nSelectedIndex >= 0 && m_nSelectedIndex <= 2))
        && m_aEntries[m_nSelectedIndex]->m_bEnabled) {
        m_pGuiManager->PlaySound(0);

        CSelectEntry* pEntry = m_aEntries.GetElement(m_nSelectedIndex);
        CJadeString sName = g_pExoBase->GetTlkTable()->GetSimpleString(pEntry->m_nStrRef, 1, 0);

        if (g_bSkipConfirm == 1 || g_bDemoMode != 0) {
            SelectDirect(sName);
        } else {
            ShowConfirmDialog(sName, pEntry->m_nFlags);
        }
    } else {
        g_pClientApp->m_pGuiManager->PlaySound(1);
    }
}
