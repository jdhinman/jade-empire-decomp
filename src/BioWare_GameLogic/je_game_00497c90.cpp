// Function: je_game_00497c90
// Address:  0x00497c90 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:13:09.387Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497c90
/*
 * Notes:
 * CScriptCommandHandler::ExecuteAngleVectorCmd (340 bytes) implements two Aurora NWScript virtual-machine commands: `VectorToAngle` (`0x91`) and `AngleToVector` (`0x90`).
 * 
 * Parameters and subsystem layout:
 * - `g_pAppManager->m_pVirtualMachine` (`+0x9c`): `CVirtualMachine*` used for popping arguments and pushing return values on the script VM stack.
 * - `nCommandId` (`int`, `[esp+0x4]`): VM opcode (`0x91` = `VectorToAngle`, `0x90` = `AngleToVector`).
 * - `nNumParams` (`int`, `[esp+0x8]`): unused script parameter count.
 * 
 * Algorithm and side effects:
 * - Command `0x91` (`VectorToAngle`):
 *   1. Pops a `CVector3` via `StackPopVector(&vInput)` (returning `-100` / `0xffffff9c` on stack underflow).
 *   2. Normalizes `vInput` via `NormalizeVector(vInput)`.
 *   3. Computes `fAngle = (float)acos(vInput.x)`. If `vInput.y < 0.0f`, reflects via `fAngle = 360.0f - fAngle`.
 *   4. Pushes `fAngle` via `StackPushFloat(fAngle)` (returning `-99` / `0xffffff9d` on failure).
 * - Command `0x90` (`AngleToVector`):
 *   1. Pops a `float` angle in degrees via `StackPopFloat(&fAngle)` (returning `-100` on failure).
 *   2. Converts to radians (`fAngle * 0.01745329f`), sets `vResult = (cos(fRad), sin(fRad), 0.0f)`, and pushes it by value via `StackPushVector(vResult)` (returning `-99` on failure).
 * - Returns `0` on success (or for unrecognized command IDs).
 * 
 * Compiler codegen details:
 * - With `/Oi`, MSVC 7.1 emits `_CIacos` (`call`) for `acos` and inline x87 `fcos`/`fsin` instructions for `cos`/`sin`, while zero-initializing `CVector3` via default constructor.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CVirtualMachine {
    int StackPopVector(CVector3* pOut);
    int StackPushFloat(float fVal);
    int StackPopFloat(float* pOut);
    int StackPushVector(CVector3 vVal);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

extern "C" {
    CVector3 __cdecl NormalizeVector(const CVector3& v);
}

struct CScriptCommandHandler {
    int ExecuteAngleVectorCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteAngleVectorCmd(int nCommandId, int nNumParams) {
    (void)nNumParams;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (nCommandId == 0x91) {
        CVector3 vInput;
        if (!pVM->StackPopVector(&vInput)) {
            return -100;
        }
        vInput = NormalizeVector(vInput);
        float fAngle = (float)acos(vInput.x);
        if (vInput.y < 0.0f) {
            fAngle = 360.0f - fAngle;
        }
        if (!pVM->StackPushFloat(fAngle)) {
            return -99;
        }
    } else if (nCommandId == 0x90) {
        CVector3 vResult;
        float fAngle;
        if (!pVM->StackPopFloat(&fAngle)) {
            return -100;
        }
        float fRad = fAngle * 0.01745329f;
        vResult.x = (float)cos(fRad);
        vResult.y = (float)sin(fRad);
        vResult.z = 0.0f;
        if (!pVM->StackPushVector(vResult)) {
            return -99;
        }
    }

    return 0;
}
