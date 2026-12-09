// Function: je_crt_00560bc0
// Address:  0x00560bc0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:08:10.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560bc0
/*
 * Notes:
 * Subsystem: GUI Options Panel / Focus Tooltip Dispatch (`CGuiOptionsPanel`, `CGuiScreenManager`, `CGuiTooltipText`).
 * 
 * Role: `CGuiOptionsPanel::OnButtonFocus(void* pSender, int nEvent)` (`__thiscall`, 2 stack parameters) identifies which of three embedded option buttons received focus and updates the screen manager's tooltip text widget with the button's localized string reference (`StrRef`).
 * 
 * Parameters & Key Struct Offsets (`CGuiOptionsPanel`):
 * - `this` (`ecx`, never pushed/spilled): Options panel instance.
 *   - `+0x28`: `CGuiScreenHolder* m_pHolder` (vtable `+0x0`: `GetScreenManager()`).
 *   - `+0x4b4`, `+0x778`, `+0xa3c`: Three consecutive `0x2c4`-byte `CGuiButton` controls (`m_ButtonA`, `m_ButtonB`, `m_ButtonC`).
 * - `CGuiScreenManager`: `CGuiTooltipContainer* m_pTooltip` at `+0x8c` -> `CGuiTooltipText* m_pText` at `+0x1a8` (`SetStrRef(int)` at `0x5523d0`).
 * - `pSender` (`[esp+0x4]`): Pointer to the control that generated the focus event.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `pSender` sequentially against `&m_ButtonA` (`+0x4b4`), `&m_ButtonB` (`+0x778`), and `&m_ButtonC` (`+0xa3c`).
 * 2. For whichever button matches, resolves `pText = m_pHolder->GetScreenManager()->m_pTooltip->m_pText` and, if non-null, calls `pText->SetStrRef(...)` with `0x1fc19`, `0x1fc1a`, or `0x67e1` respectively.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` compiles the entire 3-way dispatch without saving any callee-saved registers (0-frame, 0 pushes), emitting inline `ret 0x8` exits on the first two branches and falling through to the shared `ret 0x8` on the third.
 */

struct CGuiTooltipText {
    void SetStrRef(int nStrRef);
};

struct CGuiTooltipContainer {
    unsigned char m_pad00[0x1a8];
    CGuiTooltipText* m_pText;
};

struct CGuiScreenManager {
    unsigned char m_pad00[0x8c];
    CGuiTooltipContainer* m_pTooltip;
};

struct CGuiScreenHolder {
    virtual CGuiScreenManager* GetScreenManager();
};

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
};

class CGuiOptionsPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenHolder* m_pHolder;
    unsigned char m_pad2C[0x488];
    CGuiButton m_ButtonA;
    CGuiButton m_ButtonB;
    CGuiButton m_ButtonC;

    void OnButtonFocus(void* pSender, int nEvent);
};

void CGuiOptionsPanel::OnButtonFocus(void* pSender, int nEvent) {
    if (pSender == &m_ButtonA) {
        CGuiTooltipText* pText = m_pHolder->GetScreenManager()->m_pTooltip->m_pText;
        if (pText) {
            pText->SetStrRef(0x1fc19);
        }
    } else if (pSender == &m_ButtonB) {
        CGuiTooltipText* pText = m_pHolder->GetScreenManager()->m_pTooltip->m_pText;
        if (pText) {
            pText->SetStrRef(0x1fc1a);
        }
    } else if (pSender == &m_ButtonC) {
        CGuiTooltipText* pText = m_pHolder->GetScreenManager()->m_pTooltip->m_pText;
        if (pText) {
            pText->SetStrRef(0x67e1);
        }
    }
}
