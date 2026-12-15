// Function: je_game_00492e80
// Address:  0x00492e80 (507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:46:36.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492e80
/*
 * Notes:
 * NWScript VM command handler `VirtualMachineCommands::ExecuteCommandSetCameraFacing(int nCommandId, int nParameters)` (507 B).
 * 
 * Parameters & VM stack popping:
 * - Initializes `fYaw`, `fDist`, `fPitch` to `-1.0f` and `nTransition` to `-1`, then pops `fYaw` from `g_pClientApp->m_pScriptVM` (+0x9c). If `nParameters > 1`, pops `fDist` and `fPitch`; if `nParameters > 3`, pops `nTransition`. Any stack pop failure returns `-100` (`0xffffff9c`).
 * - Converts `fYaw` from degrees to radians (`fYaw *= 0.01745329238474369f`).
 * 
 * Camera command dispatch & quirk:
 * - When `m_bValidObjectReport` (+0x4) == 1, constructs a local 12-byte `ExoString sCmd` (EH state 0) and fetches `CameraController* pCamera = g_pClientApp->GetGameWorld()->m_pCamera` (+0xa0 -> +0x124).
 * - If `pCamera` is non-null: for each parameter `!= -1.0f`, formats `"yaw %f"`, `"dist %f"`, and `"pitch %f"` via `__cdecl ExoString::Format` and passes `sCmd.CStr()` to `pCamera->ExecuteCommand` (vtable +0x70). Notably, the yaw branch overwrites `fYaw = 75.0f` before converting back (`fYaw * 57.29577951308232 - 90.0`), which constant-folds to `4207.183510086326`.
 * 
 * Codegen: inline `GetGameWorld()` aligns the `eax`/`ecx`/`edx` round-robin phase on the three `Format` calls.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString();
    ~ExoString();

    void __cdecl Format(const char* szFmt, ...);
    const char* CStr() const;
};

struct ScriptVM {
    int StackPopFloat(float* pFloat);
    int StackPopInteger(int32_t* pInt);
};

struct CameraController {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void ExecuteCommand(const char* szCommand);
};

struct GameWorld {
    uint8_t m_pad000[0x124];
    CameraController* m_pCamera;
};

struct ClientApp {
    uint8_t m_pad00[0x9c];
    ScriptVM* m_pScriptVM;
    GameWorld* m_pGameWorld;

    GameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern ClientApp* g_pClientApp;

struct VirtualMachineCommands {
    uint32_t m_pad00;
    uint32_t m_bValidObjectReport;

    int ExecuteCommandSetCameraFacing(int nCommandId, int nParameters);
};

int VirtualMachineCommands::ExecuteCommandSetCameraFacing(int nCommandId, int nParameters) {
    float fYaw = -1.0f;
    float fDist = -1.0f;
    float fPitch = -1.0f;
    int32_t nTransition = -1;

    ScriptVM* pVM = g_pClientApp->m_pScriptVM;
    if (!pVM->StackPopFloat(&fYaw)) {
        return -100;
    }

    if (nParameters > 1) {
        if (!pVM->StackPopFloat(&fDist)) {
            return -100;
        }
        if (!pVM->StackPopFloat(&fPitch)) {
            return -100;
        }
    }

    if (nParameters > 3) {
        if (!pVM->StackPopInteger(&nTransition)) {
            return -100;
        }
    }

    fYaw *= 0.01745329238474369f;

    if (m_bValidObjectReport == 1) {
        ExoString sCmd;
        CameraController* pCamera = g_pClientApp->GetGameWorld()->m_pCamera;
        if (pCamera) {
            if (fYaw != -1.0f) {
                fYaw = 75.0f;
                sCmd.Format("yaw %f", fYaw * 57.29577951308232 - 90.0);
                pCamera->ExecuteCommand(sCmd.CStr());
            }
            if (fDist != -1.0f) {
                sCmd.Format("dist %f", fDist);
                pCamera->ExecuteCommand(sCmd.CStr());
            }
            if (fPitch != -1.0f) {
                sCmd.Format("pitch %f", fPitch);
                pCamera->ExecuteCommand(sCmd.CStr());
            }
        }
    }

    return 0;
}
