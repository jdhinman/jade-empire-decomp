// Function: je_game_00485bd0
// Address:  0x00485bd0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:17.032Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485bd0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandGetCreatureFlag (0x00485bd0, 151 B) implements an NWScript VM command (command ID `0x32`) that queries a virtual integer state flag on a creature object.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops a target object ID from the VM stack, resolves the object, verifies that `nCommandId == 0x32` and that the object casts to a creature, calls virtual method `+0xe0` on the creature, and pushes the resulting integer onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused).
 * - `nCommandId` (`[esp+0x18]`): compared against `0x32` before querying the creature.
 * - `nParameters`: unused stack parameter cleaned via `ret 0x8`.
 * - `CGameObject::AsCreature()` (vtable `+0x18`), `CNWSCreature::GetCombatFlag()` (vtable `+0xe0`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nObjId` via `StackPopObject`; returns `-100` (`0xffffff9c`) immediately on failure.
 * 2. Resolves `pObj = g_pGameApp->m_pWorld->GetObjectById(&nLookupId)`.
 * 3. If `pObj != 0 && nCommandId == 0x32`, calls `pObj->AsCreature()`; if non-null, sets `nResult = pObj->AsCreature()->GetCombatFlag()`, else `0`.
 * 4. Pushes `nResult` via `StackPushInteger` and returns `0` on success or `-99` (`0xffffff9d`) on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push esi` after the early `-100` return, uses `sub esp, 0x8` for `nObjId` and `nLookupId`, and emits branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` for the return code.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPushInteger(int nValue);
};

class CNWSCreature {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual int GetCombatFlag();
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02();
    virtual void VFunc03(); virtual void VFunc04(); virtual void VFunc05();
    virtual CNWSCreature* AsCreature();
};

struct CWorldManager {
    CGameObject* GetObjectById(unsigned int* pObjId);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CWorldManager* m_pWorld;
    inline CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandGetCreatureFlag(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureFlag(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int nResult = 0;
    unsigned int nObjId;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    unsigned int nLookupId = nObjId;
    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(&nLookupId);
    if (pObj != 0 && nCommandId == 0x32) {
        if (pObj->AsCreature() != 0) {
            nResult = pObj->AsCreature()->GetCombatFlag();
        } else {
            nResult = 0;
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
