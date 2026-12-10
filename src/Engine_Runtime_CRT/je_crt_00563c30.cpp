// Function: je_crt_00563c30
// Address:  0x00563c30 (2205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:23:38.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563c30
/*
 * Notes:
 * CPanelCharProg::CPanelCharProg(int nParam) (0x00563c30, 2,205 bytes, __thiscall, ret 0x4) constructs the Character Progression GUI panel ("lti_char_prog"), binds its child controls and input callbacks, and dynamically populates the main scrollable list box with the player character's level, progression statistics, and unlocked combat styles.
 * 
 * Class Layout & Key Offsets:
 * - Base CGuiPanel at +0x00 (0xd8 bytes, constructed via 0x0051d150); CPanelCharProg vtable (0x006fe020) installed at +0x00.
 * - m_sFieldD8 (CExoString, 12 bytes) at +0xd8.
 * - m_lblTitle (CGuiLabel, 0x1f0 bytes) at +0xe4; m_lblLegend (CGuiLabel, 0x1f0 bytes) at +0x2d4.
 * - m_lstMain (CGuiListBox, 0x54c bytes) at +0x4c4, containing prototype item rect m_rcProtoItem (CGuiRect, 16 bytes) at +0x9a4 (+0x4e0), m_nProtoParam at +0x9e8 (+0x524), and scroll speed floats m_fScrollA/m_fScrollB at +0x538/+0x53c.
 * - m_btnBack (CGuiButton, 0x2c4 bytes) at +0xa10, with embedded CGuiTextField at +0x28c.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs local CExoArrayList<CGuiControl*> arrItems, zero-initialized CGuiRect rcItem, CExoString sNum, and 16-byte CTlkString sText under SEH states 0..8.
 * 2. Loads the "lti_char_prog" layout via LoadLayout(CResRef) (0x0051b970) and binds "LabelTitle", "LabelLegend", "ListBoxMain", and "ButtonBack" via BindControl (0x0051d3d0, SEH states 9..12).
 * 3. Registers button event handlers on m_btnBack (events 0x05, 0x29 -> OnBack; 0x1d -> OnFocusBack) and panel event handlers (0x06/0x25 -> OnBack; 0x19/0x1a -> OnScrollUp; 0x0d/0x0e -> OnScrollDown; 0x2e -> OnPageUp; 0x2f -> OnPageDown), sets list box padding (side 3 = -4, side 4 = 4 via vtable+0x18), and calls FinalizeLayout (0x0051d390).
 * 4. Copies m_lstMain.m_rcProtoItem and m_nProtoParam, then retrieves the player CCreature via g_pClientExoApp->m_pObjectManager->GetPlayerCreature() (0x00424700). When non-null:
 *    - Level item: allocates a 0x2c4-byte CGuiButton, initializes from prototype rect (vtable+0x6c), formats m_nLevel (+0x1184) into custom token 0, resolves TLK string 0x14b8 with gender=0 and expands player-gender custom tokens via g_pClientExoApp->m_pTlkTable, sets height=22 (0x16), and appends to arrItems.
 *    - Stats loop: iterates pPlayer->m_arrStats (+0x11b4/+0x11bc) with bounds assertions (exobase.h:0x72b), formatting each CStatEntry::m_nValue (+0x04) into token 0 and resolving CStatEntry::m_nNameStrRef (+0x00) into a 22px CGuiButton appended to arrItems.
 *    - Combat styles loop: iterates nRow from -1 to 2DA table 0x2b row count, querying pPlayer->GetStyleByRow(nRow) (0x004eb4f0). Uses strref 0xaf69 for row -1 or column 4 from 2DA 0x2b for >= 0. For each valid style, creates a title CGuiButton (expanded TLK text, height=22) and a description CGuiButton (SetStrRef(pStyle->m_nDescStrRef at +0x78), SetColor(&g_clrDescText at 0x0075b8ac), SetFontSize(0x12), height=22).
 * 5. Sets m_btnBack as default button (0x0051c970), passes arrItems to m_lstMain.SetItems(&arrItems, 1, 0, 0, 1) (0x00523c40), sets m_fScrollB = m_fScrollA = 0.25f, cleans up locals, and returns this.
 * 
 * Codegen Notes:
 * - 16-byte CTlkStringLocal for sText achieves the exact 0x60 stack frame and MSVC size-bucket layout. CExoArrayList<CGuiControl*> produces the call-site upcast temporary for the outlined first Add call (0x004064a0) while inlining the three loop Add calls. Inline wrappers GetTlkTable, Get2DAArray, GetNumElements, and CGuiButton::SetTextStrRef/SetTextColor/SetTextFontSize match all 623/623 instructions with stack_delta=0.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    void Format(const char* szFmt, ...);
};

class CTlkStringLocal : public CExoStringLocal {
public:
    int m_nStrRef;
};

class CResRefLocal {
public:
    int m_nData[4];
    CResRefLocal(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nParam);
};

class CTlkTable {
public:
    int m_nPad00[3];
    unsigned char m_bGender;
    unsigned char m_nPad0D[3];
    int m_nPad10[16];
    int m_nField50;
    int m_nField54;
    int m_nField58;

    void SetCustomToken(int nTokenId, const CExoStringLocal& sValue);
    void GetSimpleString(int nStrRef, CExoStringLocal* pOut, int nArg3, int nArg4);
    void GetSimpleStringNoGender(int nStrRef, CExoStringLocal* pOut, int nArg3, int nArg4) {
        m_bGender = 0;
        GetSimpleString(nStrRef, pOut, nArg3, nArg4);
    }
    unsigned char GetPlayerGender();
    void ExpandCustomTokens(CExoStringLocal* pText);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
    int m_nPad0C;
    CTlkTable* m_pTlkTable;
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayListLocal {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    CExoArrayListLocal() : m_nCount(0), m_nAllocated(0), m_pElements(0) {}
    ~CExoArrayListLocal() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nSize);
    int GetNumElements() const { return m_nCount; }

    void Add(const T& item) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            int nNewSize = (m_nAllocated != 0) ? (m_nAllocated * 2) : 16;
            Allocate(nNewSize);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;

    CGuiRect() { h = 0; w = 0; y = 0; x = 0; }
};

struct CColorFloat {
    float r;
    float g;
    float b;
    float a;
};

extern CColorFloat g_clrDescText;

class CGuiTextField {
public:
    int m_nPad00[14];

    void SetText(const CExoStringLocal& sText);
    void SetStrRef(int nStrRef);
    void SetColor(const CColorFloat* pColor);
    int SetFontSize(int nSize);
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void SetPadding(int nSide, int nVal);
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
    virtual void InitFromProto(const CGuiRect* pRect, int nProtoParam);
};

class CGuiLabel : public CGuiControl {
public:
    int m_nPad04[123];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiPanel;
typedef void (CGuiPanel::*PanelEventCallback)();

class CGuiButton : public CGuiControl {
public:
    int m_nPad04[162];
    CGuiTextField m_textField;

    CGuiButton();
    ~CGuiButton();

    void BindEventHandler(int nEventId, CGuiPanel* pTarget, PanelEventCallback pfnHandler);
    void SetTextStrRef(int nStrRef) { m_textField.SetStrRef(nStrRef); }
    void SetTextColor(const CColorFloat* pColor) { m_textField.SetColor(pColor); }
    void SetTextFontSize(int nSize) { m_textField.SetFontSize(nSize); }
};

class CGuiListBox : public CGuiControl {
public:
    int m_nPad04[311];
    CGuiRect m_rcProtoItem;
    int m_nPad4F0[13];
    int m_nProtoParam;
    int m_nPad528[4];
    float m_fScrollA;
    float m_fScrollB;
    int m_nPad540[3];

    CGuiListBox();
    ~CGuiListBox();

    void SetItems(CExoArrayListLocal<CGuiControl*>* pItems, int a, int b, int c, int d);
};

class CGuiPanel : public CGuiControl {
public:
    int m_nPad04[53];

    CGuiPanel(int nParam);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRefLocal& rResRef);
    void BindControl(CGuiControl* pControl, const CExoStringLocal& sName, int nFlag);
    void BindPanelEvent(int nEventId, CGuiPanel* pTarget, PanelEventCallback pfnHandler);
    void FinalizeLayout();
    void SetDefaultButton(CGuiButton* pButton, int nParam);
};

class C2DAStringTable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetNumRows();
};

class C2DA {
public:
    int m_nPad00[7];
    C2DAStringTable m_strTable;

    int GetIntEntry(int nRow, int nCol, int* pOut);
};

class C2DAArray {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAArray* m_p2DAArray;
    C2DAArray* Get2DAArray() { return m_p2DAArray; }
};

extern CRules* g_pRules;

struct CStatEntry {
    int m_nNameStrRef;
    int m_nValue;
};

struct CStyleEntry {
    int m_nPad00[30];
    int m_nDescStrRef;
};

class CCreature {
public:
    int m_nPad00[1121];
    int m_nLevel;
    int m_nPad1188[11];
    CExoArrayListLocal<CStatEntry*> m_arrStats;

    CStyleEntry* GetStyleByRow(int nRow);
};

class CClientObjectManager {
public:
    CCreature* GetPlayerCreature();
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientObjectManager* m_pObjectManager;
    int m_nPadA4[6];
    CTlkTable* m_pTlkTable;
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CClientExoApp* g_pClientExoApp;

class CPanelCharProg : public CGuiPanel {
public:
    CExoStringLocal m_sFieldD8;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblLegend;
    CGuiListBox m_lstMain;
    CGuiButton m_btnBack;

    CPanelCharProg(int nParam);
    virtual ~CPanelCharProg();

    void OnBack();
    void OnFocusBack();
    void OnScrollUp();
    void OnScrollDown();
    void OnPageUp();
    void OnPageDown();
};

CPanelCharProg::CPanelCharProg(int nParam)
    : CGuiPanel(nParam)
{
    CExoArrayListLocal<CGuiControl*> arrItems;
    CGuiRect rcItem;
    CExoStringLocal sNum;
    CTlkStringLocal sText;

    {
        CResRefLocal resLayout("lti_char_prog");
        LoadLayout(resLayout);
    }

    {
        CExoStringLocal sName("LabelTitle");
        BindControl(&m_lblTitle, sName, 1);
    }
    {
        CExoStringLocal sName("LabelLegend");
        BindControl(&m_lblLegend, sName, 1);
    }
    {
        CExoStringLocal sName("ListBoxMain");
        BindControl(&m_lstMain, sName, 1);
    }
    {
        CExoStringLocal sName("ButtonBack");
        BindControl(&m_btnBack, sName, 1);
    }

    m_btnBack.BindEventHandler(0x05, this, (PanelEventCallback)&CPanelCharProg::OnBack);
    m_btnBack.BindEventHandler(0x29, this, (PanelEventCallback)&CPanelCharProg::OnBack);
    m_btnBack.BindEventHandler(0x1d, this, (PanelEventCallback)&CPanelCharProg::OnFocusBack);

    BindPanelEvent(0x06, this, (PanelEventCallback)&CPanelCharProg::OnBack);
    BindPanelEvent(0x25, this, (PanelEventCallback)&CPanelCharProg::OnBack);
    BindPanelEvent(0x19, this, (PanelEventCallback)&CPanelCharProg::OnScrollUp);
    BindPanelEvent(0x0d, this, (PanelEventCallback)&CPanelCharProg::OnScrollDown);
    BindPanelEvent(0x2e, this, (PanelEventCallback)&CPanelCharProg::OnPageUp);
    BindPanelEvent(0x2f, this, (PanelEventCallback)&CPanelCharProg::OnPageDown);

    m_lstMain.SetPadding(3, -4);
    m_lstMain.SetPadding(4, 4);

    BindPanelEvent(0x0e, this, (PanelEventCallback)&CPanelCharProg::OnScrollDown);
    BindPanelEvent(0x1a, this, (PanelEventCallback)&CPanelCharProg::OnScrollUp);

    FinalizeLayout();

    rcItem = m_lstMain.m_rcProtoItem;
    int nProtoParam = m_lstMain.m_nProtoParam;

    CCreature* pPlayer = g_pClientExoApp->m_pObjectManager->GetPlayerCreature();
    if (pPlayer != 0) {
        CGuiButton* pLevelBtn = new CGuiButton();
        pLevelBtn->InitFromProto(&rcItem, nProtoParam);
        sNum.Format("%d", pPlayer->m_nLevel);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, sNum);
        g_pExoBase->GetTlkTable()->GetSimpleStringNoGender(0x14b8, &sText, 0, 1);
        CTlkTable* pClientTlk = g_pClientExoApp->m_pTlkTable;
        pClientTlk->m_nField50 = 0;
        pClientTlk->m_bGender = pClientTlk->GetPlayerGender();
        pClientTlk->m_nField54 = 1;
        pClientTlk->m_nField58 = 0;
        pClientTlk->ExpandCustomTokens(&sText);
        pLevelBtn->m_textField.SetText(sText);
        rcItem.h = 0x16;
        pLevelBtn->SetRect(&rcItem);
        arrItems.Add(pLevelBtn);

        for (int i = 0; i < pPlayer->m_arrStats.GetNumElements(); i++) {
            CGuiButton* pStatBtn = new CGuiButton();
            pStatBtn->InitFromProto(&rcItem, nProtoParam);
            sNum.Format("%d", pPlayer->m_arrStats[i]->m_nValue);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sNum);
            g_pExoBase->GetTlkTable()->GetSimpleStringNoGender(pPlayer->m_arrStats[i]->m_nNameStrRef, &sText, 0, 1);
            CTlkTable* pTlk = g_pClientExoApp->m_pTlkTable;
            pTlk->m_nField50 = 0;
            pTlk->m_bGender = pTlk->GetPlayerGender();
            pTlk->m_nField54 = 1;
            pTlk->m_nField58 = 0;
            pTlk->ExpandCustomTokens(&sText);
            pStatBtn->m_textField.SetText(sText);
            rcItem.h = 0x16;
            pStatBtn->SetRect(&rcItem);
            arrItems.Add(pStatBtn);
        }

        for (int nRow = -1; nRow < g_pRules->Get2DAArray()->Get2DA(0x2b)->m_strTable.GetNumRows(); nRow++) {
            CStyleEntry* pStyle = pPlayer->GetStyleByRow(nRow);
            if (pStyle != 0) {
                int nStyleStrRef;
                int bOk = 1;
                if (nRow == -1) {
                    nStyleStrRef = 0xaf69;
                } else {
                    int nVal;
                    bOk = g_pRules->Get2DAArray()->Get2DA(0x2b)->GetIntEntry(nRow, 4, &nVal);
                    nStyleStrRef = nVal;
                }

                if (bOk != 0) {
                CGuiButton* pHeaderBtn = new CGuiButton();
                pHeaderBtn->InitFromProto(&rcItem, nProtoParam);
                g_pExoBase->GetTlkTable()->GetSimpleStringNoGender(nStyleStrRef, &sText, 0, 1);
                CTlkTable* pTlk = g_pClientExoApp->m_pTlkTable;
                pTlk->m_nField50 = 0;
                pTlk->m_bGender = pTlk->GetPlayerGender();
                pTlk->m_nField54 = 1;
                pTlk->m_nField58 = 0;
                pTlk->ExpandCustomTokens(&sText);
                sNum = sText;
                pHeaderBtn->m_textField.SetText(sNum);
                rcItem.h = 0x16;
                pHeaderBtn->SetRect(&rcItem);
                arrItems.Add(pHeaderBtn);

                CGuiButton* pDescBtn = new CGuiButton();
                pDescBtn->InitFromProto(&rcItem, nProtoParam);
                pDescBtn->SetTextStrRef(pStyle->m_nDescStrRef);
                pDescBtn->SetTextColor(&g_clrDescText);
                pDescBtn->SetTextFontSize(0x12);
                rcItem.h = 0x16;
                pDescBtn->SetRect(&rcItem);
                arrItems.Add(pDescBtn);
                }
            }
        }
    }

    SetDefaultButton(&m_btnBack, 0);
    CGuiListBox* pList = &m_lstMain;
    pList->SetItems(&arrItems, 1, 0, 0, 1);
    pList->m_fScrollB = 0.25f;
    pList->m_fScrollA = 0.25f;
}
