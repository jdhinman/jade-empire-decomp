// Function: je_game_0048cad0
// Address:  0x0048cad0 (452 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:54:10.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048cad0
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandSetRenderFadeQuinary (BioWare_GameLogic.cpp) is the fifth and final sibling NWScript VM action handler (following 0x48c390, 0x48c560, 0x48c730, and 0x48c900), popping 5 floats and 1 integer blend mode from the VM stack and scheduling four render-fade effects on channels 21, 22, 23, and 24.
 * 
 * Parameters & Layout:
 * - nCommandId, nNumParams (ret 0x8): standard NWScript VM handler arguments (both unused).
 * - g_pClientExoApp (0x76c924): +0x9c CVirtualMachine* m_pVirtualMachine.
 * - CRenderFadeEffect: 0x2c-byte heap object constructed via 0x455bb0(int nChannel, float fTargetValue, float fDuration, int nBlendMode) and registered onto the active world/area effect list via 0x455ce0.
 * 
 * Algorithm & Side Effects:
 * Pops fParam1, fParam2, fParam3, fParam4, fDuration via StackPopFloat (0x694970) and nBlendMode via StackPopInteger (0x6948f0), returning -100 (VM_ERROR_STACK_UNDERFLOW) on any stack underflow. Allocates four CRenderFadeEffect instances for channels 21, 22, 23, and 24 and calls Register() on each in order, returning 0 on success.
 * 
 * Notable Quirk / Bug:
 * Like its siblings 0x48c390..0x48c900, fParam2..fParam4 are popped into local slots [esp+0x14..0x1c] and discarded while fParam1 ([esp+0x0c]) is passed to all four constructors.
 * 
 * Codegen:
 * Separate early-return checks and four new expressions produce SEH states 0..3 with an exact 0x20 local frame and 151/151 matching instructions.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
    int StackPopFloat(float* pOutValue);
};

class CClientExoApp {
public:
    int m_nPad000[39];
    CVirtualMachine* m_pVirtualMachine;
};

extern CClientExoApp* g_pClientExoApp;

class CRenderFadeEffect {
public:
    int m_nFields[11];

    CRenderFadeEffect(int nChannel, float fTargetValue, float fDuration, int nBlendMode);
    void Register();
};

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandSetRenderFadeQuinary(int nCommandId, int nNumParams);
};

int CSWVirtualMachineCommands::ExecuteCommandSetRenderFadeQuinary(int nCommandId, int nNumParams) {
    int nBlendMode;
    float fDuration;
    float fParam1;
    float fParam2;
    float fParam3;
    float fParam4;

    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopFloat(&fParam1)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fParam2)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fParam3)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fParam4)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nBlendMode)) {
        return -100;
    }

    CRenderFadeEffect* pFade1 = new CRenderFadeEffect(21, fParam1, fDuration, nBlendMode);
    CRenderFadeEffect* pFade2 = new CRenderFadeEffect(22, fParam1, fDuration, nBlendMode);
    CRenderFadeEffect* pFade3 = new CRenderFadeEffect(23, fParam1, fDuration, nBlendMode);
    CRenderFadeEffect* pFade4 = new CRenderFadeEffect(24, fParam1, fDuration, nBlendMode);

    pFade1->Register();
    pFade2->Register();
    pFade3->Register();
    pFade4->Register();

    return 0;
}
