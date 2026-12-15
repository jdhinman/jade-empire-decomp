// Function: je_crt_0053f4f0
// Address:  0x0053f4f0 (1318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:36:49.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f4f0
/*
 * Notes:
 * CPanelCharSelect::UpdateStyleDescription(int nPrimaryStyleId, int nSecondaryStyleId) updates the starting fighting-style labels and scrollable description box on the character selection screen (cpanelcharselect.cpp).
 * 
 * Key Offsets:
 * - CPanelCharSelect: m_nPrimaryStyleId (+0x1E30), m_lblPrimaryStyle (+0x1F9C), m_nSecondaryStyleId (+0x2020), m_lblSecondaryStyle (+0x218C), m_lstStyleDesc (+0x23B4; m_nHeight +0x23C4, scrollbar flag bit 0x80 at list+0x515, m_pProtoItem +0x28D8).
 * - g_pAppManager->m_pRules (+0xAC)->m_pStyleTable (+0x0C) holds 0xBC-byte CStyleEntry records (+0x4C data, +0x50 unsigned count) with m_nNameStrRef (+0x04) and m_nDescStrRef (+0x08); m_pTlkTable (+0xBC) resolves strings via GetSimpleString(strRef, 1, 0).
 * 
 * Algorithm:
 * When nPrimaryStyleId >= 0, updates both style name labels and cached IDs. Clears m_lstStyleDesc, allocates a 0x1F0-byte CGuiLabel cloned from m_pProtoItem (vfunc +0x6C), builds the localized CExoString using headers 0x1EB4A/0x1EB4B plus names/descriptions separated by "\n" and "\n\n", recomputes wrapped height (+0x15C), resizes (vfunc +0x04), inserts into the list box, and toggles scrollbar flag 0x80 if height > m_lstStyleDesc.m_nHeight.
 * 
 * Codegen:
 * Inline CStyleEntry::GetNameStrRef()/GetDescStrRef() getters inside CGameRules ternary helpers reproduce the exact double bounds check, /G7 0xBC stride scaling, and 19 SEH unwind states.
 */

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nStringLength;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    CExoString operator+(const CExoString& sOther) const;
};

class CTlkTable {
public:
    CExoString GetSimpleString(int nStrRef, int bUseMale, int bGender);
};

struct CStyleEntry {
    int m_nId;
    int m_nNameStrRef;
    int m_nDescStrRef;
    unsigned char m_pad0C[0xb0];
    int GetNameStrRef() const { return m_nNameStrRef; }
    int GetDescStrRef() const { return m_nDescStrRef; }
};

class CStyleTable {
public:
    unsigned char m_pad00[0x4c];
    CStyleEntry* m_pEntries;
    unsigned int m_nNumEntries;

    CStyleEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nNumEntries) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

class CGameRules {
public:
    unsigned char m_pad00[0x0c];
    CStyleTable* m_pStyleTable;
    int GetStyleNameStrRef(int nStyleId) {
        return m_pStyleTable->GetEntry(nStyleId) ? m_pStyleTable->GetEntry(nStyleId)->GetNameStrRef() : 0;
    }
    int GetStyleDescStrRef(int nStyleId) {
        return m_pStyleTable->GetEntry(nStyleId) ? m_pStyleTable->GetEntry(nStyleId)->GetDescStrRef() : 0;
    }
};

class CAppManager {
public:
    unsigned char m_pad00[0xac];
    CGameRules* m_pRules;
    unsigned char m_padB0[0x0c];
    CTlkTable* m_pTlkTable;
};

extern CAppManager* g_pAppManager;

class CGuiTextRenderer {
public:
    int m_nDummy;
    int ComputeHeight(int nMaxWidth);
};

class CGuiTextField {
public:
    int m_nDummy;
    void SetText(const CExoString& sText);
    void SetTextByStrRef(int nStrRef);
};

class CGuiControl {
public:
    CGuiRect m_rect;

    virtual void VFunc00();
    virtual void SetExtent(CGuiRect* pRect);
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void CopyFrom(CGuiRect* pRect, CGuiControl* pProto);
};

class CGuiLabel : public CGuiControl {
public:
    unsigned char m_pad14[0x148];
    CGuiTextRenderer m_textRenderer;
    unsigned char m_pad160[0x58];
    CGuiTextField m_textField;
    unsigned char m_pad1BC[0x34];

    CGuiLabel();
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x10];
    int m_nHeight;
    unsigned char m_pad14[0x501];
    unsigned char m_nScrollFlags;
    unsigned char m_pad516[0x0e];
    CGuiControl* m_pProtoItem;

    void ClearAllItems();
    void AddItem(CGuiLabel** ppItem, int bArg1, int bArg2, int bArg3, int bArg4, int bArg5);
    void SetShowScrollbar(int bShow) {
        if (bShow) m_nScrollFlags |= 0x80;
        else m_nScrollFlags &= 0x7f;
    }
};

class CPanelCharSelect {
public:
    unsigned char m_pad0000[0x1e30];
    int m_nPrimaryStyleId;
    unsigned char m_pad1E34[0x168];
    CGuiTextField m_lblPrimaryStyle;
    unsigned char m_pad1FA0[0x80];
    int m_nSecondaryStyleId;
    unsigned char m_pad2024[0x168];
    CGuiTextField m_lblSecondaryStyle;
    unsigned char m_pad2190[0x224];
    CGuiListBox m_lstStyleDesc;

    void UpdateStyleDescription(int nPrimaryStyleId, int nSecondaryStyleId);
};

void CPanelCharSelect::UpdateStyleDescription(int nPrimaryStyleId, int nSecondaryStyleId) {
    int nPrimaryNameStrRef;
    int nSecondaryNameStrRef;

    if (nPrimaryStyleId >= 0) {
        nPrimaryNameStrRef = g_pAppManager->m_pRules->GetStyleNameStrRef(nPrimaryStyleId);
        nSecondaryNameStrRef = g_pAppManager->m_pRules->GetStyleNameStrRef(nSecondaryStyleId);

        m_lblPrimaryStyle.SetTextByStrRef(nPrimaryNameStrRef);
        m_nPrimaryStyleId = nPrimaryStyleId;
        m_lblSecondaryStyle.SetTextByStrRef(nSecondaryNameStrRef);
        m_nSecondaryStyleId = nSecondaryStyleId;
    }

    m_lstStyleDesc.ClearAllItems();
    CGuiControl* pProto = m_lstStyleDesc.m_pProtoItem;
    CGuiRect rect = pProto->m_rect;
    CGuiLabel* pItem = new CGuiLabel();
    pItem->CopyFrom(&rect, pProto);

    CExoString sText;
    if (nPrimaryStyleId >= 0) {
        int nPrimaryDescStrRef = g_pAppManager->m_pRules->GetStyleDescStrRef(nPrimaryStyleId);
        int nSecondaryDescStrRef = g_pAppManager->m_pRules->GetStyleDescStrRef(nSecondaryStyleId);

        CTlkTable* pTlk = g_pAppManager->m_pTlkTable;
        sText = pTlk->GetSimpleString(0x1eb4a, 1, 0);
        sText = sText + pTlk->GetSimpleString(nPrimaryNameStrRef, 1, 0) + CExoString("\n");
        sText = sText + pTlk->GetSimpleString(nPrimaryDescStrRef, 1, 0);
        sText = sText + CExoString("\n\n");
        sText = sText + pTlk->GetSimpleString(0x1eb4b, 1, 0);
        sText = sText + pTlk->GetSimpleString(nSecondaryNameStrRef, 1, 0) + CExoString("\n");
        sText = sText + pTlk->GetSimpleString(nSecondaryDescStrRef, 1, 0);
    }

    pItem->m_textField.SetText(sText);
    rect.m_nHeight = pItem->m_textRenderer.ComputeHeight(-1);
    pItem->SetExtent(&rect);
    m_lstStyleDesc.AddItem(&pItem, 1, 1, 0, 0, 1);

    if (rect.m_nHeight > m_lstStyleDesc.m_nHeight) {
        m_lstStyleDesc.SetShowScrollbar(1);
    } else {
        m_lstStyleDesc.SetShowScrollbar(0);
    }
}
