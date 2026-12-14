// Function: je_game_0048a8b0
// Address:  0x0048a8b0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:32:38.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a8b0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetCameraTarget implements an Aurora NWScript virtual machine command that repositions the active gameplay camera target either immediately or smoothly. Using the __thiscall convention with two unused stack arguments (nCommandId and nParameters, ret 0x8), it default-initializes a local 3D Vector vPos to (0.0f, 0.0f, 0.0f) and fetches the global CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine (offset +0x9C).
 * 
 * It pops a target position vector via StackPopVector(&vPos) and a boolean/integer flag via StackPopInt(&bImmediate). If either stack pop fails, the handler immediately returns VM error code -100 (0xFFFFFF9C). Otherwise, it queries the active CCameraController via g_pAppManager->m_pServerExoApp->GetCameraController() (m_pServerExoApp at offset +0xA0). If a camera controller is active, a non-zero bImmediate calls SetTargetPositionImmediate(vPos) and returns 0 directly, while zero invokes SetTargetPositionSmooth(vPos) before returning 0.
 * 
 * Under MSVC 7.1 /O2, returning 0 inside the bImmediate branch emits the inline xor eax, eax; pop esi; add esp, 0x10; ret 0x8 epilogue instead of branching around the smooth-move call, matching the exact three-epilogue layout of the original binary.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CVirtualMachine {
public:
    int StackPopVector(Vector* pOutVec);
    int StackPopInt(int* pOutInt);
};

class CCameraController {
public:
    void SetTargetPositionImmediate(const Vector& vPos);
    void SetTargetPositionSmooth(const Vector& vPos);
};

class CServerExoApp {
public:
    CCameraController* GetCameraController();
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraTarget(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetCameraTarget(int nCommandId, int nParameters) {
    Vector vPos;
    int bImmediate;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopVector(&vPos) || !pVM->StackPopInt(&bImmediate)) {
        return -100;
    }

    CCameraController* pCam = g_pAppManager->m_pServerExoApp->GetCameraController();
    if (pCam) {
        if (bImmediate) {
            pCam->SetTargetPositionImmediate(vPos);
            return 0;
        }
        pCam->SetTargetPositionSmooth(vPos);
    }

    return 0;
}
