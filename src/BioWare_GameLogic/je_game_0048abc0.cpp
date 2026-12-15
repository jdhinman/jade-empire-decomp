// Function: je_game_0048abc0
// Address:  0x0048abc0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:31:43.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048abc0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetCameraFloat (BioWare_GameLogic.cpp) is an NWScript virtual machine command handler that queries a floating-point parameter from the active area's camera/controller interface and pushes the result onto the script VM stack.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CVirtualMachineCommands` command dispatcher instance.
 * - `nCommandId`, `nNumParameters` (`int32_t`, 8 bytes stack args, unused): Standard BioWare NWScript command handler signature (`ret 0x8`).
 * - `g_pAppManager` (`0x0076c924`): Global application manager pointer; offset `0x9c` holds `CVirtualMachine*`, and offset `0xa0` holds `CGameWorldManager*`.
 * - `CGameAreaObject` (returned by `0x004246d0`): Offset `0x1c8` holds a polymorphic interface pointer whose vtable slot 45 (offset `0xb4`) returns a `float` in x87 `ST(0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `g_pAppManager->m_pVirtualMachine` in `esi` and retrieves the active area object via `m_pWorldManager->GetActiveArea()`.
 * 2. Calls the virtual float getter at vtable offset `0xb4` through the inline `GetCamera()` accessor, storing the returned x87 float into a 4-byte stack temporary.
 * 3. Pushes the float onto the VM stack via `CVirtualMachine::StackPushFloat` (`0x006949c0`).
 * 4. Returns `0` on success or `-99` (`0xffffff9d`, VM stack error code) on failure using branchless `neg/sbb/and/add` arithmetic.
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` (`ret 0x8`). Using an inline `GetCamera()` getter reproduces the direct `mov ecx, [eax+0x1c8]; mov eax, [ecx]; call [eax+0xb4]` sequence without an extra register move.
 */

#include "je_common.h"

class CGameCameraInterface {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual void Method33();
    virtual void Method34();
    virtual void Method35();
    virtual void Method36();
    virtual void Method37();
    virtual void Method38();
    virtual void Method39();
    virtual void Method40();
    virtual void Method41();
    virtual void Method42();
    virtual void Method43();
    virtual void Method44();
    virtual float GetFloatParameter();
};

class CGameAreaObject {
public:
    uint8_t m_pad00[0x1c8];
    CGameCameraInterface* m_pCamera;

    CGameCameraInterface* GetCamera() { return m_pCamera; }
};

class CGameWorldManager {
public:
    CGameAreaObject* GetActiveArea();
};

class CVirtualMachine {
public:
    int32_t StackPushFloat(float fValue);
};

class CGameAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorldManager* m_pWorldManager;
};

extern CGameAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetCameraFloat(int32_t nCommandId, int32_t nNumParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandGetCameraFloat(int32_t nCommandId, int32_t nNumParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fValue = g_pAppManager->m_pWorldManager->GetActiveArea()->GetCamera()->GetFloatParameter();
    return pVM->StackPushFloat(fValue) ? 0 : -99;
}
