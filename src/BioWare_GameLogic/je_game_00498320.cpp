// Function: je_game_00498320
// Address:  0x00498320 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:10:17.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498320
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandCameraEffect (VA 0x00498320, 265 bytes) is an Aurora NWScript virtual machine command handler (__thiscall, `ret 0x8`) that pops 3 or 5 script parameters and forwards a camera/visual effect request to the client camera controller when active clients exist.
 * 
 * Parameters & Key Offsets:
 * - `nCommandId` (`[esp+0x4]`): NWScript command opcode (unused within the body).
 * - `nParameters` (`[esp+0x8]`): argument count supplied by the script call (3 for compact form, 5 for full form).
 * - `g_pAppManager` (0x0076c924):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` 0x00694ca0, `StackPopFloat` 0x00694970, `StackPopInteger` 0x006948f0)
 *   - `+0xa0`: `CClientExoApp* m_pClientExoApp` (`+0x1ec`: `uint32_t m_nActiveClientCount`, `GetCameraController()` 0x004248e0)
 * - `CCameraController::ApplyCameraEffect` (0x00419bc0): takes `(SObjectId oidTarget, float fParam1, float fParam2, int32_t nInt1, int32_t bFlag)`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes optional parameters (`fParam2 = 0.0f`, `bFlag = 0`, `nInt1 = 0`).
 * 2. If `nParameters == 3`, pops `oidTarget`, `fParam1`, and `bFlag`; otherwise pops `oidTarget`, `fParam1`, `fParam2`, `nInt1`, and `bFlag`. Any stack underflow/type failure returns `-100` (`0xffffff9c`).
 * 3. If `m_nActiveClientCount > 0` (unsigned comparison), invokes `GetCameraController()->ApplyCameraEffect(oidTarget, fParam1, fParam2, nInt1, bFlag != 0)` and returns `0`.
 * 
 * Compiler Codegen Notes:
 * - Giving `SObjectId` a user-defined copy constructor produces MSVC 7.1's exact 4-byte by-value struct argument copy (`push ecx; mov eax, esp; mov DWORD PTR [eax], edx`).
 * - Passing `bFlag != 0` to an `int32_t` parameter emits `xor ecx, ecx; cmp [esp+0x4], ecx; setne cl; push ecx`.
 * - Using `CAppManager::GetClientExoApp()` as an inline getter aligns the `eax/ecx/edx` scratch register phase at `L61..L83`, and chaining the 5-arg pops with `||` shares the single `-100` error epilogue at `L30`, matching all 85 instructions.
 */

#include "je_common.h"

struct SObjectId {
    uint32_t m_nId;
    SObjectId() {}
    SObjectId(const SObjectId& r) : m_nId(r.m_nId) {}
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOutValue);
    int32_t StackPopFloat(float* pOutValue);
    int32_t StackPopObject(SObjectId* pOutObjectId);
};

struct CCameraController {
    void ApplyCameraEffect(SObjectId oidTarget, float fParam1, float fParam2, int32_t nInt1, int32_t bFlag);
};

struct CClientExoApp {
    uint8_t m_pad00[0x1ec];
    uint32_t m_nActiveClientCount;

    CCameraController* GetCameraController();
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

struct CNWSVirtualMachineCommands {
    int32_t ExecuteCommandCameraEffect(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWSVirtualMachineCommands::ExecuteCommandCameraEffect(int32_t nCommandId, int32_t nParameters) {
    SObjectId oidTarget;
    float fParam1;
    float fParam2 = 0.0f;
    int32_t bFlag = 0;
    int32_t nInt1 = 0;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (nParameters == 3) {
        if (!pVM->StackPopObject(&oidTarget)) {
            return -100;
        }
        if (!pVM->StackPopFloat(&fParam1)) {
            return -100;
        }
        if (!pVM->StackPopInteger(&bFlag)) {
            return -100;
        }
    } else {
        if (!pVM->StackPopObject(&oidTarget) ||
            !pVM->StackPopFloat(&fParam1) ||
            !pVM->StackPopFloat(&fParam2) ||
            !pVM->StackPopInteger(&nInt1) ||
            !pVM->StackPopInteger(&bFlag)) {
            return -100;
        }
    }

    if (g_pAppManager->GetClientExoApp()->m_nActiveClientCount > 0) {
        g_pAppManager->GetClientExoApp()->GetCameraController()->ApplyCameraEffect(
            oidTarget, fParam1, fParam2, nInt1, bFlag != 0);
    }

    return 0;
}
