// Function: je_game_004981a0
// Address:  0x004981a0 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:00:06.482Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004981a0
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandSetCameraTargetVector(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Camera Control Commands
 * 
 * Role: Implements an NWScript VM camera command that pops a 3D target vector, a floating-point blend duration, and an integer boolean flag from the script stack, and forwards them to the client application's active camera controller when at least one camera is registered.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId, nParameters (int): Standard VM command dispatch parameters.
 * - Global g_pGameApp (0x0076c924):
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine (StackPopVector at 0x006949f0, StackPopFloat at 0x00694970, StackPopInteger at 0x006948f0).
 *   - +0xa0: CClientExoApp* m_pClientApp (unsigned int m_nCameraCount at +0x1ec, GetActiveCamera() at 0x004248e0).
 * - CCameraController::SetCameraTargetVector(Vector, float, int) at 0x00419a40.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs Vector vPos(0, 0, 0), leaves float fBlendTime uninitialized, initializes int nImmediate = 0, and fetches pVM.
 * 2. Pops vPos, fBlendTime, and nImmediate in a single short-circuiting || check; returns -100 (0xffffff9c) on any stack underflow.
 * 3. Reads pClient = g_pGameApp->m_pClientApp. If pClient->m_nCameraCount > 0, invokes pClient->GetActiveCamera()->SetCameraTargetVector(vPos, fBlendTime, nImmediate != 0).
 * 4. Returns 0 on success.
 * 
 * Compiler Notes:
 * Combining all three StackPop guards with || places the shared return -100 epilogue at the function tail after the return 0 path, and passing nImmediate != 0 to an int parameter emits xor edx, edx; cmp [esp+4], edx; setne dl.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CCameraController {
    void SetCameraTargetVector(Vector vPos, float fBlendTime, int bImmediate);
};

struct CClientExoApp {
    unsigned char m_pad000[0x1ec];
    unsigned int m_nCameraCount;

    CCameraController* GetActiveCamera();
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
    int StackPopVector(Vector* pOut);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraTargetVector(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCameraTargetVector(int nCommandId, int nParameters) {
    Vector vPos;
    float fBlendTime;
    int nImmediate = 0;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;

    if (!pVM->StackPopVector(&vPos) ||
        !pVM->StackPopFloat(&fBlendTime) ||
        !pVM->StackPopInteger(&nImmediate)) {
        return -100;
    }

    CClientExoApp* pClient = g_pGameApp->m_pClientApp;
    if (pClient->m_nCameraCount > 0) {
        pClient->GetActiveCamera()->SetCameraTargetVector(vPos, fBlendTime, nImmediate != 0);
    }

    return 0;
}
