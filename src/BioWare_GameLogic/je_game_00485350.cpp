// Function: je_game_00485350
// Address:  0x00485350 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:19:27.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485350
/*
 * Notes:
 * Subsystem & Role:
 * `CVirtualMachineCommands::ExecuteCommandGetCreatureValue(int nCommandId, int nParameters)` (VA `0x00485350`, 97 bytes, `BioWare_GameLogic.cpp`) is an NWScript virtual machine command handler that queries an integer field at offset `+0x704` on the currently executing script's owner creature and pushes the value onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CVirtualMachineCommands*`. Holds `uint32_t m_oidObjectRunScript` at offset `+0x08` (the `OBJECT_SELF` object ID for the active script).
 * - `nCommandId` (`[esp+4]`) and `nParameters` (`[esp+8]`): standard NWScript VM handler parameters (unused here; cleaned via `ret 0x8`).
 * - Global `g_pAppManager` (`0x0076c924`): `CAppManager*` holding `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CGameObjectArray* m_pObjectArray` at `+0xa0`.
 * - `CGameObject`: virtual `AsGameCreature()` at vtable offset `+0x18` (slot 6) returns `CGameCreature*` or `NULL` if the object is not a creature.
 * - `CGameCreature`: holds the queried `int` field at offset `+0x704`.
 * 
 * Algorithm & Edge Cases:
 * 1. Copies `m_oidObjectRunScript` to a local `uint32_t` and resolves `CGameObject* pObject` via `CGameObjectArray::GetGameObject(uint32_t&)` (`0x00461950`).
 * 2. Initializes `nResult = 0`. If `pObject` is non-null and `pObject->AsGameCreature()` is non-null, invokes `pObject->AsGameCreature()` again and reads `m_nCreatureValue` at `+0x704`.
 * 3. Pushes `nResult` onto the VM stack via `CVirtualMachine::StackPushInteger(int)` (`0x00694940`). Returns `0` (`VM_ERROR_NONE`) on success or `-99` (`0xffffff9d`, VM stack overflow error) on failure.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2):
 * - Accessing `m_pObjectArray` through the inline getter `CAppManager::GetObjectArray()` reproduces the exact prologue scheduling (`mov DWORD PTR [esp+0x8], ecx` before `push edi`, plus `mov eax, DWORD PTR [eax+0xa0]; ...; mov ecx, eax`).
 * - `return pVM->StackPushInteger(nResult) ? 0 : -99;` compiles to the branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` epilogue.
 */

#include "je_common.h"

class CGameCreature {
public:
    unsigned char m_pad00[0x704];
    int m_nCreatureValue;
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual CGameCreature* AsGameCreature();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(uint32_t& oidObject);
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_oidObjectRunScript;

    int ExecuteCommandGetCreatureValue(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetCreatureValue(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidObject = m_oidObjectRunScript;
    int nResult = 0;
    CGameObject* pObject = g_pAppManager->GetObjectArray()->GetGameObject(oidObject);
    if (pObject != 0 && pObject->AsGameCreature() != 0) {
        nResult = pObject->AsGameCreature()->m_nCreatureValue;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
