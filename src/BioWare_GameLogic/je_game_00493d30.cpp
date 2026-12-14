// Function: je_game_00493d30
// Address:  0x00493d30 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:52.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493d30
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandSetCameraEffect (0x00493d30, 151 B) implements an NWScript VM command that applies a float-parameterized effect either to a specific object tracked on `CGameApp` or globally.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops two floats and an object ID from the VM stack; if the object ID is valid, stores the target object ID and second float parameter directly onto `g_pGameApp`, otherwise dispatches both float parameters to the global helper at 0x005d4bd0.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused), `nCommandId`, `nParameters` (cleaned via `ret 0x8`).
 * - `g_pGameApp + 0x9c` (`m_pVM`): `CVirtualMachine*`.
 * - `g_pGameApp + 0xec24` (`m_nTargetObjId`): stored when `nObjId != g_nInvalidObjId` (`0xffffffff`).
 * - `g_pGameApp + 0xec28` (`m_fTargetParam`): stored from the second popped float when `nObjId` is valid.
 * 
 * Algorithm & Side Effects:
 * 1. Pops `fParam1` (`StackPopFloat`), `fParam2` (`StackPopFloat`), and `nObjId` (`StackPopObject`); returns `-100` (`0xffffff9c`) if any pop fails.
 * 2. Compares `nObjId` against `g_nInvalidObjId` (`0x0075b394`). If valid, writes `g_pGameApp->m_nTargetObjId = nObjId` and `g_pGameApp->m_fTargetParam = fParam2` and returns `0`.
 * 3. Otherwise calls `SetGlobalCameraEffect(fParam1, fParam2)` (`0x005d4bd0`) and returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates a 12-byte stack frame (`sub esp, 0xc`) for `fParam2` (`[esp+0x4]`), `nObjId` (`[esp+0x8]`), and `fParam1` (`[esp+0xc]`), transferring `fParam2` to `g_pGameApp + 0xec28` via `fld`/`fstp`.
 */

extern "C" void SetGlobalCameraEffect(float fParam1, float fParam2);
extern unsigned int g_nInvalidObjId;

class CVirtualMachine {
public:
    int StackPopFloat(float* pValue);
    int StackPopObject(unsigned int* pObjId);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    unsigned char m_padA0[0xeb84];
    unsigned int m_nTargetObjId;
    float m_fTargetParam;
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraEffect(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCameraEffect(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    float fParam2;
    unsigned int nObjId;
    float fParam1;

    if (!pVM->StackPopFloat(&fParam1) || !pVM->StackPopFloat(&fParam2) || !pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    if (nObjId != g_nInvalidObjId) {
        g_pGameApp->m_nTargetObjId = nObjId;
        g_pGameApp->m_fTargetParam = fParam2;
        return 0;
    }

    SetGlobalCameraEffect(fParam1, fParam2);
    return 0;
}
