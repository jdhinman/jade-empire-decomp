// Function: je_crt_005425c0
// Address:  0x005425c0 (2594 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:24:48.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005425c0
/*
 * Notes:
 * Role & Subsystem:
 * Constructor CGuiFloatStylePanel::CGuiFloatStylePanel(CGuiPanel* pParent) builds the floating HUD combat-style quick-select bar (layout resource "lti_floatstyle") in Jade Empire's Aurora GUI subsystem. It manages the directional cross indicators, active style title, flash overlay, explore-mode hint, and the ten dynamically cloned quick-style icon and hotkey labels.
 * 
 * Parameters & Key Struct Layout:
 * - pParent (thiscall arg 1): Parent CGuiPanel container passed to CGuiPanel::CGuiPanel.
 * - Member controls constructed sequentially (EH states 0x00..0x0e): m_lblStyleName (+0x00d4), m_lblFlash (+0x02c4), dynamic label arrays m_aIcons (+0x04b4) and m_aHotKeys (+0x04c0), directional cross labels m_lblCross..m_lblCrossDown (+0x04cc..+0x0c8c), cardinal labels m_lblLeft..m_lblDown (+0x0e7c..+0x144c), and m_lblExploreDir (+0x163c).
 * - Scalar state (+0x182c..+0x1844): m_nPanelState=0, m_nSelectedSlot=-1, m_nAnimTimer=0, m_nFadeState=0, m_nHoverSlot=0, m_nPrevSlot=-1, m_nPendingSlot=-1, followed by SGuiRect m_aSlotRects[10] (+0x184c..+0x18eb) and float m_fAlphaScale (+0x18ec) = 1.0f.
 * 
 * Algorithm & Side Effects:
 * 1. Clears modal state, checks g_pExoBase->GetConfig()->m_nInputMode == 1 (gamepad vs keyboard HUD mode), loads "lti_floatstyle", binds all 12 static CGuiLabel controls, hides the 5 cross labels (flag bit 0x2 cleared), and registers 4 directional input callbacks (events 0x19, 0x0d, 0x12, 0x16).
 * 2. Allocates 10 CGuiLabel entries each in m_aIcons and m_aHotKeys, binds two stack template labels ("LabelIcon" and "LabelHotKey"), and clones their bounds, image properties, and text properties across slots 0..9 spaced horizontally by 30 pixels (hotkey text "(i + 1) % 10" for keys 1..9, 0), registering each via AddDynamicControl.
 * 3. Calls FinalizeControls, re-hides the cross labels, focuses m_lblStyleName, starts a 1.0f->0.0f fade animation on m_lblFlash, and refreshes style slots.
 * 4. Queries the player object's m_nActiveStyleId (+0x838) against m_aQuickStyles[0..9] (+0x810..+0x837). On a match, calls SelectStyleSlot(i, 0). Otherwise shows the explore indicator, sets highlighted slot -2, and if no menu is active while the player is in combat mode (+0x588), notifies the owner panel (event 6) when slot 0 is empty (-1) or invokes virtual slot +0x74 (OnSelectDefaultStyle(0, 0)). Finally updates explore visibility from the cached input-mode flag.
 * 
 * Compiler Codegen Notes:
 * - Stack-allocated CGuiLabel templates contain an embedded char buffer inside CGuiControlBase, triggering /GS stack cookie placement at [ebp-0x10] and exact -0x200 / -0x3f0 / -0x480 / -0x4b4 slot layout (sub esp, 0x4a8).
 * - Default SGuiRect() constructor unrolls the 10-element m_aSlotRects initialization identically; CGuiLabel's compiler-synthesized destructor inlines member teardown across EH states 0x21..0x24; inline getters GetConfig() and GetGuiManager() preserve scratch-register coloring, and base inline wrapper CGuiPanel::InvokeDefaultStyle preserves virtual dispatch through [esi]+0x74.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();
};

class CResRef {
public:
    char m_szName[16];
    CResRef(const char* szName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoPlatformConfig {
public:
    int m_nHeaderPad[19];
    int m_nInputMode; // +0x4c
};

struct CExoBase {
    int m_nHeaderPad[2];
    CExoDebug* m_pDebug;           // +0x08
    int m_nReserved;
    CExoPlatformConfig* m_pConfig; // +0x10
    CExoPlatformConfig* GetConfig() { return m_pConfig; }
};

extern CExoBase* g_pExoBase;

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    SGuiRect() : m_nLeft(0), m_nTop(0), m_nWidth(0), m_nHeight(0) {}
};

struct SGuiColorAnim {
    int m_nHeaderPad[4];
    void StartFade(float fStart, float fEnd, float fDur, float fDelay, int bLoop, int bFlag);
};

class CGuiImageProps {
public:
    int m_nData[22]; // 0x58 bytes

    CGuiImageProps(const CGuiImageProps& other);
    CGuiImageProps& operator=(const CGuiImageProps& other);
};

class CGuiTextProps {
public:
    CExoString m_sText; // +0x00..+0x0b
    int m_nData[11];    // +0x0c..+0x37 (total 0x38 bytes)

    CGuiTextProps(const CGuiTextProps& other);
    CGuiTextProps& operator=(const CGuiTextProps& other);
    void SetText(const CExoString& sText);
};

class CGuiControlBase {
public:
    virtual void DestroyControl();
    virtual void SetControlRect();
    virtual void GetControlRect();
    virtual void UpdateControl();
    virtual void RenderControl();
    virtual void OnGainFocus();
    virtual void OnLoseFocus();
    virtual void OnMouseEnter();
    virtual void OnMouseLeave();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void SetColor();
    virtual void GetColor();
    virtual void SetEnabled();
    virtual void IsEnabled();
    virtual void SetVisibleVirtual();
    virtual void IsVisible();
    virtual void SetModalVirtual();
    virtual void IsModal();
    virtual void HandleInput();
    virtual void ResetControl();
    virtual void RefreshLayout();
    virtual void ClearResources();
    virtual void SerializeControl();
    virtual void InitFromProps(const SGuiRect* pRect, const CGuiTextProps* pText, const CGuiImageProps* pImg); // +0x70

    SGuiRect m_rcBounds;      // +0x04..+0x13
    int m_nStylePad[9];          // +0x14..+0x37
    unsigned int m_nFlags;    // +0x38
    int m_nControlPad[6];          // +0x3c..+0x53
    SGuiColorAnim m_colorAnim;// +0x54..+0x63
    char m_szNameBuf[16];     // +0x64..+0x73
    int m_nControlTail[9];          // +0x74..+0x97 (total 0x98 bytes)

    ~CGuiControlBase();
};

class CGuiFillSub {
public:
    int m_nHeaderPad[22];        // +0x00..+0x57 (control +0x98..+0xef)
    CGuiImageProps m_img;    // +0x58..+0xaf (control +0xf0..+0x147)
    int m_nFillTail[5];         // +0xb0..+0xc3 (total 0xc4 bytes -> control +0x15c)

    ~CGuiFillSub();
};

class CGuiTextSub {
public:
    int m_nHeaderPad[23];        // +0x00..+0x5b (control +0x15c..+0x1b7)
    CGuiTextProps m_text;    // +0x5c..+0x93 (control +0x1b8..+0x1ef, total 0x94 bytes)

    ~CGuiTextSub();
};

class CGuiLabel : public CGuiControlBase {
public:
    CGuiFillSub m_fill;      // +0x98..+0x15b
    CGuiTextSub m_textSub;   // +0x15c..+0x1ef (total 0x1f0 bytes)

    CGuiLabel();
    void SetVisible(int bVis) {
        if (bVis) m_nFlags |= 0x2u;
        else m_nFlags &= ~0x2u;
    }
};

template <typename T>
class CGuiControlArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    CGuiControlArray() : m_nNum(0), m_nAllocated(0), m_pElements(0) {}
    ~CGuiControlArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nCount);

    T& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

class CPlayerObject {
public:
    int m_nHeaderPad[354];
    int m_bInCombatMode;       // +0x588
    int m_nCombatPad[161];
    int m_aQuickStyles[10];    // +0x810..+0x837
    int m_nActiveStyleId;      // +0x838
};

class CServerExoApp {
public:
    CPlayerObject* GetPlayer();
};

class CGuiManager {
public:
    int m_nHeaderPad[30];
    int m_bMenuActive; // +0x78
};

struct CClientExoAppInternal {
    int m_nHeaderPad[40];
    CServerExoApp* m_pServerApp; // +0xa0
    int m_nClientPad[4];
    CGuiManager* m_pGuiManager;  // +0xb4
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CClientExoAppInternal* g_pClientApp;

class CGuiPanelParent {
public:
    void NotifyEvent(int nEventId);
};

class CGuiPanel {
public:
    virtual void DestroyControl();
    virtual void SetControlRect();
    virtual void GetControlRect();
    virtual void UpdateControl();
    virtual void RenderControl();
    virtual void OnGainFocus();
    virtual void OnLoseFocus();
    virtual void OnMouseEnter();
    virtual void OnMouseLeave();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void SetColor();
    virtual void GetColor();
    virtual void SetEnabled();
    virtual void IsEnabled();
    virtual void SetVisibleVirtual();
    virtual void IsVisible();
    virtual void SetModalVirtual();
    virtual void IsModal();
    virtual void HandleInput();
    virtual void ResetControl();
    virtual void RefreshLayout();
    virtual void ClearResources();
    virtual void SerializeControl();
    virtual void OnControlAction();
    virtual void OnSelectDefaultStyle(int nArg1, int nArg2); // +0x74
    void InvokeDefaultStyle(int a, int b) { OnSelectDefaultStyle(a, b); }

    int m_nPanelHeader[9];             // +0x04..+0x27
    CGuiPanelParent* m_pOwner;   // +0x28
    int m_nPanelBody[42];            // +0x2c..+0xd3 (total 0xd4 bytes)

    CGuiPanel(CGuiPanel* pParent);
    ~CGuiPanel();
    void SetModal(int bModal);
    void LoadFromResRef(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int bFlag);
    void AddDynamicControl(void* pControl);
    void RegisterEvent(int nEventId, void* pTarget, void* pCallback);
    void FinalizeControls();
    void SetControlFocus(void* pControl, int bFlag);
};

extern "C" {
    void OnFloatStyleNavRight();
    void OnFloatStyleNavLeft();
    void OnFloatStyleNavUp();
    void OnFloatStyleNavDown();
}

class CGuiFloatStylePanel : public CGuiPanel {
public:
    virtual void OnSelectDefaultStyle(int nArg1, int nArg2);

    CGuiLabel m_lblStyleName;             // +0x00d4
    CGuiLabel m_lblFlash;                 // +0x02c4
    CGuiControlArray<CGuiLabel> m_aIcons; // +0x04b4
    CGuiControlArray<CGuiLabel> m_aHotKeys;// +0x04c0
    CGuiLabel m_lblCross;                 // +0x04cc
    CGuiLabel m_lblCrossLeft;             // +0x06bc
    CGuiLabel m_lblCrossRight;            // +0x08ac
    CGuiLabel m_lblCrossUp;               // +0x0a9c
    CGuiLabel m_lblCrossDown;             // +0x0c8c
    CGuiLabel m_lblLeft;                  // +0x0e7c
    CGuiLabel m_lblRight;                 // +0x106c
    CGuiLabel m_lblUp;                    // +0x125c
    CGuiLabel m_lblDown;                  // +0x144c
    CGuiLabel m_lblExploreDir;            // +0x163c
    int m_nPanelState;                     // +0x182c
    int m_nSelectedSlot;                  // +0x1830
    int m_nAnimTimer;                     // +0x1834
    int m_nFadeState;                     // +0x1838
    int m_nHoverSlot;                     // +0x183c
    int m_nPrevSlot;                      // +0x1840
    int m_nPendingSlot;                   // +0x1844
    int m_nSlotPad;                       // +0x1848
    SGuiRect m_aSlotRects[10];            // +0x184c..+0x18eb
    float m_fAlphaScale;                  // +0x18ec

    void UpdateStyleSlots(int bForce);
    void SetExploreVisible(int bVisible);
    void SetHighlightedSlot(int nSlot);
    void SelectStyleSlot(int nSlot, int bAnimate);

    CGuiFloatStylePanel(CGuiPanel* pParent);
};

CGuiFloatStylePanel::CGuiFloatStylePanel(CGuiPanel* pParent)
    : CGuiPanel(pParent)
    , m_nPanelState(0)
    , m_nSelectedSlot(-1)
    , m_nAnimTimer(0)
    , m_nFadeState(0)
    , m_nHoverSlot(0)
    , m_nPrevSlot(-1)
    , m_nPendingSlot(-1)
{
    m_fAlphaScale = 1.0f;
    SetModal(0);

    int bGamepadMode = (g_pExoBase->GetConfig()->m_nInputMode == 1);
    LoadFromResRef("lti_floatstyle");

    BindControl(&m_lblCross, "LabelCross", 1);
    BindControl(&m_lblCrossLeft, "LabelCrossLeft", 1);
    BindControl(&m_lblCrossRight, "LabelCrossRight", 1);
    BindControl(&m_lblCrossUp, "LabelCrossUp", 1);
    BindControl(&m_lblCrossDown, "LabelCrossDown", 1);
    BindControl(&m_lblStyleName, "LabelStyleName", 1);
    BindControl(&m_lblLeft, "LabelLeft", 1);
    BindControl(&m_lblRight, "LabelRight", 1);
    BindControl(&m_lblUp, "LabelUp", 1);
    BindControl(&m_lblDown, "LabelDown", 1);
    BindControl(&m_lblFlash, "LabelFlash", 1);
    BindControl(&m_lblExploreDir, "lExploreDir", 1);

    m_lblCrossLeft.SetVisible(0);
    m_lblCrossRight.SetVisible(0);
    m_lblCrossUp.SetVisible(0);
    m_lblCrossDown.SetVisible(0);
    m_lblCross.SetVisible(0);

    RegisterEvent(0x19, this, (void*)OnFloatStyleNavRight);
    RegisterEvent(0xd, this, (void*)OnFloatStyleNavLeft);
    RegisterEvent(0x12, this, (void*)OnFloatStyleNavUp);
    RegisterEvent(0x16, this, (void*)OnFloatStyleNavDown);

    m_aIcons.Allocate(10);
    m_aIcons.m_nNum = 10;
    m_aHotKeys.Allocate(10);
    m_aHotKeys.m_nNum = 10;

    CGuiLabel lblIcon;
    CGuiLabel lblHotKey;
    BindControl(&lblIcon, "LabelIcon", 0);
    BindControl(&lblHotKey, "LabelHotKey", 0);

    for (int i = 0; i < 10; i++) {
        SGuiRect rcIcon = lblIcon.m_rcBounds;
        CGuiImageProps imgProps(lblIcon.m_fill.m_img);
        CGuiTextProps txtProps(lblIcon.m_textSub.m_text);
        rcIcon.m_nLeft += i * 30;
        m_aIcons[i].InitFromProps(&rcIcon, &txtProps, &imgProps);
        AddDynamicControl(&m_aIcons[i]);

        rcIcon = lblHotKey.m_rcBounds;
        imgProps = lblHotKey.m_fill.m_img;
        txtProps = lblHotKey.m_textSub.m_text;
        rcIcon.m_nLeft += i * 30;
        txtProps.SetText(CExoString((i + 1) % 10));
        m_aHotKeys[i].InitFromProps(&rcIcon, &txtProps, &imgProps);
        AddDynamicControl(&m_aHotKeys[i]);
    }

    FinalizeControls();

    m_lblCrossLeft.SetVisible(0);
    m_lblCrossRight.SetVisible(0);
    m_lblCrossUp.SetVisible(0);
    m_lblCrossDown.SetVisible(0);
    m_lblCross.SetVisible(0);

    SetControlFocus(&m_lblStyleName, 0);
    m_lblFlash.m_colorAnim.StartFade(1.0f, 0.0f, 1.0f, 0.0f, 0, 1);
    UpdateStyleSlots(1);

    CPlayerObject* pPlayer = g_pClientApp->m_pServerApp->GetPlayer();
    if (pPlayer) {
        int nActiveStyle = pPlayer->m_nActiveStyleId;
        for (int i = 0; i < 10; i++) {
            if (pPlayer->m_aQuickStyles[i] == nActiveStyle) {
                SelectStyleSlot(i, 0);
                goto done_init;
            }
        }
    }

    SetExploreVisible(1);
    SetHighlightedSlot(-2);

    if (!g_pClientApp->GetGuiManager()->m_bMenuActive) {
        CPlayerObject* pCurPlayer = g_pClientApp->m_pServerApp->GetPlayer();
        if (pCurPlayer && pCurPlayer->m_bInCombatMode) {
            if (pCurPlayer->m_aQuickStyles[0] == -1) {
                m_pOwner->NotifyEvent(6);
            } else {
                InvokeDefaultStyle(0, 0);
            }
        }
    }

done_init:
    SetExploreVisible(bGamepadMode);
}
