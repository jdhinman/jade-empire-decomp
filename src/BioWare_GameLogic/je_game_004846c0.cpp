// Function: je_game_004846c0
// Address:  0x004846c0 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:51:45.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004846c0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetCameraMode (0x004846c0, 310 bytes) implements the Aurora NWScript VM command handler that switches the active game camera mode with optional target objects and parameters.
 * 
 * Parameters & Key Struct Offsets:
 * - nCommandId (int32_t, arg1): script command identifier (unused internally).
 * - nNumArgs (int32_t, arg2): script argument count controlling which parameter overload is popped (1, 4, or 5 arguments).
 * - g_pAppManager->m_pVM (+0x9c): CVirtualMachine instance used to pop integer (0x6948f0) and object-ID (0x694ca0) arguments.
 * - g_pAppManager->m_pWorld (+0xa0): CGameWorld queried via GetCamera() (0x424700) for the active CGameCamera.
 * - g_InvalidObjectId (0x6e832c): default sentinel value (-1) for idTarget1 and idTarget2.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves pVM and pCamera, initializing idTarget1 and idTarget2 to g_InvalidObjectId and nParam4 / nParam5 to 0.
 * 2. Pops arguments according to nNumArgs:
 *    - 4 args: pops nMode (int), idTarget1 (CObjectId), idTarget2 (CObjectId), nParam4 (int).
 *    - 5 args: pops nMode, idTarget1, idTarget2, nParam4, and nParam5 (int).
 *    - Otherwise: pops only nMode.
 *    Any failed stack pop immediately returns -100 (0xffffff9c, VM stack underflow/type error).
 * 3. If pCamera is non-NULL, invokes pCamera->SetMode(nMode, nParam5, idTarget1, idTarget2, nParam4) (0x4f1c30) and returns 0.
 * 
 * Compiler Codegen Notes:
 * Defining a user-written copy constructor on CObjectId reproduces MSVC 7.1's non-POD pass-by-value calling sequence (push ecx; mov eax, esp; mov DWORD PTR [eax], reg) for both idTarget1 and idTarget2. Declaring the five locals in the exact order nMode, idTarget1, idTarget2, nParam5, nParam4 aligns all 0x14 bytes of stack slots identically, and the 4-arg and else branches naturally tail-merge on the final StackPopInteger call.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

struct CObjectId {
    uint32_t m_nValue;
    CObjectId() {}
    CObjectId(const CObjectId& rOther) : m_nValue(rOther.m_nValue) {}
};

extern CObjectId g_InvalidObjectId;

class CGameCamera {
public:
    void SetMode(int32_t nMode, int32_t nParam5, CObjectId idTarget1, CObjectId idTarget2, int32_t nParam4);
};

class CGameWorld {
public:
    CGameCamera* GetCamera();
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopObject(CObjectId* pObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVM;
    CGameWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetCameraMode(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CVirtualMachineCommands::ExecuteCommandSetCameraMode(int32_t nCommandId, int32_t nNumArgs) {
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    CGameCamera* pCamera = g_pAppManager->m_pWorld->GetCamera();

    int32_t nMode;
    CObjectId idTarget1 = g_InvalidObjectId;
    CObjectId idTarget2 = g_InvalidObjectId;
    int32_t nParam5 = 0;
    int32_t nParam4 = 0;

    if (nNumArgs == 4) {
        if (!pVM->StackPopInteger(&nMode)) {
            return -100;
        }
        if (!pVM->StackPopObject(&idTarget1)) {
            return -100;
        }
        if (!pVM->StackPopObject(&idTarget2)) {
            return -100;
        }
        if (!pVM->StackPopInteger(&nParam4)) {
            return -100;
        }
    } else if (nNumArgs == 5) {
        if (!pVM->StackPopInteger(&nMode)) {
            return -100;
        }
        if (!pVM->StackPopObject(&idTarget1)) {
            return -100;
        }
        if (!pVM->StackPopObject(&idTarget2)) {
            return -100;
        }
        if (!pVM->StackPopInteger(&nParam4)) {
            return -100;
        }
        if (!pVM->StackPopInteger(&nParam5)) {
            return -100;
        }
    } else {
        if (!pVM->StackPopInteger(&nMode)) {
            return -100;
        }
    }

    if (pCamera != 0) {
        pCamera->SetMode(nMode, nParam5, idTarget1, idTarget2, nParam4);
    }
    return 0;
}
