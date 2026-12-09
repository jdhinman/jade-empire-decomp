// Function: je_game_00499010
// Address:  0x00499010 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:49:11.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499010
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetCameraParamB (0x00499010) implements an NWScript VM command that pops two float parameters and one or two boolean integer flags from the script stack and forwards them to the active camera controller's SetCameraParamB (0x41a580).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`): `CNWVirtualMachineCommands*`; `nCmdId` (`[esp+0x4]`) is unused and `nNumParams` (`[esp+0x8]`) controls whether the optional 4th parameter (`nFlag2`) is popped.
 * - `g_pGameApp` (`0x76c924`): exposes `CVirtualMachine* m_pVirtualMachine` at `+0x9C` (cached in `esi`) and `CGameObjectManager* m_pObjMgr` at `+0xA0`.
 * - `CGameObjectManager`: stores `unsigned int m_nAreaCount` at `+0x1EC` and exposes `GetCameraController()` (`0x4248e0`).
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nFlag1 = 0` and `nFlag2 = 0` in the 0x10-byte stack frame.
 * 2. Pops `fVal1` (`0x694970`), `fVal2` (`0x694970`), and `nFlag1` (`0x6948f0`), returning `-100` (`0xffffff9c`) on any failure.
 * 3. If `nNumParams == 4`, also pops `nFlag2` (`0x6948f0`), returning `-100` on failure.
 * 4. When `g_pGameApp->m_pObjMgr->m_nAreaCount > 0`, obtains the camera controller via `GetCameraController()` and invokes `SetCameraParamB(fVal1, fVal2, nFlag1 != 0, nFlag2 != 0)`.
 * 5. Returns `0` (success).
 * 
 * Edge Cases and Compiler Details:
 * - Passing `nFlag1 != 0` and `nFlag2 != 0` to `int` parameters causes MSVC 7.1 to zero-extend both boolean conversions via `xor eax, eax; cmp [esp+0x4], eax; setne al` and `xor edx, edx; cmp [esp+0x8], edx; setne dl`, matching all 59 instructions identically.
 */

struct CCameraController {
    void SetCameraParamB(float fVal1, float fVal2, int bFlag1, int bFlag2);
};

struct CGameObjectManager {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nAreaCount;

    CCameraController* GetCameraController();
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
    int StackPopFloat(float* pOutVal);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraParamB(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCameraParamB(int nCmdId, int nNumParams) {
    float fVal1;
    float fVal2;
    int nFlag1 = 0;
    int nFlag2 = 0;

    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    if (!pVM->StackPopFloat(&fVal1) || !pVM->StackPopFloat(&fVal2) || !pVM->StackPopInteger(&nFlag1)) {
        return -100;
    }

    if (nNumParams == 4) {
        if (!pVM->StackPopInteger(&nFlag2)) {
            return -100;
        }
    }

    if (g_pGameApp->m_pObjMgr->m_nAreaCount > 0) {
        g_pGameApp->m_pObjMgr->GetCameraController()->SetCameraParamB(fVal1, fVal2, nFlag1 != 0, nFlag2 != 0);
    }

    return 0;
}
