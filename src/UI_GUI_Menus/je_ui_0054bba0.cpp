// Function: je_ui_0054bba0
// Address:  0x0054bba0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:59:43.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054bba0
/*
 * Notes:
 * CGuiOptionsPanel::OnButtonEvent (UI_GUI_Menus.cpp) is a __thiscall GUI menu event callback that filters incoming event types for values 1 or 3 and dispatches action code 0x19 (25) with flag 1 to an embedded polymorphic sub-control at offset +0x2E8 via virtual slot +0x18.
 * 
 * Struct layout (this in ECX):
 * - +0x2E8: CGuiScrollControl m_scrollControl — embedded polymorphic GUI control sub-object whose vtable pointer sits directly at [this+0x2E8] and exposes DispatchAction(int, int) at vtable offset +0x18 (slot 6).
 * 
 * Parameters and behavior:
 * - Takes two stack arguments (void* pSender at [esp+0x4], int nEventType at [esp+0x8], callee-cleaned via ret 0x8); pSender is ignored on this path.
 * - Tests nEventType == 1 || nEventType == 3.
 * - If nEventType is neither 1 nor 3, returns immediately via ret 0x8 without touching the embedded control.
 * - Otherwise invokes m_scrollControl.DispatchAction(0x19, 1).
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Loads the embedded sub-object's vtable pointer from [ecx+0x2e8], adjusts this via add ecx, 0x2e8, overwrites the two incoming stack parameter slots ([esp+0x8] = 1, [esp+0x4] = 0x19) in place, and performs an indirect virtual tail call (jmp DWORD PTR [eax+0x18]) so the callee executes ret 0x8 directly.
 */

#include "je_common.h"

class CGuiScrollControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void DispatchAction(int nActionCode, int nFlags);
};

class CGuiOptionsPanel {
public:
    unsigned char m_pad00[0x2E8];
    CGuiScrollControl m_scrollControl;

    void OnButtonEvent(void* pSender, int nEventType);
};

void CGuiOptionsPanel::OnButtonEvent(void* pSender, int nEventType)
{
    if (nEventType == 1 || nEventType == 3) {
        m_scrollControl.DispatchAction(0x19, 1);
    }
}
