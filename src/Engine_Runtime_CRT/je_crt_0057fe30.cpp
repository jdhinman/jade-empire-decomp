// Function: je_crt_0057fe30
// Address:  0x0057fe30 (728 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:55:03.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fe30
/*
 * Notes:
 * CGuiRewardsPanel::CGuiRewardsPanel(CGuiManager* pManager) constructs and initializes the Jade Empire UI panel that displays newly acquired and removed rewards, items, or status updates to the player.
 * 
 * Parameters and Object Layout:
 * - `this` (`CGuiRewardsPanel*`, `ecx`): Inherits from `CGuiPanel` (0xD4 bytes) and sets its vtable before constructing ten member subobjects with full C++ EH unwind states (0..10):
 *   - `+0x00D4` (`CGuiListBox m_lbText`, 0x54C B): Primary scrollable reward description list box (`ListBoxText`).
 *   - `+0x0620` (`CGuiListBox m_lbRemoved`, 0x54C B): Secondary list box for removed items/entries (`LBRemoved`).
 *   - `+0x0B6C` (`CGuiButton m_btnDone`, 0x2C4 B): Confirmation/dismiss button (`ButtonDone`), containing `CGuiText* m_pText` at `+0x288` (`0xDF4`) and `CExoString m_sLabel` at `+0x28C` (`0xDF8`).
 *   - `+0x0E30` (`CGuiLabel m_lblPlaceholder`, 0x1F0 B): Auxiliary label whose visibility flag (`m_nFlags` bit 1 at `+0x38` / `0xE68`) is cleared on startup.
 *   - `+0x1020` (`CGuiLabel m_lblHeader`, 0x1F0 B): Header title label (`lHeader`).
 *   - `+0x1210` (`CGuiLabel m_lblRemoved`, 0x1F0 B): Removed-section heading label (`lRemoved`).
 *   - `+0x1400` and `+0x140C` (`CExoArrayList<int32_t>` x2, 0x0C B each): Zero-initialized dynamic lists tracking added and removed reward entries.
 *   - `+0x1418` (`CExoString m_sTitle`, 0x0C B) and `+0x1424` (`CGuiSubObject`, 0x10 B): Title string and helper subobject.
 * - `pManager` (`CGuiManager*`, `[esp+4]`): Forwarded to `CGuiPanel::CGuiPanel`.
 * 
 * Algorithm and Side Effects:
 * 1. Loads the `"rewards"` GUI resource definition via `LoadPanel(CResRef("rewards"))`.
 * 2. Binds all five named widgets (`ListBoxText`, `ButtonDone`, `lHeader`, `LBRemoved`, `lRemoved`) with required flag `1`.
 * 3. Copies `m_btnDone.m_sLabel` into a local `CExoString`, configures `g_pClientExoApp->m_pStringParser` (`m_nMode = 0`, `m_bUseDefault = GetDefaultFlag()`, `m_nFlag54 = 1`, `m_nFlag58 = 0`), runs `ParseString` to expand tokens/button prompts, and pushes the formatted C-string to `m_btnDone.m_pText->SetText`.
 * 4. Hides `m_lblPlaceholder` (`m_nFlags &= ~0x2`), sets render/layout flags `(m_nFlags & ~0x38) | 0x4` on `m_lbText` and `m_btnDone`, registers `CGuiRewardsPanel::OnControlEvent` for event IDs `0` and `5`, refreshes layout (`UpdateLayout`), and gives initial focus to `m_lbText`.
 * 
 * Compiler and Codegen Details:
 * - Under MSVC 7.1 `/O2 /EHsc /GS`, `CResRef` uses 4x32-bit storage (`uint32_t[4]`) rather than `char[16]` to avoid triggering a `/GS` stack cookie (preserving the exact `0x20`-byte stack frame).
 * - Scoped `CResRef` and `CExoString` locals share the `[esp+0x20]` stack slot across sequential `LoadPanel`/`BindControl` calls with EH states `0x0B..0x0F`, while caching `CGuiText* pText` reproduces the `[esp+0x40]` spill across `CStr()`.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    CExoString(const CExoString& sOther);
    ~CExoString();

    const char* CStr() const;
};

class CResRef {
public:
    uint32_t m_nData[4];

    CResRef(const char* szName);
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CExoArrayList() {
        m_pElements = 0;
        m_nCount = 0;
        m_nAllocated = 0;
    }

    ~CExoArrayList();
};

class CGuiText {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void SetText(const char* szText);
};

class CGuiControl {
public:
    uint8_t m_pad00[0x38];
    uint32_t m_nFlags;
    void ClearVisible() { m_nFlags &= ~0x2u; }
    void SetRenderMode() { m_nFlags &= ~0x38u; m_nFlags |= 0x4u; }
};

class CGuiListBox : public CGuiControl {
public:
    uint8_t m_pad3C[0x54C - 0x3C];

    CGuiListBox();
    ~CGuiListBox();
};

class CGuiButton : public CGuiControl {
public:
    uint8_t m_pad3C[0x288 - 0x3C];
    CGuiText* m_pText;
    CExoString m_sLabel;
    uint8_t m_pad298[0x2C4 - 0x298];

    CGuiButton();
    ~CGuiButton();
};

class CGuiLabel : public CGuiControl {
public:
    uint8_t m_pad3C[0x1F0 - 0x3C];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiSubObject {
public:
    uint8_t m_pad00[0x10];

    CGuiSubObject();
    ~CGuiSubObject();
};

class CGameStringParser {
public:
    uint8_t m_pad00[0x0C];
    uint8_t m_bUseDefault;
    uint8_t m_pad0D[0x43];
    int32_t m_nMode;
    int32_t m_nFlag54;
    int32_t m_nFlag58;

    uint8_t GetDefaultFlag();
    void ParseString(CExoString* pString);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xBC];
    CGameStringParser* m_pStringParser;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiManager;

class CGuiPanel {
public:
    uint8_t m_pad04[0xD4 - 0x04];

    CGuiPanel(CGuiManager* pManager);
    virtual ~CGuiPanel();

    void LoadPanel(const CResRef& cResRef);
    void BindControl(CGuiControl* pControl, const CExoString& sName, int32_t bRequired);
    void RegisterEventHandler(int32_t nEventType, void* pTarget, void (*pfnHandler)());
    void UpdateLayout();
    void SetFocusedControl(CGuiControl* pControl, int32_t nParam);
};

class CGuiRewardsPanel : public CGuiPanel {
public:
    CGuiListBox m_lbText;
    CGuiListBox m_lbRemoved;
    CGuiButton m_btnDone;
    CGuiLabel m_lblPlaceholder;
    CGuiLabel m_lblHeader;
    CGuiLabel m_lblRemoved;
    CExoArrayList<int32_t> m_aRewardEntries;
    CExoArrayList<int32_t> m_aRemovedEntries;
    CExoString m_sTitle;
    CGuiSubObject m_cSubObj;

    CGuiRewardsPanel(CGuiManager* pManager);
    virtual ~CGuiRewardsPanel();

    static void OnControlEvent();
};

CGuiRewardsPanel::CGuiRewardsPanel(CGuiManager* pManager) : CGuiPanel(pManager) {
    {
        CResRef cRes("rewards");
        LoadPanel(cRes);
    }

    {
        CExoString sName("ListBoxText");
        BindControl(&m_lbText, sName, 1);
    }
    {
        CExoString sName("ButtonDone");
        BindControl(&m_btnDone, sName, 1);
    }
    {
        CExoString sName("lHeader");
        BindControl(&m_lblHeader, sName, 1);
    }
    {
        CExoString sName("LBRemoved");
        BindControl(&m_lbRemoved, sName, 1);
    }
    {
        CExoString sName("lRemoved");
        BindControl(&m_lblRemoved, sName, 1);
    }

    CExoString sButtonText(m_btnDone.m_sLabel);
    CGameStringParser* pParser = g_pClientExoApp->m_pStringParser;
    pParser->m_nMode = 0;
    pParser->m_bUseDefault = pParser->GetDefaultFlag();
    pParser->m_nFlag54 = 1;
    pParser->m_nFlag58 = 0;
    pParser->ParseString(&sButtonText);
    CGuiText* pText = m_btnDone.m_pText;
    pText->SetText(sButtonText.CStr());

    m_lblPlaceholder.ClearVisible();
    m_lbText.SetRenderMode();
    m_btnDone.SetRenderMode();

    RegisterEventHandler(0, this, &CGuiRewardsPanel::OnControlEvent);
    RegisterEventHandler(5, this, &CGuiRewardsPanel::OnControlEvent);
    UpdateLayout();
    SetFocusedControl(&m_lbText, 0);
}
