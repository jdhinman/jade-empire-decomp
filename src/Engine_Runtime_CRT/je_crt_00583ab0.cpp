// Function: je_crt_00583ab0
// Address:  0x00583ab0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:20:22.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583ab0
/*
 * Notes:
 * Role and Subsystem:
 * CGuiSceneSelectPanel::OnButtonEvent is a __thiscall GUI callback method in the Jade Empire scene/UI panel subsystem (located adjacent to the startscene / LabelScene debug panel handlers near 0x005830b5). It handles a two-argument UI control notification, conditionally dispatching a confirmation action on the panel's scene controller before switching to GUI screen ID 0x2C (44).
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CGuiSceneSelectPanel instance containing m_pSceneController (CSceneController*) at offset +0x3FF0.
 * - pControl ([esp+0x4]): unused first callback parameter (typically the originating control pointer or control ID, preserved by the standard 2-argument GUI callback ABI).
 * - nEventState ([esp+0x8]): signed 32-bit integer event or result flag; values > 0 trigger the controller callback.
 * - g_pAppManager (global pointer at 0x0076C924): application manager singleton storing m_pScreenManager (CGuiScreenManager*) at offset +0xB4.
 * 
 * Algorithm and Side Effects:
 * 1. Compares nEventState against 0 using signed comparison (`> 0`).
 * 2. If nEventState > 0, dereferences m_pSceneController at [this + 0x3FF0] and calls CSceneController::OnConfirmSelection (0x004F9DF0).
 * 3. Unconditionally loads g_pAppManager->m_pScreenManager (+0xB4) and invokes CGuiScreenManager::ActivateScreen(0x2C) (0x005613A0).
 * 
 * Edge Cases and Compiler Codegen:
 * Neither m_pSceneController (when nEventState > 0) nor g_pAppManager / m_pScreenManager are null-checked. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the function needs no frame pointer or callee-saved registers, emitting a direct memory-immediate cmp + jle branch, sequential __thiscall invocations, and callee-cleanup ret 0x8.
 */

#include "je_common.h"

class CSceneController {
public:
    void OnConfirmSelection();
};

class CGuiScreenManager {
public:
    void ActivateScreen(int nScreenId);
};

struct CAppManager {
    unsigned char m_pad00[0xB4];
    CGuiScreenManager* m_pScreenManager;
};

extern CAppManager* g_pAppManager;

class CGuiSceneSelectPanel {
public:
    unsigned char m_pad00[0x3FF0];
    CSceneController* m_pSceneController;

    void OnButtonEvent(void* pControl, int nEventState);
};

void CGuiSceneSelectPanel::OnButtonEvent(void* pControl, int nEventState) {
    (void)pControl;
    if (nEventState > 0) {
        m_pSceneController->OnConfirmSelection();
    }
    g_pAppManager->m_pScreenManager->ActivateScreen(0x2C);
}
