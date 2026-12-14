// Function: je_game_00483670
// Address:  0x00483670 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:15:24.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483670
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetFacing`). Pops an object ID from the VM stack, resolves the corresponding `CGameObject`, verifies it is a positioned world object (vtable slot 23 at `+0x5C`), computes its 2D heading angle in degrees in `[0, 360)` via `atan2(vOrient.y, vOrient.x) * (180/PI)`, and pushes the facing float (or `-1.0f` on invalid object) onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, unused): `CNWVirtualMachineCommands` instance.
 * - `nCommandId`, `nParameters`: unused stack arguments (`ret 0x8`).
 * - `g_pAppManager` (`0x76C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` at `0x694CA0`, `StackPushFloat` at `0x6949C0`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray` (`GetGameObject` at `0x4610B0`, returns `g_nObjectArraySuccess` at `0x6E8470`).
 * - `CGameObject`: vtable `+0x5C` (`AsPositionedObject`), `GetOrientation()` at `0x412410`.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs `vOrient(0,0,0)` and `fFacing = -1.0f`. Pops `oidObject` from `pVM` (returning `-100` on failure).
 * 2. Looks up `pObj` via `pArray->GetGameObject(&oidTmp, &pObj)`. If status equals `g_nObjectArraySuccess`, `pObj != NULL`, and `pObj->AsPositionedObject() != NULL`:
 *    - Reads `vOrient = pObj->GetOrientation()`, zeroes `vOrient.z = 0.0f`, calls `VectorNormalize(vOrient)` (`0x5C0B50`, discarding its by-value return temporary), computes `fFacing = (float)atan2(vOrient.y, vOrient.x) * 57.29578f`, and adds `360.0f` if `fFacing < 0.0f`.
 * 3. Pushes `fFacing` via `pVM->StackPushFloat`, returning `0` or `-99` (`0xFFFFFF9D`).
 * 
 * Compiler Codegen Details:
 * - MSVC `/Oi` emits inline `fpatan`, allocates `0x28` stack bytes (including the 12-byte sret temporary for the discarded `VectorNormalize(vOrient)` call), and schedules `add esp, 8` between `fld vOrient.x` and `fpatan`.
 */

#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern Vector3 VectorNormalize(const Vector3& v);

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual CGameObject* AsPositionedObject();

    const Vector3& GetOrientation();
};

class CGameObjectArray {
public:
    unsigned char GetGameObject(unsigned int* pObjectId, CGameObject** ppOutObj);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPushFloat(float fValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;
extern unsigned char g_nObjectArraySuccess;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetFacing(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetFacing(int nCommandId, int nParameters) {
    Vector3 vOrient;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fFacing = -1.0f;
    unsigned int oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    unsigned int oidTmp = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj;
    if (pArray->GetGameObject(&oidTmp, &pObj) == g_nObjectArraySuccess &&
        pObj != 0 &&
        pObj->AsPositionedObject() != 0) {
        vOrient = pObj->GetOrientation();
        vOrient.z = 0.0f;
        VectorNormalize(vOrient);
        fFacing = (float)atan2(vOrient.y, vOrient.x) * 57.29578f;
        if (fFacing < 0.0f) {
            fFacing += 360.0f;
        }
    }
    if (!pVM->StackPushFloat(fFacing)) {
        return -99;
    }
    return 0;
}
