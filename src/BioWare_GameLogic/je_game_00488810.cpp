// Function: je_game_00488810
// Address:  0x00488810 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:53:49.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488810
/*
 * Notes:
 * `CNWSVirtualMachineCommands::ExecuteCommandGetCreatureStat` (VA `0x00488810`, 135 bytes, `BioWare_GameLogic.cpp`) implements an NWScript virtual machine command that queries creature stat/attribute index `0x5A` (90) for a target object and pushes the resulting integer onto the VM stack.
 * 
 * ### Parameters & Stack Frame
 * - ABI: `__thiscall` (2 unused command dispatch args `nCommandId`, `nParameters`, returning via `ret 0x8`, 8-byte local stack frame for `oidObject` and temporary `CObjectId`).
 * - Reads `g_pAppManager` (`0x76c924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (cached in `ebx`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray`.
 * 
 * ### Algorithm & Edge Cases
 * 1. Initializes `int nResult = -1` (default sentinel value if the object is missing or lacks the stat).
 * 2. Pops `unsigned int oidObject` via `CVirtualMachine::StackPopObject` (`0x694ca0`). If the pop fails, returns `-100` (`0xFFFFFF9C`, VM stack underflow) via an inline early-return epilogue.
 * 3. Wraps `oidObject` in a 4-byte `CObjectId` and resolves `CNWSCreature* pCreature` through `CGameObjectArray::GetCreature` (`0x4611b0`).
 * 4. If `pCreature != nullptr` and `pCreature->HasCreatureStat(0x5A)` (`0x4b81f0`) returns non-zero, assigns `nResult = pCreature->GetCreatureStat(0x5A)` (`0x4b8210`).
 * 5. Pushes `nResult` onto the VM stack via `CVirtualMachine::StackPushInteger` (`0x694940`), returning `0` (`VM_SUCCESS`) on success or `-99` (`0xFFFFFF9D`, VM stack overflow) on failure.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy`: `nResult = -1` initializes via `or edi, 0xffffffff`, `esi` is pushed lazily only on the non-underflow path, and the final ternary `StackPushInteger(nResult) ? 0 : -99` lowers into the branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` sequence.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
    CObjectId(const CObjectId& rOther) : m_nId(rOther.m_nId) {}
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
    int StackPopObject(unsigned int* pObjectId);
};

class CNWSCreature {
public:
    int HasCreatureStat(int nStatId);
    int GetCreatureStat(int nStatId);
};

class CGameObjectArray {
public:
    CNWSCreature* GetCreature(const CObjectId& rObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandGetCreatureStat(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureStat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidObject;
    int nResult = -1;

    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    CObjectId oid(oidObject);
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CNWSCreature* pCreature = pArray->GetCreature(oid);
    if (pCreature && pCreature->HasCreatureStat(0x5A)) {
        nResult = pCreature->GetCreatureStat(0x5A);
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
