// Function: je_crt_00560540
// Address:  0x00560540 (390 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:52:52.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560540
/*
 * Notes:
 * CGuiDialogPanel::AddDialogueLine(CExoLocString* pLocString, int nSpeakerId, int nGender) resolves a localized dialogue string with speaker-specific TLK tokens, creates a dynamically sized `CGuiLabel` cloned from a prototype control, appends it to the panel's list box, and refreshes layout.
 * 
 * Parameters & Layout:
 * - `this` (ECX/EDI): `CGuiDialogPanel` with `CGuiListBox m_ListBox` at +0xd4 and prototype `CGuiControl* m_pProtoItem` at +0x5f8.
 * - `pLocString` ([esp+0x48]): `CExoLocString*` providing the base localized text via `GetString(nGender)`.
 * - `nSpeakerId` ([esp+0x4c]): Signed object ID resolved via `CServerExoApp::GetGameObjectById(const unsigned int&)`.
 * - `nGender` ([esp+0x50]): Language/gender selector passed to `CExoLocString::GetString`.
 * - `CTlkTable` (`g_pAppManager->GetTlkTable()` at +0xbc): `m_bTokenFlag` at +0x0c, `m_pTokenObject` at +0x50, `m_nTokenParam1` at +0x54, `m_nTokenParam2` at +0x58.
 * - `CGuiLabel` (0x1f0 bytes): `m_rcExtent` at +0x04, `m_TextLayout` at +0x15c, `m_Text` at +0x1b8.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_GuiGlobals.PreparePanel()` and retrieves `sText = pLocString->GetString(nGender)`.
 * 2. Looks up the speaker `CGameObject*`, configures `CTlkTable` token context (`m_pTokenObject`, `m_bTokenFlag = CheckTokenMode()`, zeroing both params), and expands tokens in-place via `ParseStr(&sText)`.
 * 3. Allocates `new CGuiLabel()`, copies prototype properties via vtable +0x6c, assigns `sText`, recomputes height via `m_TextLayout.GetTextHeight(-1)`, updates extent via vtable +0x04, inserts into `m_ListBox`, and calls `UpdateLayout(0)`.
 * 
 * Codegen Notes:
 * Binding `int nSpeakerId` to `const unsigned int&` materializes the temporary in the dead `nGender` slot `[esp+0x50]`, and `GetServerExoApp()`/`GetTlkTable()` align the scratch register phase across all 114 instructions in the 0x2c-byte SEH frame.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocatorId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CExoLocString {
public:
    CExoString GetString(int nGender);
};

struct CGuiGlobals {
    void PreparePanel();
};

extern CGuiGlobals g_GuiGlobals;

struct CGameObject;

class CServerExoApp {
public:
    CGameObject* GetGameObjectById(const unsigned int& nObjectId);
};

class CTlkTable {
public:
    unsigned char m_pad00[0x0c];
    unsigned char m_bTokenFlag;     // +0x0c
    unsigned char m_pad0d[0x43];
    CGameObject* m_pTokenObject;    // +0x50
    int m_nTokenParam1;             // +0x54
    int m_nTokenParam2;             // +0x58

    unsigned char CheckTokenMode();
    void ParseStr(CExoString* pString);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp; // +0xa0
    unsigned char m_padA4[0x18];
    CTlkTable* m_pTlkTable;         // +0xbc

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CAppManager* g_pAppManager;

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextLayout {
public:
    int m_nDummy;
    int GetTextHeight(int nMaxWidth);
};

class CGuiTextField {
public:
    int m_nDummy;
    void SetText(CExoString* pText);
};

class CGuiControl {
public:
    virtual void vfn0();
    virtual void SetExtent(CGuiExtent* pExtent);
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void CopyFrom(CGuiExtent* pExtent, CGuiControl* pSource);

    CGuiExtent m_rcExtent;          // +0x04
};

class CGuiLabel : public CGuiControl {
public:
    CGuiLabel();

    unsigned char m_pad014[0x148];
    CGuiTextLayout m_TextLayout;    // +0x15c
    unsigned char m_pad160[0x58];
    CGuiTextField m_Text;           // +0x1b8
    unsigned char m_pad1bc[0x34];   // total 0x1f0
};

class CGuiListBox {
public:
    void AddItem(CGuiLabel*& pItem, int b1, int b2, int n3, int n4, int b5);
};

class CGuiDialogPanel {
public:
    unsigned char m_pad000[0xd4];
    CGuiListBox m_ListBox;          // +0xd4
    unsigned char m_pad0d8[0x520];
    CGuiControl* m_pProtoItem;      // +0x5f8

    void UpdateLayout(int bForce);
    void AddDialogueLine(CExoLocString* pLocString, int nSpeakerId, int nGender);
};

void CGuiDialogPanel::AddDialogueLine(CExoLocString* pLocString, int nSpeakerId, int nGender) {
    g_GuiGlobals.PreparePanel();

    CExoString sText;
    sText = pLocString->GetString(nGender);

    CGameObject* pSpeaker = g_pAppManager->GetServerExoApp()->GetGameObjectById(nSpeakerId);

    CTlkTable* pTlk = g_pAppManager->GetTlkTable();
    pTlk->m_pTokenObject = pSpeaker;
    pTlk->m_bTokenFlag = pTlk->CheckTokenMode();
    pTlk->m_nTokenParam1 = 0;
    pTlk->m_nTokenParam2 = 0;
    pTlk->ParseStr(&sText);

    CGuiControl* pTemplate = m_pProtoItem;
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->CopyFrom(&pTemplate->m_rcExtent, pTemplate);

    pLabel->m_Text.SetText(&sText);

    CGuiExtent rcExtent = pLabel->m_rcExtent;
    rcExtent.m_nHeight = pLabel->m_TextLayout.GetTextHeight(-1);
    pLabel->SetExtent(&rcExtent);

    m_ListBox.AddItem(pLabel, 1, 1, 0, 0, 1);
    UpdateLayout(0);
}
