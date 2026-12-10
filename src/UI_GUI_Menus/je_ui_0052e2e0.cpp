// Function: je_ui_0052e2e0
// Address:  0x0052e2e0 (886 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:14:44.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052e2e0
/*
 * Notes:
 * CGuiJournalPanel::OnSelectEntry(int nArg1, int nArg2) handles entry selection in the journal/lore GUI menu (UI_GUI_Menus subsystem), skipping non-selectable divider rows and displaying the matching entry's localized description text.
 * 
 * Parameters and Layout:
 * - Takes (int nArg1, int nArg2) (__thiscall ret 8); returns early when nArg2 <= 0.
 * - Uses two embedded 0x54c-byte CGuiListBox widgets: m_lstCategories at +0xeac and m_lstEntries at +0x13f8 (with short m_nSelectedRow at +0x51e -> panel +0x1916).
 * - References CJournalManager* m_pJournalMgr at +0x2650, int m_nLastSelectedRow at +0x2654, and unsigned char m_nGender at +0x2a3c.
 * - Each CTlkString is 20 bytes: CExoString m_sString (+0x00..+0x0b), int m_nStrRef (+0x0c, default -1), and int m_bUseGender (+0x10, default 1).
 * 
 * Algorithm and Side Effects:
 * - Reads the selected list item text (+0x1b8) and m_nSelectedRow from m_lstEntries into CTlkString sSelected, and initializes divider marker sDivider with StrRef 0x82a and empty text.
 * - Compares sSelected.GetString(m_nGender) == sDivider.GetString(0). If the user landed on a divider row, steps selection up (nRow - 1) if m_nLastSelectedRow > nRow or down (nRow + 1) otherwise via m_lstEntries.SetSelectedRow(..., 0) and returns.
 * - Otherwise updates m_nLastSelectedRow = nRow, populates sCategory from m_lstCategories.GetSelectedItem() if non-null, and looks up the category via m_pJournalMgr->FindCategory(sCategory).
 * - Iterates all groups (0 .. pCategory->m_nGroupCount at +0x54) with bit 0x20000 set in CJournalGroup::m_nFlags (+0x14), and scans entries (0 .. pGroup->m_nEntryCount at +0x18). On matching pEntry->m_sTitle.GetString(m_nGender) == sSelected.GetString(m_nGender), passes pEntry->m_sDescription.GetString(m_nGender) by value to SetDescriptionText and breaks.
 * 
 * Compiler Codegen Notes:
 * - Declaring CExoString(const CExoString&) lets MSVC construct SetDescriptionText's by-value argument directly into esp without a local temporary, and testing nArg2 <= 0 allows reusing the dead nArg2 stack slot [esp+0x8c] for exact 0x68-byte frame parity.
 * - Using 32-bit unsigned int m_nFlags with mask 0x20000 (which compiles to test BYTE PTR [esi+0x16], 0x2) resolves the symmetric ebp/esi constant tie between -1 and 1 in the CTlkString initializations.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const CExoString& other);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* pStr);
    int operator==(const CExoString& other) const;
};

class CTlkString {
public:
    CExoString m_sString; // +0x00..+0x0b
    int m_nStrRef;        // +0x0c
    int m_bUseGender;     // +0x10 (total 0x14 bytes)

    CTlkString() { m_nStrRef = -1; m_bUseGender = 1; }
    void SetText(const CExoString& s) { m_nStrRef = -1; m_sString = s; }
    CExoString GetString(unsigned char nGender) const;
};

class CGuiListItem {
public:
    int m_nPad00[110];
    CExoString m_sText; // +0x1b8
};

class CGuiListBox {
public:
    int m_nPad00[327];          // +0x000..+0x51b
    short m_nPad51c;            // +0x51c
    short m_nSelectedRow;       // +0x51e
    int m_nPad520[11];          // +0x520..+0x54b (total 0x54c bytes)

    CGuiListItem* GetSelectedItem();
    void SetSelectedRow(int nRow, int bNotify);
};

class CJournalEntry {
public:
    CTlkString m_sTitle;       // +0x00..+0x13
    CTlkString m_sDescription; // +0x14..+0x27
};

class CJournalGroup {
public:
    int m_nPad00[5];
    unsigned int m_nFlags; // +0x14 (bit 0x20000)
    int m_nEntryCount;      // +0x18

    CJournalEntry* GetEntry(int nIndex);
};

class CJournalCategory {
public:
    int m_nPad00[21];
    int m_nGroupCount; // +0x54

    CJournalGroup* GetGroup(int nIndex);
};

class CJournalManager {
public:
    CJournalCategory* FindCategory(const CTlkString& sCategory);
};

class CGuiJournalPanel {
public:
    int m_nPad00[939];           // +0x000..+0xeab
    CGuiListBox m_lstCategories; // +0xeac..+0x13f7
    CGuiListBox m_lstEntries;    // +0x13f8..+0x1943 (m_nSelectedRow at +0x1916)
    int m_nPad1944[835];         // +0x1944..+0x264f
    CJournalManager* m_pJournalMgr;  // +0x2650
    int m_nLastSelectedRow;      // +0x2654
    int m_nPad2658[249];         // +0x2658..+0x2a3b
    unsigned char m_nGender;     // +0x2a3c

    void SetDescriptionText(CExoString sDesc);
    void OnSelectEntry(int nArg1, int nArg2);
};

void CGuiJournalPanel::OnSelectEntry(int nArg1, int nArg2) {
    if (nArg2 <= 0) {
        return;
    }

    CTlkString sSelected;
    CTlkString sDivider;

    CGuiListItem* pItem = m_lstEntries.GetSelectedItem();
    int nRow = m_lstEntries.m_nSelectedRow;
    sSelected.SetText(pItem->m_sText);

    sDivider.m_nStrRef = 0x82a;
    sDivider.m_sString = "";

    if (sSelected.GetString(m_nGender) == sDivider.GetString(0)) {
        if (m_nLastSelectedRow > nRow) {
            m_lstEntries.SetSelectedRow(nRow - 1, 0);
        } else {
            m_lstEntries.SetSelectedRow(nRow + 1, 0);
        }
        return;
    }

    m_nLastSelectedRow = nRow;

    CTlkString sCategory;
    if (m_lstCategories.GetSelectedItem()) {
        sCategory.SetText(m_lstCategories.GetSelectedItem()->m_sText);
    }

    CJournalCategory* pCategory = m_pJournalMgr->FindCategory(sCategory);
    if (!pCategory) {
        return;
    }

    for (int i = 0; i < pCategory->m_nGroupCount; ++i) {
        CJournalGroup* pGroup = pCategory->GetGroup(i);
        if (pGroup && (pGroup->m_nFlags & 0x20000)) {
            for (int j = 0; j < pGroup->m_nEntryCount; ++j) {
                CJournalEntry* pEntry = pGroup->GetEntry(j);
                if (pEntry && (pEntry->m_sTitle.GetString(m_nGender) == sSelected.GetString(m_nGender))) {
                    SetDescriptionText(pEntry->m_sDescription.GetString(m_nGender));
                    break;
                }
            }
        }
    }
}
