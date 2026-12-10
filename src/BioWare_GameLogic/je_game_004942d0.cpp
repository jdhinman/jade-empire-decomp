// Function: je_game_004942d0
// Address:  0x004942d0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:23.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004942d0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetHudAlpha handles a BioWare NWScript command that pops a target alpha float from the script VM stack and applies it immediately to HUD screen 24's fade controller.
 * 
 * Parameters: int nCmdId, int nNumParams (standard NWScript command handler arguments, unused). Returns 0 on success or -100 (0xFFFFFF9C) if StackPopFloat fails.
 * 
 * Key globals and fields: g_pAppManager holding CVirtualMachine* m_pVM (+0x9C) and CGuiManager* m_pGuiManager (+0xB4). Screen 24 (0x18) contains an embedded CFadeController at +0x80.
 * 
 * Algorithm: Pops a float fAlpha via g_pAppManager->GetVM()->StackPopFloat(&fAlpha); returns -100 on stack underflow. Queries screen 24 via GetScreen(24); if non-null, fetches screen 24 again and calls m_fader.StartFade(fAlpha, fAlpha, 0.05f, 0.0f, 0.0f, 0). Returns 0.
 * 
 * Compiler codegen details: Using inline getters GetVM() and GetGuiManager() for the first two g_pAppManager accesses emits mov eax, ds:g_pAppManager; mov ecx, [eax+off], while the third direct field access loads g_pAppManager directly into ecx.
 */

class CFadeController {
public:
    void StartFade(float fFrom, float fTo, float fStep, float fDuration, float fDelay, int bFlag);
};

class CGuiScreen {
public:
    int m_nPad0[32];
    CFadeController m_fader;
};

class CGuiManager {
public:
    CGuiScreen* GetScreen(int nScreenId);
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pOutVal);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVM;
    int m_nPadA0[5];
    CGuiManager* m_pGuiManager;

    CVirtualMachine* GetVM() { return m_pVM; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetHudAlpha(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetHudAlpha(int nCmdId, int nNumParams) {
    float fAlpha;
    if (g_pAppManager->GetVM()->StackPopFloat(&fAlpha) == 0) {
        return -100;
    }
    if (g_pAppManager->GetGuiManager()->GetScreen(24) != 0) {
        CGuiScreen* pScreen = g_pAppManager->m_pGuiManager->GetScreen(24);
        pScreen->m_fader.StartFade(fAlpha, fAlpha, 0.05f, 0.0f, 0.0f, 0);
    }
    return 0;
}
