// Function: je_crt_00560fc0
// Address:  0x00560fc0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:05.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560fc0
/*
 * Notes:
 * CGuiPanelHandler::OnControlEvent (Engine_Runtime_CRT.cpp) is a __thiscall GUI control-event callback that checks whether the event source matches an embedded control member at offset +0xA10 and, if so, resolves the active message box / status panel through the parent container to display string reference 0x1FC17 (130071).
 * 
 * Struct layout (this in ECX):
 * - +0x28: CGuiParentContainer* m_pParentContainer — polymorphic container whose vtable slot 0 (GetScreenOwner) returns the owning screen object.
 * - +0xA10: CGuiControl m_btnActionControl — embedded GUI control instance matched by address against the incoming pControl parameter.
 * - CGuiScreenOwner +0x8C: CGuiScreenState* m_pScreenState — nested screen state pointer.
 * - CGuiScreenState +0x1A8: CGuiMessageBox* m_pMessageBox — optional target widget checked for NULL before dispatch.
 * 
 * Parameters and behavior:
 * - Takes two stack arguments (CGuiControl* pControl at [esp+0x4], int nEventType at [esp+0x8], callee-cleaned via ret 0x8); nEventType is unused on this path.
 * - If pControl != &m_btnActionControl, returns immediately without touching m_pParentContainer.
 * - Otherwise calls m_pParentContainer->GetScreenOwner(), dereferences +0x8C then +0x1A8, and if non-null invokes ShowMessageByStrRef(0x1FC17).
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Computes &m_btnActionControl via lea eax,[ecx+0xa10] and compares directly against [esp+0x4].
 * - Uses zero callee-saved registers and shares a single ret 0x8 exit for both the control mismatch and null widget branches.
 */

#include "je_common.h"

class CGuiControl {
public:
    int m_nDummy;
};

class CGuiMessageBox {
public:
    void ShowMessageByStrRef(unsigned int nStrRef);
};

class CGuiScreenState {
public:
    unsigned char m_pad00[0x1A8];
    CGuiMessageBox* m_pMessageBox;
};

class CGuiScreenOwner {
public:
    unsigned char m_pad00[0x8C];
    CGuiScreenState* m_pScreenState;
};

class CGuiParentContainer {
public:
    virtual CGuiScreenOwner* GetScreenOwner() = 0;
};

class CGuiPanelHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiParentContainer* m_pParentContainer;
    unsigned char m_pad2C[0xA10 - 0x2C];
    CGuiControl m_btnActionControl;

    void OnControlEvent(CGuiControl* pControl, int nEventType);
};

void CGuiPanelHandler::OnControlEvent(CGuiControl* pControl, int nEventType)
{
    if (pControl == &m_btnActionControl) {
        CGuiMessageBox* pMessageBox = m_pParentContainer->GetScreenOwner()->m_pScreenState->m_pMessageBox;
        if (pMessageBox) {
            pMessageBox->ShowMessageByStrRef(0x1FC17);
        }
    }
}
