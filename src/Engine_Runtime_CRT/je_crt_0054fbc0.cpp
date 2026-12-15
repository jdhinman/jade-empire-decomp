// Function: je_crt_0054fbc0
// Address:  0x0054fbc0 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:20:07.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fbc0
/*
 * Notes:
 * CGuiE3QuitGame::CGuiE3QuitGame(CGuiManager* pGuiManager) constructs the E3 demo quit-confirmation GUI panel, loading the "e3quitgame" layout resource, binding five label controls, and registering input callbacks.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CGuiE3QuitGame*`): inherits from `CGuiPanel` (`sizeof == 0xd4`, virtual destructor), followed by five `0x1f0`-byte `CGuiControl` members at offsets `+0xd4` (`m_lblAsk`), `+0x2c4` (`m_lblYes`), `+0x4b4` (`m_lblYesIcon`), `+0x6a4` (`m_lblNo`), and `+0x894` (`m_lblNoIcon`).
 * - Stack argument (`ret 0x4`): `pGuiManager` (`CGuiManager*` forwarded to `CGuiPanel::CGuiPanel`).
 * 
 * Algorithm & Side Effects:
 * - Calls base constructor `CGuiPanel(pGuiManager)`, installs `CGuiE3QuitGame`'s vtable, and default-constructs all five `CGuiControl` members.
 * - Loads the `"e3quitgame"` GUI layout via `LoadLayout(const CResRefObj&)` (implicit 16-byte `CResRef` construction).
 * - Binds the five label widgets (`"LabelAsk"`, `"LabelYes"`, `"LabelYesIcon"`, `"LabelNo"`, `"LabelNoIcon"`) via `BindControl(pControl, const CExoStringObj&, 1)`.
 * - Registers `OnE3QuitGameInput` (`0x54fba0`) for input events `5` and `6` via `RegisterInputHandler`, then calls `FinalizeLayout()` and returns `this`.
 * 
 * Codegen Notes:
 * - Base `~CGuiPanel()`, five `~CGuiControl()` members, and five implicit 12-byte `CExoString` temporaries produce an 11-state SEH unwind frame (`states 0..10`, `sub esp, 0x14`), with all temporaries sharing the single 16-byte stack slot at `esp+0x14`.
 */

#include "je_common.h"

class CResRefObj {
public:
    char m_resRef[16];

    CResRefObj(const char* szName);
};

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoStringObj(const char* szSource);
    ~CExoStringObj();
};

class CGuiManager;
class CGuiPanel;

typedef void (*GuiInputCallback)(CGuiPanel* pPanel, int nEvent);

class CGuiControl {
public:
    unsigned char m_pad00[0x1f0];

    CGuiControl();
    ~CGuiControl();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];

    CGuiPanel(CGuiManager* pGuiManager);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRefObj& resRef);
    void BindControl(CGuiControl* pControl, const CExoStringObj& sName, int bRequired);
    void RegisterInputHandler(int nEventId, CGuiPanel* pTarget, GuiInputCallback pfnCallback);
    void FinalizeLayout();
};

extern void OnE3QuitGameInput(CGuiPanel* pPanel, int nEvent);

class CGuiE3QuitGame : public CGuiPanel {
public:
    CGuiControl m_lblAsk;
    CGuiControl m_lblYes;
    CGuiControl m_lblYesIcon;
    CGuiControl m_lblNo;
    CGuiControl m_lblNoIcon;

    CGuiE3QuitGame(CGuiManager* pGuiManager);
    virtual ~CGuiE3QuitGame();
};

CGuiE3QuitGame::CGuiE3QuitGame(CGuiManager* pGuiManager)
    : CGuiPanel(pGuiManager)
{
    LoadLayout("e3quitgame");
    BindControl(&m_lblAsk, "LabelAsk", 1);
    BindControl(&m_lblYes, "LabelYes", 1);
    BindControl(&m_lblYesIcon, "LabelYesIcon", 1);
    BindControl(&m_lblNo, "LabelNo", 1);
    BindControl(&m_lblNoIcon, "LabelNoIcon", 1);
    RegisterInputHandler(5, this, OnE3QuitGameInput);
    RegisterInputHandler(6, this, OnE3QuitGameInput);
    FinalizeLayout();
}
