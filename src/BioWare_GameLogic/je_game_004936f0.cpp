// Function: je_game_004936f0
// Address:  0x004936f0 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:36:30.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004936f0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandSetCreatureModeFlag (0x004936f0, 153 B) implements an NWScript VM command that sets an integer state flag on a non-player creature object.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops a target object ID and an integer value from the VM stack, resolves the object, verifies that it is a creature (`AsCreature() != 0`) and not excluded by vtable check `+0x28` (`AsPlayer() == 0`), and invokes `CNWSCreature::SetCreatureModeFlag(int)` at 0x004b87f0.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused), `nCommandId`, `nParameters` (cleaned via `ret 0x8`).
 * - `g_pGameApp + 0x9c` (`m_pVM`): `CVirtualMachine*`.
 * - `g_pGameApp + 0xa0` (`m_pWorld`): `CWorldManager*`.
 * - `CGameObject::AsCreature()` (vtable `+0x18`), `CGameObject::AsPlayer()` (vtable `+0x28`).
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes `nValue = 0`, then pops `nObjId` (`StackPopObject`) and `nValue` (`StackPopInteger`); returns `-100` (`0xffffff9c`) if either pop fails.
 * 2. Resolves `pObj = g_pGameApp->m_pWorld->GetObjectById(&nLookupId)`.
 * 3. If `pObj != 0 && pObj->AsCreature() != 0 && pObj->AsPlayer() == 0`, calls `pObj->AsCreature()->SetCreatureModeFlag(nValue)`.
 * 4. Returns `0` (`xor eax, eax`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates a 12-byte stack frame (`sub esp, 0xc`) for `nValue` (`[esp+0x4]`), `nObjId` (`[esp+0x8]`), and `nLookupId` (`[esp+0xc]`), emitting an inline `-100` early return block right after the pop checks.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPopInteger(int* pValue);
};

class CNWSCreature {
public:
    void SetCreatureModeFlag(int nValue);
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02();
    virtual void VFunc03(); virtual void VFunc04(); virtual void VFunc05();
    virtual CNWSCreature* AsCreature();
    virtual void VFunc07(); virtual void VFunc08(); virtual void VFunc09();
    virtual void* AsPlayer();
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
    int ExecuteCommandSetCreatureModeFlag(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCreatureModeFlag(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int nValue = 0;
    unsigned int nObjId;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    unsigned int nLookupId = nObjId;
    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(&nLookupId);
    if (pObj != 0 && pObj->AsCreature() != 0 && pObj->AsPlayer() == 0) {
        pObj->AsCreature()->SetCreatureModeFlag(nValue);
    }

    return 0;
}
