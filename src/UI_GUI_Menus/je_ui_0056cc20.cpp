// Function: je_ui_0056cc20
// Address:  0x0056cc20 (2645 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:03:18.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056cc20
/*
 * Notes:
 * CGuiPanelMiniGames::CGuiPanelMiniGames (0x0056cc20, 2,645 bytes, UI_GUI_Menus.cpp) constructs and initializes Jade Empire's Mini-Games selection menu panel (layout resource "lti_minigames").
 * 
 * Parameters & Key Struct Layout:
 * - Implicit __thiscall CGuiPanelMiniGames* this (esi), CGuiManager* pGuiMgr ([esp+0x78]).
 * - Base class CGuiPanel (+0x0000, size 0xd4), followed by 9 embedded GUI controls:
 *   - +0x00d4: CGuiButton m_ButtonBack (0x2c4 bytes)
 *   - +0x0398: CGuiButton m_ButtonSelect (0x2c4 bytes)
 *   - +0x065c: CGuiLabel m_LabelTitle (0x1f0 bytes)
 *   - +0x084c: CGuiListBox m_ListBoxMiniGames (0x54c bytes; item rect at +0x4e0, proto param at +0x524)
 *   - +0x0d98: CGuiLabel m_LabelDesc (0x1f0 bytes; flags at +0x38, text metrics at +0x15c, text field at +0x1b8)
 *   - +0x0f88: CGuiListBox m_ListDesc (0x54c bytes; rect at +0x04, scrollbar width at +0x244, scroll flag at +0x515)
 *   - +0x14d4: CGuiListBox m_ListScore (0x54c bytes; selected index at +0x51e, top index at +0x520)
 *   - +0x1a20: CGuiLabel m_LabelHeading (0x1f0 bytes)
 *   - +0x1c10: CGuiLabel m_LabelHigh (0x1f0 bytes)
 *   - +0x1e00: CExoArrayList<SMiniGameEntry> m_aMiniGames (20-byte entries: scoreId, nameStrRef, descStrRef, unlockId, extra)
 * 
 * Algorithm & Side Effects:
 * - Loads "lti_minigames", binds panel/button navigation callbacks, ensures background overlay 0x6a exists and tints it (0.0f, 1.0f, 0.05f, 0.5f), binds description/score/header labels, finalizes layout, refreshes module state if dirty, and populates m_aMiniGames via LoadMiniGamesList().
 * - Allocates paired CGuiButton rows (height 25) for each mini-game entry: unlocked games show localized title and high score (or "---" when -1); locked games show StrRef 0xc05d tinted (1.0f, 0.3f, 1.0f, 0.0f) with "---".
 * - Populates m_ListBoxMiniGames and m_ListScore via CAuroraArray<CGuiControl*>, focuses m_ButtonSelect, and when entries exist syncs m_LabelDesc/m_ListDesc height, scrollbar flag, and m_ListScore selection/scroll top index.
 * 
 * Codegen Details:
 * - MSVC 7.1 /O2 /EHsc with 0x68 local frame and 25 SEH states covering base/9 member controls, two CAuroraArray locals, CExoString temporaries, and operator new allocations. CGuiRect zero-initializes fields in reverse order; CResRef temporary overlaps CExoString temporaries and descRect at [esp+0x48].
 */

struct CExoDebug
{
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoBase
{
    int m_pad00[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    CExoString(int nVal);
    ~CExoString();
};

struct CResRef
{
    int m_nData[4];
    CResRef(const char* pStr);
};

struct CGuiRect
{
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiRect()
    {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

template <typename T>
struct CAuroraArray
{
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    CAuroraArray() : m_nNum(0), m_nAlloc(0), m_pElements(0) {}
    ~CAuroraArray()
    {
        if (m_pElements != 0)
        {
            delete[] m_pElements;
        }
    }

    void SetSize(int nSize);

    T& operator[](int nIdx)
    {
        if (nIdx < 0 || nIdx >= m_nNum)
        {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

struct SMiniGameEntry
{
    int m_nScoreId;    // +0x00
    int m_nNameStrRef; // +0x04
    int m_nDescStrRef; // +0x08
    int m_nUnlockId;   // +0x0c
    int m_nExtra;      // +0x10
};

template <typename T>
struct CExoArrayList
{
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;
};

struct CGuiColor
{
    void SetColor(float fR, float fG, float fB, float fA, int nArg4, int nArg5);
};

struct CGuiTextField
{
    void SetText(const CExoString* pText);
    void SetStrRef(unsigned int nStrRef);
    void SetAlignment(unsigned int nAlign);
};

struct CGuiTextMetrics
{
    int ComputeHeight(int nWidth);
};

class CGuiListBox;

class CGuiControl
{
public:
    virtual void VStub00();
    virtual void SetRect(const CGuiRect* pRect); // +0x04
    virtual void VStub02();
    virtual void VStub03();
    virtual CGuiListBox* GetParentList(); // +0x10
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual CGuiControl* GetFocusedChild(); // +0x48
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void CopyPrototype(const CGuiRect* pRect, int nParam); // +0x6c

    CGuiRect m_Rect;         // +0x04
    int m_pad14[5];          // +0x14..+0x28
    CGuiControl* m_pParent;  // +0x28
    int m_pad2c[3];          // +0x2c..+0x38
    unsigned int m_nFlags;   // +0x38
    int m_pad3c[6];          // +0x3c..+0x54
    CGuiColor m_Color;       // +0x54
    int m_pad58[141];        // +0x58..+0x28c
    CGuiTextField m_Text;    // +0x28c
    int m_pad290[2];         // +0x290..+0x298
    unsigned int m_nStrRef;  // +0x298
    int m_pad29c[8];         // +0x29c..+0x2bc
    unsigned int m_nAlign;   // +0x2bc
    int m_pad2c0;            // +0x2c0..+0x2c4

    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    CGuiControl* GetActiveControl();
};

class CGuiButton : public CGuiControl
{
public:
    CGuiButton();
    ~CGuiButton();
};

class CGuiLabel
{
public:
    virtual void VStub00();
    virtual void SetRect(const CGuiRect* pRect); // +0x04

    int m_pad04[13];           // +0x04..+0x38
    unsigned int m_nFlags;     // +0x38
    int m_pad3c[72];           // +0x3c..+0x15c
    CGuiTextMetrics m_Metrics; // +0x15c
    int m_pad160[22];          // +0x160..+0x1b8
    CGuiTextField m_Text;      // +0x1b8
    int m_pad1bc[13];          // +0x1bc..+0x1f0

    CGuiLabel();
    ~CGuiLabel();

    void ClearFlag2() { m_nFlags &= ~2u; }
};

class CGuiListBox
{
public:
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual CGuiListBox* GetParentList(); // +0x10
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual CGuiControl* GetFocusedChild(); // +0x48

    CGuiRect m_Rect;             // +0x04
    int m_pad14[9];              // +0x14..+0x38
    unsigned int m_nFlags;       // +0x38
    int m_pad3c[130];            // +0x3c..+0x244
    int m_nScrollBarWidth;       // +0x244
    int m_pad248[166];           // +0x248..+0x4e0
    CGuiRect m_ItemRect;         // +0x4e0
    int m_pad4f0[9];             // +0x4f0..+0x514
    unsigned char m_bPad514;     // +0x514
    unsigned char m_nScrollMask; // +0x515
    short m_nPad516;             // +0x516
    int m_pad518;                // +0x518
    short m_nPad51c;             // +0x51c
    short m_nSelectedIndex;      // +0x51e
    short m_nTopIndex;           // +0x520
    short m_nPad522;             // +0x522
    int m_nProtoParam;           // +0x524
    int m_pad528[9];             // +0x528..+0x54c

    CGuiListBox();
    ~CGuiListBox();

    void SetSelectionMode(int nMode);
    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void ClearItems();
    void SetItems(CAuroraArray<CGuiControl*>* pItems, int nArg1, int nArg2, int nArg3, int nArg4);
    void SetItemDirect(CGuiControl** ppItems, int nCount, int nArg2, int nArg3, int nArg4, int nArg5);
    void SelectIndex(int nIndex, int nNotify);
    CGuiControl* GetActiveControl();

    void SetListMode4() { m_nFlags = (m_nFlags & 0xffffffc7) | 4; }
    void EnableScroll() { m_nScrollMask |= 0x80; }
    void DisableScroll() { m_nScrollMask &= 0x7f; }
    void SyncScrollAndSelect(short nTop, int nIdx) { m_nTopIndex = nTop; SelectIndex(nIdx, 0); }
};

struct CGuiOverlay
{
    int m_pad00[20];
    int m_nVisible;      // +0x50
    int m_pad54[11];     // +0x54..+0x80
    CGuiColor m_Color;   // +0x80
};

struct CGuiManager
{
    virtual CGuiManager* GetOverlayManager(); // +0x00

    CGuiOverlay* FindOverlay(int nId);
    void CreateOverlay(int nId, int nArg1);
};

struct CGameModule
{
    int m_pad00[72];
    int m_bFlag120; // +0x120
    void RefreshState();
};

struct CProfileManager
{
    int GetHighScore(int nScoreId);
    int IsMiniGameUnlocked(int nUnlockId);
};

struct CClientApp
{
    int m_pad00[40];
    CGameModule* m_pModule;      // +0xa0
    int m_padA4[5];              // +0xa4..+0xb8
    CProfileManager* m_pProfile; // +0xb8

    CProfileManager* GetProfileManager() { return m_pProfile; }
};

extern CClientApp* g_pClientApp;

class CGuiPanel
{
public:
    virtual ~CGuiPanel();
    int m_pad04[52]; // +0x04..+0xd4

    CGuiPanel(CGuiManager* pGuiMgr);
    void LoadPanel(const CResRef& resRef);
    void RegisterEvent(int nEvent, void* pTarget, void* pCallback);
    void BindControl(void* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetDefaultFocus(void* pControl, int nFlag);
};

extern void OnMiniGameBack();
extern void OnMiniGameCancel();
extern void OnMiniGameShow();
extern void OnMiniGameSelect();
extern void OnMiniGameHover();
extern void OnMiniGameUnhover();
extern void OnMiniGameUp();
extern void OnMiniGameDown();
extern void OnMiniGameLeft();
extern void OnMiniGameRight();
extern void OnMiniGameSelectionChanged();

class CGuiPanelMiniGames : public CGuiPanel
{
public:
    CGuiButton m_ButtonBack;                    // +0x00d4
    CGuiButton m_ButtonSelect;                  // +0x0398
    CGuiLabel m_LabelTitle;                     // +0x065c
    CGuiListBox m_ListBoxMiniGames;             // +0x084c
    CGuiLabel m_LabelDesc;                      // +0x0d98
    CGuiListBox m_ListDesc;                     // +0x0f88
    CGuiListBox m_ListScore;                    // +0x14d4
    CGuiLabel m_LabelHeading;                   // +0x1a20
    CGuiLabel m_LabelHigh;                      // +0x1c10
    CExoArrayList<SMiniGameEntry> m_aMiniGames; // +0x1e00

    CGuiPanelMiniGames(CGuiManager* pGuiMgr);
    void LoadMiniGamesList();
};

CGuiPanelMiniGames::CGuiPanelMiniGames(CGuiManager* pGuiMgr)
    : CGuiPanel(pGuiMgr)
{
    CGuiRect rectGame;
    CGuiRect rectScore;
    CAuroraArray<CGuiControl*> aGameItems;
    CAuroraArray<CGuiControl*> aScoreItems;

    LoadPanel("lti_minigames");

    RegisterEvent(6, this, (void*)&OnMiniGameBack);
    RegisterEvent(7, this, (void*)&OnMiniGameBack);
    RegisterEvent(0x25, this, (void*)&OnMiniGameBack);
    RegisterEvent(0x1a, this, (void*)&OnMiniGameCancel);
    RegisterEvent(0xe, this, (void*)&OnMiniGameShow);

    BindControl(&m_LabelTitle, "LabelTitle", 1);
    BindControl(&m_ListBoxMiniGames, "ListBoxMiniGames", 1);
    m_ListBoxMiniGames.SetSelectionMode(1);
    BindControl(&m_ButtonBack, "ButtonBack", 1);
    BindControl(&m_ButtonSelect, "ButtonSelect", 1);

    m_ButtonBack.RegisterEvent(5, this, (void*)&OnMiniGameBack);
    m_ButtonBack.RegisterEvent(0x29, this, (void*)&OnMiniGameBack);
    m_ButtonBack.RegisterEvent(0x1d, this, (void*)&OnMiniGameHover);
    m_ButtonBack.RegisterEvent(0x1e, this, (void*)&OnMiniGameUnhover);

    m_ButtonSelect.RegisterEvent(5, this, (void*)&OnMiniGameSelect);
    m_ButtonSelect.RegisterEvent(0x29, this, (void*)&OnMiniGameSelect);
    m_ButtonSelect.RegisterEvent(0x1d, this, (void*)&OnMiniGameHover);
    m_ButtonSelect.RegisterEvent(0x1e, this, (void*)&OnMiniGameUnhover);

    RegisterEvent(0x19, this, (void*)&OnMiniGameUp);
    RegisterEvent(0xd, this, (void*)&OnMiniGameDown);
    RegisterEvent(0x2e, this, (void*)&OnMiniGameLeft);
    RegisterEvent(0x2f, this, (void*)&OnMiniGameRight);

    CGuiManager* pMgr1 = pGuiMgr->GetOverlayManager();
    if (pMgr1->FindOverlay(0x6a) == 0)
    {
        pGuiMgr->CreateOverlay(0x6a, 0);
        pGuiMgr->FindOverlay(0x6a)->m_nVisible = 0;
    }
    CGuiManager* pMgr2 = pGuiMgr->GetOverlayManager();
    CGuiOverlay* pOverlay = pMgr2->FindOverlay(0x6a);
    pOverlay->m_Color.SetColor(0.0f, 1.0f, 0.05f, 0.5f, 0, 1);

    BindControl(&m_LabelDesc, "OptionsDescLabel", 1);
    BindControl(&m_ListDesc, "ListDesc", 1);
    BindControl(&m_ListScore, "ListScore", 1);
    BindControl(&m_LabelHeading, "LabelHeading", 1);
    BindControl(&m_LabelHigh, "LabelHigh", 1);

    FinalizeLayout();
    m_LabelDesc.ClearFlag2();

    m_ListBoxMiniGames.RegisterEvent(0x19, this, (void*)&OnMiniGameSelectionChanged);
    m_ListBoxMiniGames.RegisterEvent(0xd, this, (void*)&OnMiniGameSelectionChanged);

    if (g_pClientApp->m_pModule->m_bFlag120 != 0)
    {
        g_pClientApp->m_pModule->RefreshState();
    }

    LoadMiniGamesList();

    rectGame = m_ListBoxMiniGames.m_ItemRect;
    rectScore = m_ListScore.m_ItemRect;
    int nGameProto = m_ListBoxMiniGames.m_nProtoParam;
    int nScoreProto = m_ListScore.m_nProtoParam;

    aGameItems.SetSize(m_aMiniGames.m_nNum);
    aScoreItems.SetSize(m_aMiniGames.m_nNum);

    CExoString sDash("---");

    for (int i = 0; i < m_aMiniGames.m_nNum; ++i)
    {
        CGuiButton* pGameBtn = new CGuiButton();
        CGuiButton* pScoreBtn = new CGuiButton();
        pGameBtn->CopyPrototype(&rectGame, nGameProto);
        pScoreBtn->CopyPrototype(&rectScore, nScoreProto);

        if (g_pClientApp->GetProfileManager()->IsMiniGameUnlocked(m_aMiniGames.m_pElement[i].m_nUnlockId))
        {
            pGameBtn->m_Text.SetStrRef(m_aMiniGames.m_pElement[i].m_nNameStrRef);
            int nScore = g_pClientApp->GetProfileManager()->GetHighScore(m_aMiniGames.m_pElement[i].m_nScoreId);
            if (nScore != -1)
            {
                CExoString sScore(nScore);
                pScoreBtn->m_Text.SetText(&sScore);
            }
            else
            {
                pScoreBtn->m_Text.SetText(&sDash);
            }
        }
        else
        {
            pGameBtn->m_Text.SetStrRef(0xc05d);
            pGameBtn->m_Color.SetColor(1.0f, 0.3f, 1.0f, 0.0f, 0, 1);
            pScoreBtn->m_Text.SetText(&sDash);
        }

        rectGame.m_nHeight = 25;
        pGameBtn->SetRect(&rectGame);
        rectScore.m_nHeight = 25;
        pScoreBtn->SetRect(&rectScore);

        pGameBtn->RegisterEvent(5, this, (void*)&OnMiniGameSelect);
        pGameBtn->RegisterEvent(9, this, (void*)&OnMiniGameSelect);
        pGameBtn->RegisterEvent(0x2a, this, (void*)&OnMiniGameSelect);
        pGameBtn->RegisterEvent(0x1d, this, (void*)&OnMiniGameSelectionChanged);

        pGameBtn->m_Text.SetAlignment((pGameBtn->m_nAlign & 7) | 0x10);
        unsigned int nScoreAlign = pScoreBtn->m_nAlign;
        pScoreBtn->m_Text.SetAlignment((nScoreAlign & 7) | 0x10);

        aGameItems[i] = pGameBtn;
        aScoreItems[i] = pScoreBtn;
    }

    m_ListBoxMiniGames.SetItems(&aGameItems, 1, 0, 0, 1);
    m_ListBoxMiniGames.SelectIndex(0, 0);
    SetDefaultFocus(&m_ButtonSelect, 0);

    m_ListScore.SetItems(&aScoreItems, 1, 0, 0, 1);
    m_ListScore.SelectIndex(-1, 0);
    m_ListScore.SetListMode4();

    if (m_aMiniGames.m_nNum > 0)
    {
        m_ListBoxMiniGames.GetFocusedChild();
        CGuiListBox* pList = m_ListBoxMiniGames.GetParentList();
        CGuiControl* pSelBtn;
        if (pList != 0)
        {
            pSelBtn = pList->GetActiveControl()->GetFocusedChild();
        }
        else
        {
            pSelBtn = m_ListBoxMiniGames.GetFocusedChild();
            pList = pSelBtn->m_pParent->GetParentList();
        }

        int nSelIdx = pList->m_nSelectedIndex;
        if (nSelIdx >= 0 && nSelIdx < m_aMiniGames.m_nNum && nSelIdx != m_ListScore.m_nSelectedIndex)
        {
            if (pSelBtn->m_nStrRef != 0xc05d)
            {
                m_LabelDesc.m_Text.SetStrRef(m_aMiniGames.m_pElement[nSelIdx].m_nDescStrRef);
            }
            else
            {
                m_LabelDesc.m_Text.SetStrRef(0x1ba20);
            }

            m_ListDesc.ClearItems();
            CGuiRect descRect = m_ListDesc.m_Rect;
            descRect.m_nWidth -= m_ListDesc.m_nScrollBarWidth;
            m_LabelDesc.SetRect(&descRect);

            int nHeight = m_LabelDesc.m_Metrics.ComputeHeight(-1);
            if (nHeight == 0)
            {
                nHeight = 1;
            }
            descRect.m_nHeight = nHeight;
            m_LabelDesc.SetRect(&descRect);

            CGuiControl* pDescCtrl = (CGuiControl*)&m_LabelDesc;
            m_ListDesc.SetItemDirect(&pDescCtrl, 1, 0, 0, 0, 1);
            if (nHeight > m_ListDesc.m_Rect.m_nHeight)
            {
                m_ListDesc.EnableScroll();
            }
            else
            {
                m_ListDesc.DisableScroll();
            }

            m_ListScore.SyncScrollAndSelect(pList->m_nTopIndex, nSelIdx);
        }
    }
}
