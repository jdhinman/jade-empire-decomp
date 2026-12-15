// Function: je_crt_00518080
// Address:  0x00518080 (502 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:52:55.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518080
/*
 * Notes:
 * CGuiMessageBox::ShowMessageBox (BioWare Aurora GUI modal message box setup and display method, Engine_Runtime_CRT.cpp).
 * 
 * Role & Parameters:
 * Configures and displays a modal UI message box (__thiscall, 0x38 bytes of stack arguments: nTitleStrRef, nBodyStrRef, pExtraStr, nParam4, bShowCancelButton, 16-byte CResRef resIcon by value, bUseTitleColor, pTitleColor, bUseBodyColor, pBodyColor, bCenterAlign). Stores bShowCancelButton at +0xcec and resets m_nResult (+0xce8) to -1.
 * 
 * Algorithm & Side Effects:
 * 1. Sets m_TitleLabel (+0xc90) text from nTitleStrRef and optionally applies pTitleColor.
 * 2. Resolves localized body text via CTlkTable::GetString(nBodyStrRef, &sBody, 1, 0), first setting CTlkTable::m_nGender (+0x0c) from the active player creature's GetGender() (vtable+0xc4) when g_pApp->m_pObjectArray (+0xa0) and GetPlayerCreature() are non-NULL, else 0.
 * 3. Copies m_ScrollBounds (+0x39c, 16-byte CGuiRect), replaces height with max(1, m_BodyArea.GetTextHeight(-1)) (+0xa44), applies bounds to m_ScrollPanel (+0x8e8, vtable+0x04), and binds it to m_ScrollBox (+0x398).
 * 4. Optionally colors m_BodyLabel (+0xaa0) and m_SecondaryLabel (+0x360), sets alignment (10 centered / 9 default), updates m_CancelButton (+0xd4) visibility bitfield (+0x38 bit 1), sets optional icon if resIcon.IsValid(), focuses m_CancelButton (vtable+0x08), and activates g_GuiDialogManager.
 */

struct Vector3 {
    float x, y, z;
};

struct CColorRGB {
    float r, g, b;
};

struct CResRef {
    char m_resRef[16];
    int IsValid() const;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    int m_nReserved;

    CExoString();
    ~CExoString();
};

class CTlkTable {
public:
    unsigned char m_pad00[0x0c];
    unsigned char m_nGender;
    void GetString(int nStrRef, CExoString* pOut, int bParam3, int bParam4);
};

class CTlkTableManager {
public:
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

class CPlayerCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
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
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual unsigned char GetGender();
};

class CGameObjectArray {
public:
    CPlayerCreature* GetPlayerCreature();
};

class CServerExoApp {
public:
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
};

struct CGuiRect {
    int x;
    int y;
    int width;
    int height;
};

class CGuiControl {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_bFlag0 : 1;
    unsigned int m_bVisible : 1;
};

class CGuiLabel {
public:
    unsigned char m_pad00[0x38];
    void SetColor(const Vector3* pColor);
    void SetText(const CExoString& sText);
    void SetTextByStrRef(int nStrRef);
    void SetAlignment(int nAlign);
    int GetTextHeight(int nMaxWidth);
};

class CGuiPanel {
public:
    virtual void VFunc00();
    virtual void SetBounds(const CGuiRect* pRect);
};

class CGuiScrollBox {
public:
    void SetContent(CGuiPanel* const& pPanel, int a, int b, int c, int d, int e);
};

class CGuiDialogManager {
public:
    void Activate();
};

extern CServerExoApp* g_pApp;
extern CTlkTableManager* g_pTlkTableMgr;
extern CGuiDialogManager g_GuiDialogManager;

class CGuiMessageBox {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(CGuiControl* pControl, int bParam);

    unsigned char m_pad04[0xd0];
    CGuiControl m_CancelButton;         // +0xd4 (size 0x3c -> 0x110)
    unsigned char m_pad110[0x250];
    CGuiLabel m_SecondaryLabel;         // +0x360 (size 0x38 -> 0x398)
    CGuiScrollBox m_ScrollBox;          // +0x398 (size 1 + 3 pad -> 0x39c)
    unsigned char m_pad399[0x03];
    CGuiRect m_ScrollBounds;            // +0x39c (size 0x10 -> 0x3ac)
    unsigned char m_pad3ac[0x53c];
    CGuiPanel m_ScrollPanel;            // +0x8e8 (size 4 -> 0x8ec)
    unsigned char m_pad8ec[0x158];
    CGuiLabel m_BodyArea;               // +0xa44 (size 0x38 -> 0xa7c)
    unsigned char m_padA7C[0x24];
    CGuiLabel m_BodyLabel;              // +0xaa0 (size 0x38 -> 0xad8)
    unsigned char m_padAD8[0x1b8];
    CGuiLabel m_TitleLabel;             // +0xc90 (size 0x38 -> 0xcc8)
    unsigned char m_padCC8[0x20];
    int m_nResult;                      // +0xce8
    int m_bShowCancelButton;            // +0xcec

    void SetIcon(const CResRef* pIcon);

    void ShowMessageBox(int nTitleStrRef, int nBodyStrRef, const CExoString* pExtraStr, int nParam4, int bShowCancelButton, CResRef resIcon, int bUseTitleColor, const Vector3* pTitleColor, int bUseBodyColor, const CColorRGB* pBodyColor, int bCenterAlign);
};

void CGuiMessageBox::ShowMessageBox(int nTitleStrRef, int nBodyStrRef, const CExoString* pExtraStr, int nParam4, int bShowCancelButton, CResRef resIcon, int bUseTitleColor, const Vector3* pTitleColor, int bUseBodyColor, const CColorRGB* pBodyColor, int bCenterAlign) {
    m_bShowCancelButton = bShowCancelButton;
    m_nResult = -1;
    m_TitleLabel.SetTextByStrRef(nTitleStrRef);
    if (bUseTitleColor != 0) {
        m_TitleLabel.SetColor(pTitleColor);
    }

    CExoString sBody;
    if (g_pApp->m_pObjectArray != 0 && g_pApp->m_pObjectArray->GetPlayerCreature() != 0) {
        CPlayerCreature* pPlayer = g_pApp->m_pObjectArray->GetPlayerCreature();
        CTlkTable* pTlk = g_pTlkTableMgr->m_pTlkTable;
        pTlk->m_nGender = pPlayer->GetGender();
        pTlk->GetString(nBodyStrRef, &sBody, 1, 0);
    } else {
        CTlkTable* pTlk = g_pTlkTableMgr->m_pTlkTable;
        pTlk->m_nGender = 0;
        pTlk->GetString(nBodyStrRef, &sBody, 1, 0);
    }

    m_BodyLabel.SetText(sBody);

    CGuiRect rect = m_ScrollBounds;
    int nHeight = m_BodyArea.GetTextHeight(-1);
    if (nHeight == 0) {
        nHeight = 1;
    }
    rect.height = nHeight;
    m_ScrollPanel.SetBounds(&rect);

    CGuiPanel* pScrollPanel = &m_ScrollPanel;
    m_ScrollBox.SetContent(pScrollPanel, 1, 0, 0, 0, 1);

    if (bUseBodyColor != 0) {
        m_BodyLabel.SetColor((const Vector3*)pBodyColor);
        m_SecondaryLabel.SetColor((const Vector3*)pBodyColor);
    }

    if (bCenterAlign != 0) {
        m_BodyLabel.SetAlignment(10);
    } else {
        m_BodyLabel.SetAlignment(9);
    }

    int bShow = m_bShowCancelButton;
    CGuiControl* pCancel = &m_CancelButton;
    pCancel->m_bVisible = bShow;

    if (resIcon.IsValid()) {
        SetIcon(&resIcon);
    }

    SetFocusControl(pCancel, 0);
    g_GuiDialogManager.Activate();
}
