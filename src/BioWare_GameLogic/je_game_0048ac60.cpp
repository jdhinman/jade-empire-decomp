// Function: je_game_0048ac60
// Address:  0x0048ac60 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:31:53.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ac60
/*
 * Notes:
 * Role and subsystem:
 * NWScript virtual machine command handler `CNWVirtualMachineCommands::ExecuteCommandGetAreaFloatValue` (BioWare_GameLogic.cpp). Queries a floating-point state value from the active module's controller and pushes it onto the NWScript VM stack.
 * 
 * Parameters and return value (`__thiscall`, `ret 0x8`):
 * - `nCommandId` (esp+0x04, `int`): NWScript command opcode identifier (unused in body).
 * - `nParameters` (esp+0x08, `int`): Parameter count from the script dispatcher (unused in body).
 * - Returns `0` (`VM_ERROR_NONE`) if `StackPushFloat` succeeds, or `-99` (`0xFFFFFF9D`, `VM_ERROR_STACK_OVERFLOW`) if pushing fails.
 * 
 * Struct offsets and callees:
 * - `g_pAppManager` (0x0076c924): Global `CAppManager*` singleton.
 *   - +0x9C: `CVirtualMachine* m_pVirtualMachine` — `StackPushFloat(float)` (0x006949c0).
 *   - +0xA0: `CServerExoApp* m_pServerExoApp` — `GetActiveModule()` (0x004246d0).
 * - `CGameModule`:
 *   - +0x1C8: `CAreaStateController* m_pAreaController` — virtual slot 44 (`+0xB0`, `float GetFloatValue()`).
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) caches `m_pVirtualMachine` in `esi` across the module/controller calls, invokes `GetAreaController()` inline so `ecx` is loaded directly from `[eax+0x1c8]` (`mov ecx,[eax+0x1c8]; mov eax,[ecx]; call [eax+0xb0]`), spills the x87 return value to `[esp+0x4]` via `fstp`, pushes it via `mov ecx,[esp+0x4]; push ecx`, and lowers `if (!pVM->StackPushFloat(fValue)) return -99; return 0;` branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

class CVirtualMachine
{
public:
    int StackPushFloat(float fValue);
};

class CAreaStateController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual float GetFloatValue();
};

class CGameModule
{
public:
    unsigned char m_pad00[0x1C8];
    CAreaStateController* m_pAreaController;

    CAreaStateController* GetAreaController() { return m_pAreaController; }
};

class CServerExoApp
{
public:
    CGameModule* GetActiveModule();
};

class CAppManager
{
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands
{
public:
    int ExecuteCommandGetAreaFloatValue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetAreaFloatValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fValue = g_pAppManager->m_pServerExoApp->GetActiveModule()->GetAreaController()->GetFloatValue();
    if (!pVM->StackPushFloat(fValue))
    {
        return -99;
    }
    return 0;
}
