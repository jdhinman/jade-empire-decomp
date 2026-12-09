// Function: je_ui_0052e680
// Address:  0x0052e680 (1421 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:10:03.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052e680
/*
 * Notes:
 * CGuiJournal::OnQuestSelected(void* pSender, int nEventType) (0x0052e680, cguijournal.cpp) handles quest selection events in the journal UI screen, rebuilding the scrollable list of journal entry labels and divider widgets for the newly selected quest.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CGuiJournal*):
 *   - +0x0eac: m_questList (CGuiListBox of selectable quest buttons)
 *   - +0x13f8: m_entryList (CGuiListBox displaying the selected quest's entries)
 *   - +0x18d8: m_templateRect (16-byte CGuiRect template for entry labels)
 *   - +0x191c: m_nTemplateProto (int prototype/style ID for entry labels)
 *   - +0x2650: m_pJournal (CJournalData* quest database)
 *   - +0x2654: m_nCurrentPage (reset to 0)
 *   - +0x2658: m_nJournalMode (skips entry population when == 3)
 *   - +0x2a3c: m_nGender (unsigned char passed to CExoLocString::GetString)
 *   - +0x2a50: m_bUpdated (set to 1 on completion)
 * - nEventType (int, stack +0x08): returns immediately unless nEventType == 1.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the selected button from m_questList (+0xeac), copies its label text (+0x1b8) into a local 20-byte CExoLocString, and looks up the quest via m_pJournal->FindQuest. If missing, formats "Could not find quest %s.  Bad label on button!" and logs an error at cguijournal.cpp line 0x40c.
 * 2. Clears m_entryList, initializes rect from m_templateRect with height 25, and resets the temporary widget array.
 * 3. If m_nJournalMode != 3, iterates over quest categories (+0x54). For active non-hidden categories (`(m_nFlags & 2) && IsHidden() != 1`), scans for the first completed entry when `(m_nFlags & 4) == 0`, then creates 0x2b4-byte CGuiJournalLabel widgets for matching uncompleted entries, sizes each via GetRequiredHeight(-1), registers callback 0x1d, and inserts separator labels (strref 0x82a, align 0x12) between non-grouped entries.
 * 4. Calls SetQuestTitle with the localized quest title passed by value, populates m_entryList via SetItems(&aEntryWidgets, 1, 0, 1, 1), updates divider widget flags (`(flags & ~0x38) | 0x4` at +0x38), and sets m_bUpdated = 1.
 * 
 * Codegen Details:
 * - Defining `CGuiObjectArray::Add` in the same TU enables MSVC 7.1 mod/ref escape analysis so `aDividerWidgets.m_nCount` stays enregistered in `ebp` across calls and early-return paths elide redundant `delete[]` checks.
 * - Using the inline `CJournalEntry::IsCompleted()` helper unlocks exact `/G7` scheduling and register allocation across all 372 instructions and 8 C++ EH states (0..7).
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CJournalExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CJournalExoString();
    CJournalExoString(const CJournalExoString& other);
    ~CJournalExoString();
    CJournalExoString& operator=(const CJournalExoString& other);
    const char* CStr() const;
    void Format(const char* szFormat, ...);
};

struct CExoLocString {
    CJournalExoString m_sText;
    int m_nStrRef;
    int m_nFlag;

    CExoLocString() {
        m_nStrRef = -1;
        m_nFlag = 1;
    }
    ~CExoLocString() {}

    void SetString(const CJournalExoString& sText) {
        m_nStrRef = -1;
        m_sText = sText;
    }

    CJournalExoString GetString(unsigned char nGender);
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiRect() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

struct CGuiColor {
    float m_fRed;
    float m_fGreen;
    float m_fBlue;

    CGuiColor(float r, float g, float b) : m_fRed(r), m_fGreen(g), m_fBlue(b) {}
};

struct CGuiTextBox {
    int m_nDummy;
    int GetRequiredHeight(int nMaxWidth);
};

struct CGuiText {
    int m_nDummy;
    void SetColor(const CGuiColor* pColor);
    void SetText(const CJournalExoString& sText);
    void SetStrRef(int nStrRef);
    void SetAlignment(int nAlign);
};

struct CGuiObject {
    unsigned char m_pad04[0x34];
    unsigned int m_nFlags; // 0x38

    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void Create(const CGuiRect* pRect, int nProto);

    void RegisterCallback(int nEvent, void* pTarget, void (*pfnCallback)());
};

struct CGuiJournalLabel : public CGuiObject {
    unsigned char m_pad3C[0x120];
    CGuiTextBox m_textBox; // 0x15c
    unsigned char m_pad160[0x58];
    CGuiText m_text; // 0x1b8
    unsigned char m_pad1BC[0xf8];

    CGuiJournalLabel();
};

struct CGuiObjectArray {
    int m_nCount;
    int m_nAllocated;
    CGuiObject** m_pElements;

    CGuiObjectArray() : m_nCount(0), m_nAllocated(0), m_pElements(0) {}
    ~CGuiObjectArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Clear() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }

    __declspec(noinline) void Add(CGuiObject* const& pItem) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            int nNewAlloc = m_nAllocated ? m_nAllocated * 2 : 1;
            CGuiObject** pNew = new CGuiObject*[nNewAlloc];
            if (m_pElements) {
                for (int i = 0; i < m_nCount; i++) pNew[i] = m_pElements[i];
                delete[] m_pElements;
            }
            m_pElements = pNew;
            m_nAllocated = nNewAlloc;
        }
        m_pElements[m_nCount++] = pItem;
    }

    CGuiObject* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiButton {
    unsigned char m_pad00[0x1b8];
    CJournalExoString m_sText;
};

struct CGuiListBox {
    int m_nDummy;
    CGuiButton* GetSelectedButton();
    void ClearList();
    void SetItems(CGuiObjectArray* pItems, int bA, int bB, int bC, int bD);
};

struct CJournalEntry {
    CExoLocString m_sText; // 0x00
    unsigned char m_pad14[0x45];
    unsigned char m_nFlags; // 0x59
    int IsCompleted() const { return (m_nFlags & 1) != 0; }
};

struct CJournalCategory {
    unsigned char m_pad00[0x16];
    unsigned char m_nFlags; // 0x16
    unsigned char m_pad17;
    int m_nNumEntries; // 0x18

    CJournalEntry* GetEntry(int nIndex);
    int IsHidden();
};

struct CJournalQuest {
    unsigned char m_pad00[0x14];
    CExoLocString m_sTitle; // 0x14
    unsigned char m_pad28[0x2c];
    int m_nNumCategories; // 0x54

    CJournalCategory* GetCategory(int nIndex);
};

struct CJournalData {
    CJournalQuest* FindQuest(const CExoLocString* pTag);
};

extern void OnJournalEntryCallback();

struct CGuiJournal {
    unsigned char m_pad00[0xeac];
    CGuiListBox m_questList; // 0xeac
    unsigned char m_padEB0[0x548];
    CGuiListBox m_entryList; // 0x13f8
    unsigned char m_pad13FC[0x4dc];
    CGuiRect m_templateRect; // 0x18d8
    unsigned char m_pad18E8[0x34];
    int m_nTemplateProto; // 0x191c
    unsigned char m_pad1920[0xd30];
    CJournalData* m_pJournal; // 0x2650
    int m_nCurrentPage; // 0x2654
    int m_nJournalMode; // 0x2658
    unsigned char m_pad265C[0x3e0];
    unsigned char m_nGender; // 0x2a3c
    unsigned char m_pad2A3D[0x13];
    int m_bUpdated; // 0x2a50

    void SetQuestTitle(CJournalExoString sTitle);
    void OnQuestSelected(void* pSender, int nEventType);
};

void CGuiJournal::OnQuestSelected(void* pSender, int nEventType) {
    if (nEventType != 1) {
        return;
    }

    CGuiObjectArray aEntryWidgets;
    CExoLocString sQuestTag;
    CGuiRect rect;
    CGuiObjectArray aDividerWidgets;

    if (!m_pJournal) {
        return;
    }

    CGuiButton* pBtn = m_questList.GetSelectedButton();
    sQuestTag.SetString(pBtn->m_sText);
    CJournalQuest* pQuest = m_pJournal->FindQuest(&sQuestTag);
    if (!pQuest) {
        CJournalExoString sErr;
        sErr.Format("Could not find quest %s.  Bad label on button!", sQuestTag.GetString(m_nGender).CStr());
        CExoDebug* pDbg = g_pExoBase->m_pDebug;
        pDbg->LogError(0x40c, ".\\cguijournal.cpp", sErr.CStr());
        return;
    }

    m_nCurrentPage = 0;
    m_entryList.ClearList();
    rect = m_templateRect;
    int nProto = m_nTemplateProto;
    rect.m_nHeight = 25;
    int nNumCategories = pQuest->m_nNumCategories;
    aEntryWidgets.Clear();

    if (m_nJournalMode != 3) {
        for (int i = 0; i < nNumCategories; i++) {
            CJournalCategory* pCat = pQuest->GetCategory(i);
            if ((pCat->m_nFlags & 2) && pCat->IsHidden() != 1) {
                int nNumEntries = pCat->m_nNumEntries;
                int nFirstCompleted = -1;
                if (!(pCat->m_nFlags & 4)) {
                    for (int j = 0; j < nNumEntries; j++) {
                        if (pCat->GetEntry(j)->IsCompleted()) {
                            nFirstCompleted = j;
                            break;
                        }
                    }
                }
                for (int k = 0; k < nNumEntries; k++) {
                    if (nFirstCompleted >= 0 && nFirstCompleted != k) {
                        continue;
                    }
                    CJournalEntry* pEntry = pCat->GetEntry(k);
                    if (pEntry->IsCompleted()) {
                        continue;
                    }

                    rect.m_nHeight = 25;
                    CGuiJournalLabel* pLabel = new CGuiJournalLabel();
                    pLabel->Create(&rect, nProto);
                    pLabel->m_text.SetText(pEntry->m_sText.GetString(m_nGender));
                    rect.m_nHeight = pLabel->m_textBox.GetRequiredHeight(-1);
                    if (pEntry->IsCompleted()) {
                        CGuiColor blue(0.0f, 0.0f, 1.0f);
                        pLabel->m_text.SetColor(&blue);
                    }
                    pLabel->SetRect(&rect);
                    pLabel->RegisterCallback(0x1d, this, OnJournalEntryCallback);
                    aEntryWidgets.Add(pLabel);

                    if (!(pCat->m_nFlags & 4) && k != nNumEntries - 1) {
                        CGuiJournalLabel* pDivider = new CGuiJournalLabel();
                        pDivider->Create(&rect, nProto);
                        pDivider->m_text.SetStrRef(0x82a);
                        pDivider->m_text.SetAlignment(0x12);
                        rect.m_nHeight = pDivider->m_textBox.GetRequiredHeight(-1);
                        pDivider->SetRect(&rect);
                        pDivider->RegisterCallback(0x1d, this, OnJournalEntryCallback);
                        aDividerWidgets.Add(pDivider);
                        aEntryWidgets.Add(pDivider);
                    }
                }
            }
        }
    }

    SetQuestTitle(pQuest->m_sTitle.GetString(m_nGender));
    m_entryList.SetItems(&aEntryWidgets, 1, 0, 1, 1);

    for (int m = 0; m < aDividerWidgets.m_nCount; m++) {
        CGuiObject* pDiv = aDividerWidgets[m];
        pDiv->m_nFlags = (pDiv->m_nFlags & 0xffffffc7) | 0x4;
    }

    m_bUpdated = 1;
}
