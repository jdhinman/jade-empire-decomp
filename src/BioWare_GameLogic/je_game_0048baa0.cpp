// Function: je_game_0048baa0
// Address:  0x0048baa0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:49:35.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048baa0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / AppManager Camera & World Event Dispatch (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandSetCameraFocus(int nCommandId, int nNumParams) implements an NWScript command taking a 3D vector and a float parameter, forwarding them to CAppManager::SetCameraFocusPoint (0x409430).
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*.
 * - CVirtualMachine: StackPopVector(Vector3*) (0x6949f0), StackPopFloat(float*) (0x694970).
 * - CAppManager::SetCameraFocusPoint(const Vector3* pPoint, float fDuration) (0x409430): __thiscall handler receiving the popped vector pointer and float value.
 * - nCommandId, nNumParams: standard NWScript command dispatch arguments (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a local Vector3 vPos = (0, 0, 0) and declares float fDuration on the stack.
 * 2. Pops vPos via pVM->StackPopVector(&vPos) and fDuration via pVM->StackPopFloat(&fDuration).
 * 3. If both pops succeed, calls g_pAppManager->SetCameraFocusPoint(&vPos, fDuration) and returns 0.
 * 4. If either pop fails, returns VM stack-underflow error code -100 (0xffffff9c).
 * 
 * Edge Cases & Modding Notes:
 * - Leaves the engine camera/app state untouched when either NWScript argument fails to pop.
 * - Useful reference for scripting camera focus, shake, or positional cue commands.
 * - Compiler codegen: chaining both pops in `if (StackPopVector(&vPos) && StackPopFloat(&fDuration))` emits two `je` jumps to a single tail `return -100` block while keeping the success `xor eax,eax; ret 8` inline, matching all 33 instructions verbatim.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CVirtualMachine {
public:
    int StackPopVector(Vector3* pOutVec);
    int StackPopFloat(float* pOutFloat);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    void SetCameraFocusPoint(const Vector3* pPoint, float fDuration);
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraFocus(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandSetCameraFocus(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    Vector3 vPos;
    float fDuration;
    if (pVM->StackPopVector(&vPos) && pVM->StackPopFloat(&fDuration)) {
        g_pAppManager->SetCameraFocusPoint(&vPos, fDuration);
        return 0;
    }
    return -100;
}
