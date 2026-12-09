// Function: je_crt_0055f5b0
// Address:  0x0055f5b0 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:28:59.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f5b0
/*
 * Notes:
 * CGuiNavScreen::OnNavigateNext advances keyboard/controller focus across the screen's three slot controls and two action buttons whenever a forward navigation event (`nDirection == 1`) arrives.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiNavScreen`, with virtual `SetFocusedControl(void*, int)` at vtable `+0x8` (slot 2), `CGuiBaseControl* m_pFocusedControl` at `+0x2c`, three `0x1f0`-byte `CGuiBaseControl` slots at `+0xae0`, `+0xcd0`, and `+0xec0`, two `0x2c4`-byte action buttons at `+0x4500` (`m_PrimaryActionBtn`, with `float m_fAlpha` at `+0x460c`) and `+0x47c4` (`m_SecondaryActionBtn`), and `void* m_pNextFocusTarget` at `+0x4d80`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `void* pSender` (unused), `int nDirection`.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately if `nDirection != 1`.
 * - Selects `m_pNextFocusTarget` according to `m_pFocusedControl`:
 *   - `&m_SlotControlA` -> `&m_SecondaryActionBtn` if `m_PrimaryActionBtn.m_fAlpha < 1.0f`, else `&m_PrimaryActionBtn`.
 *   - `&m_SlotControlB` -> `&m_SlotControlC`.
 *   - `&m_SlotControlC` -> `&m_SlotControlA`.
 *   - Otherwise, if `m_pFocusedControl->IsEnabled()` (vtable `+0x48`), sets `&m_SlotControlB`.
 * - Calls virtual `SetFocusedControl(m_pNextFocusTarget, 0)`.
 * 
 * Compiler Codegen:
 * - Keeping a single `SetFocusedControl(m_pNextFocusTarget, 0)` call at the end lets MSVC 7.1 tail-duplicate the call into both `< 1.0f` branches while keeping `test ah, 0x5; jp` and exact register coloring (`57/57`).
 */

#include "je_common.h"

class CGuiBaseControl {
public:
    virtual ~CGuiBaseControl();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnFocus();
    virtual void OnBlur();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void OnMouseMove();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnEnable();
    virtual void OnDisable();
    virtual void SetBounds();
    virtual void GetBounds();
    virtual int IsEnabled();

    unsigned char m_pad[0x1ec];
};

class CGuiButtonPanel : public CGuiBaseControl {
public:
    unsigned char m_padExtra[0xd4];
};

class CGuiAlphaControl {
public:
    unsigned char m_padA[0x10c];
    float m_fAlpha;
    unsigned char m_padB[0x1b4];
};

class CGuiNavScreen {
public:
    virtual ~CGuiNavScreen();
    virtual void OnUpdate();
    virtual void SetFocusedControl(void* pControl, int bSound);

    void OnNavigateNext(void* pSender, int nDirection);

    unsigned char m_padA[0x28];
    CGuiBaseControl* m_pFocusedControl;
    unsigned char m_padB[0xab0];
    CGuiBaseControl m_SlotControlA;
    CGuiBaseControl m_SlotControlB;
    CGuiBaseControl m_SlotControlC;
    unsigned char m_padC[0x3450];
    CGuiAlphaControl m_PrimaryActionBtn;
    CGuiButtonPanel m_SecondaryActionBtn;
    unsigned char m_padD[0x2f8];
    void* m_pNextFocusTarget;
};

void CGuiNavScreen::OnNavigateNext(void* pSender, int nDirection) {
    if (nDirection != 1) {
        return;
    }

    if (m_pFocusedControl == &m_SlotControlA) {
        if (m_PrimaryActionBtn.m_fAlpha < 1.0f) {
            m_pNextFocusTarget = &m_SecondaryActionBtn;
        } else {
            m_pNextFocusTarget = &m_PrimaryActionBtn;
        }
    } else if (m_pFocusedControl == &m_SlotControlB) {
        m_pNextFocusTarget = &m_SlotControlC;
    } else if (m_pFocusedControl == &m_SlotControlC) {
        m_pNextFocusTarget = &m_SlotControlA;
    } else if (m_pFocusedControl->IsEnabled()) {
        m_pNextFocusTarget = &m_SlotControlB;
    }
    SetFocusedControl(m_pNextFocusTarget, 0);
}
