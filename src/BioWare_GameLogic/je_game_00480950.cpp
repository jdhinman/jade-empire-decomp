// Function: je_game_00480950
// Address:  0x00480950 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:44:46.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480950
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandTriggerWorldEffect (0x00480950, 195 bytes) is an NWScript virtual machine command handler in the BioWare Aurora Engine scripting subsystem that triggers a world-space feedback effect (such as camera shake, rumble, or positional audiovisual cue) through the application feedback system.
 * 
 * Parameters & Key Offsets:
 * - Takes standard VM command arguments (nCommandId, nParameters), both unused directly since operands come from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop four script parameters in order: int nEffectId (StackPopInteger), float fIntensity (StackPopFloat), float fDuration (StackPopFloat), and Vector vPosition (StackPopVector, 12-byte x/y/z struct zero-initialized by default constructor).
 * - Reads g_pGameApp->m_pFeedbackSystem (+0xb4) to obtain the feedback manager instance.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes vPosition to (0.0f, 0.0f, 0.0f) and caches the VM pointer in a local register.
 * 2. Sequentially pops nEffectId, fIntensity, fDuration, and vPosition; if any pop fails, immediately returns VM error code -100 (stack underflow / type mismatch).
 * 3. Fetches g_pGameApp->m_pFeedbackSystem. If non-null, calls TriggerWorldEffect(nEffectId, fIntensity, fDuration, vPosition) passing the 12-byte Vector by value and returns 0 (success).
 * 4. If the feedback system pointer is null, falls through to return -1.
 * 
 * Codegen Notes:
 * Keeping the positive check if (pFeedback) { ...; return 0; } with return -1 at the function tail matches MSVC 7.1's placement of the final or eax, -1 block after the TriggerWorldEffect call, with a 0x18-byte stack frame holding the 12-byte Vector and three 4-byte scalar outputs.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CFeedbackSystem {
    void TriggerWorldEffect(int nEffectId, float fIntensity, float fDuration, Vector vPosition);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
    int StackPopVector(Vector* pOut);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CFeedbackSystem* m_pFeedbackSystem;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandTriggerWorldEffect(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandTriggerWorldEffect(int nCommandId, int nParameters) {
    Vector vPosition;
    int nEffectId;
    float fIntensity;
    float fDuration;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;

    if (!pVM->StackPopInteger(&nEffectId)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fIntensity)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }
    if (!pVM->StackPopVector(&vPosition)) {
        return -100;
    }

    CFeedbackSystem* pFeedback = g_pGameApp->m_pFeedbackSystem;
    if (pFeedback) {
        pFeedback->TriggerWorldEffect(nEffectId, fIntensity, fDuration, vPosition);
        return 0;
    }

    return -1;
}
