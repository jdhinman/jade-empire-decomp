// Function: je_ui_00533e30
// Address:  0x00533e30 (439 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:42:31.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533e30
/*
 * Notes:
 * CGuiFloatingCombat::CGuiFloatingCombat constructs the flying/floating-combat mini-game HUD panel (`"lti_fltingcombat"`) in `UI_GUI_Menus.cpp`. It uses `__thiscall` (`ret 0x4`), takes the owning GUI manager pointer (`pGuiManager`), and returns `this` (`eax = esi`).
 * 
 * Class layout and member offsets:
 * - `CGuiPanel` base (`+0x00`, size `0xd4`): initialized with `pGuiManager`, then vtable is updated to `CGuiFloatingCombat`.
 * - `m_aShipLabels[2]` (`+0xd4`, `2 x 0x1f0` = `0x3e0` B): array of two `CGuiLabel` controls (`LabelShip0` at `+0xd4`, `LabelShip1` at `+0x2c4`), constructed via `__ehvec_ctor`.
 * - `m_progBarPlayerHealth` (`+0x4b4`, size `0x22c`): player health `CGuiProgressBar` (`m_nFlags` at `+0x1dc` -> panel offset `+0x690`).
 * - `m_progBarPlayerChi` (`+0x6e0`, size `0x22c`): player chi `CGuiProgressBar` (`m_nFlags` at `+0x1dc` -> panel offset `+0x8bc`).
 * 
 * Initialization sequence:
 * 1. Loads the `"lti_fltingcombat"` GUI layout resource via `LoadLayout(const CResRef&)`.
 * 2. Binds `"ProgBarPlayerHealth"`, `"ProgBarPlayerChi"`, `"LabelShip0"`, and `"LabelShip1"` via `BindControl(pControl, sName, 1)`.
 * 3. Clears flag bit `0x20` (`&= ~0x20`) on both progress bars, sets health max to `10` and chi max to `100`, resets both progress bar values to `(0, 0)`, and calls `FinalizeLayout()`.
 * 
 * Codegen note: Scoped named `CResRef`/`CExoString` locals reproduce the exact `lea reg, [esp+0x18]; push reg` sequences and SEH unwind states `0..7`, while representing `CResRef` storage as `unsigned int[4]` avoids an extra `/GS` stack cookie.
 */

struct CResRef {
    unsigned int m_resRef[4];
    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    CExoString(const char* szText);
    ~CExoString();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];
    CGuiLabel();
    ~CGuiLabel();
};

class CGuiProgressBar {
public:
    unsigned char m_pad00[0x1dc];
    unsigned int m_nFlags;
    unsigned char m_pad1e0[0x4c];

    CGuiProgressBar();
    ~CGuiProgressBar();

    void SetMaxValue(int nMax);
    void SetValue(int nValue, int bAnimate);
};

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    unsigned char m_pad04[0xd0];

    CGuiPanel(void* pGuiManager);
    void LoadLayout(const CResRef& resRef);
    void BindControl(void* pControl, const CExoString& sControlName, int bRequired);
    void FinalizeLayout();
};

class CGuiFloatingCombat : public CGuiPanel {
public:
    CGuiLabel m_aShipLabels[2];
    CGuiProgressBar m_progBarPlayerHealth;
    CGuiProgressBar m_progBarPlayerChi;

    CGuiFloatingCombat(void* pGuiManager);
};

CGuiFloatingCombat::CGuiFloatingCombat(void* pGuiManager)
    : CGuiPanel(pGuiManager) {
    {
        CResRef resLayout("lti_fltingcombat");
        LoadLayout(resLayout);
    }
    {
        CExoString sName("ProgBarPlayerHealth");
        BindControl(&m_progBarPlayerHealth, sName, 1);
    }
    {
        CExoString sName("ProgBarPlayerChi");
        BindControl(&m_progBarPlayerChi, sName, 1);
    }
    {
        CExoString sName("LabelShip0");
        BindControl(&m_aShipLabels[0], sName, 1);
    }
    {
        CExoString sName("LabelShip1");
        BindControl(&m_aShipLabels[1], sName, 1);
    }

    m_progBarPlayerHealth.m_nFlags &= ~0x20;
    m_progBarPlayerChi.m_nFlags &= ~0x20;

    m_progBarPlayerHealth.SetMaxValue(10);
    m_progBarPlayerChi.SetMaxValue(100);

    m_progBarPlayerHealth.SetValue(0, 0);
    m_progBarPlayerChi.SetValue(0, 0);

    FinalizeLayout();
}
