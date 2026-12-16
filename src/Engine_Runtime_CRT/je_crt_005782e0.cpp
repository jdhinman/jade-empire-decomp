// Function: je_crt_005782e0
// Address:  0x005782e0 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:43:01.051Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005782e0
/*
 * Notes:
 * CPanelOptionsController::SetupAlternateControls (VA 0x005782e0, 464 bytes, Engine_Runtime_CRT.cpp / GUI controller options subsystem) populates the eight primary controller button slots with the alternate preset mapping for the active control mode and refreshes the displayed button icons.
 * 
 * Calling Convention & Registers:
 * - Standard MSVC __thiscall member function: `this` (CPanelOptionsController*) is passed in ECX, preserved in ESI across all 16 CGuiLabelWidget::SetStrRef (0x005292f0) calls, takes 0 stack arguments, and exits via a sibling tail jump (`mov ecx, esi; pop esi; jmp`) to CPanelOptionsController::DrawButtons (0x00577b60).
 * - Called from CPanelOptionsController::OnControlSchemeSelect / click handler (0x00578530) when selecting control scheme button ID 0xB2.
 * 
 * Struct Layout & Offsets:
 * - +0x101C (`m_aSlots[11]`, stride 0x2C4 / 708 bytes): CControllerButtonSlot array; each slot stores `int m_nAssignedAction` at +0x00 and an embedded `CGuiLabelWidget m_oLabel` at +0x240 (first slot label at +0x125C), whose `SetStrRef(uint32_t)` (0x005292f0) resolves the localized TLK caption.
 * - +0x3F30 (`m_aMainActions[10]`, stride 0x0C): mode-0 (combat/exploration) action descriptor table with TLK `uint32_t m_dwStrRef` at +0x00.
 * - +0x3FA8 (`m_aAltActions[8]`, stride 0x0C): mode-1 (flying minigame / alternate mode) action descriptor table with `uint32_t m_dwStrRef` at +0x00.
 * - +0x4F88 (`int m_nMode`): active controller configuration mode (1 = alternate/minigame mode, 0 = standard mode).
 * 
 * Behavior & Invariants:
 * - When `m_nMode == 1`, maps slots {0, 1, 2, 3, 6, 7, 5, 4} to alt actions {0, 2, 1, 3, 7, 6, 5, 4}. Otherwise maps slots {0, 1, 2, 3, 6, 7, 5, 4} to main actions {0, 2, 9, 7, 5, 6, 1, 3}. Unassigned fallback in SetAction uses action -1 and TLK StrRef 0xC1.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * In the same translation unit, CPanelOptionsController::SetAction(int nMode, int nButton, int nAction) (out-of-line copy at 0x00578010) uses a `switch (nMode)` dispatch over `case 1` and `case 0`. Under `/O2 /Ob2 /Oy`, every call with compile-time constant arguments is auto-inlined and constant-folded, which both hoists slot 0's identical `lea ecx, [esi+0x125c]` and `mov DWORD PTR [esi+0x101c], 0x0` ahead of `jne` and keeps all 16 StrRef loads consistently colored in EAX (matching 88/88 instructions).
 */

#include "je_common.h"

class CGuiLabelWidget {
public:
    void SetStrRef(uint32_t dwStrRef);
};

struct CControllerButtonSlot {
    int m_nAssignedAction;
    unsigned char m_pad04[0x23C];
    CGuiLabelWidget m_oLabel;
    unsigned char m_pad241[0x83];
};

struct CCustomActionEntry {
    uint32_t m_dwStrRef;
    int m_nParam1;
    int m_nParam2;
};

class CPanelOptionsController {
public:
    unsigned char m_pad00[0x101C];
    CControllerButtonSlot m_aSlots[11];
    unsigned char m_pad2E88[0x10A8];
    CCustomActionEntry m_aMainActions[10];
    CCustomActionEntry m_aAltActions[8];
    unsigned char m_pad4008[0xF80];
    int m_nMode;

    void SetAction(int nMode, int nButton, int nAction);
    void DrawButtons();
    void SetupAlternateControls();
};

void CPanelOptionsController::SetAction(int nMode, int nButton, int nAction) {
    if (nButton < 0 || nButton > 10) return;
    int nAssigned = -1;
    uint32_t dwStrRef = 0xC1;
    if (nAction >= 0) {
        switch (nMode) {
        case 1:
            if (nAction < 8) { nAssigned = nAction; dwStrRef = m_aAltActions[nAction].m_dwStrRef; }
            break;
        case 0:
            if (nAction < 10) { nAssigned = nAction; dwStrRef = m_aMainActions[nAction].m_dwStrRef; }
            break;
        }
    }
    m_aSlots[nButton].m_nAssignedAction = nAssigned;
    m_aSlots[nButton].m_oLabel.SetStrRef(dwStrRef);
}

void CPanelOptionsController::SetupAlternateControls() {
    if (m_nMode == 1) {
        SetAction(1, 0, 0);
        SetAction(1, 1, 2);
        SetAction(1, 2, 1);
        SetAction(1, 3, 3);
        SetAction(1, 6, 7);
        SetAction(1, 7, 6);
        SetAction(1, 5, 5);
        SetAction(1, 4, 4);
    } else {
        SetAction(0, 0, 0);
        SetAction(0, 1, 2);
        SetAction(0, 2, 9);
        SetAction(0, 3, 7);
        SetAction(0, 6, 5);
        SetAction(0, 7, 6);
        SetAction(0, 5, 1);
        SetAction(0, 4, 3);
    }
    DrawButtons();
}
