// Function: je_game_0047eba0
// Address:  0x0047eba0 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:57:07.950Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047eba0
/*
 * Notes:
 * Subsystem & Role:
 * `CVirtualMachineCommands::ExecuteCommandSetRelation` (0x0047eba0, 243 bytes) is a `__thiscall` NWScript VM command handler in `BioWare_GameLogic.cpp`. It pops two object IDs and two integer parameters from the Aurora scripting virtual machine stack, resolves both objects to `CCreature*` instances, and applies the creature-to-creature relation/action call (0x004e2550) on the source creature.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`): `CVirtualMachineCommands*` (unused in body).
 * - `nCommandId` (`int32_t`, `[esp+0x4]`), `nParameters` (`int32_t`, `[esp+0x8]`): Standard 2-argument NWScript command dispatcher signature (`ret 0x8`).
 * - `g_pClientExoApp` (0x0076c924): `+0x9c` `m_pVirtualMachine` (`StackPopObject` at 0x00694ca0, `StackPopInteger` at 0x006948f0), `+0xa0` `m_pClientState` (`GetGameObjectByRef` at 0x00461950).
 * - `CGameObject`: vtable `+0x78` (slot 30) `AsCreature()` returning `CCreature*` (NULL if object is not a creature).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves `pVM = g_pClientExoApp->GetVirtualMachine()` and pops `oidSource`, `oidTarget` via `StackPopObject`, then `nParam1`, `nParam2` via `StackPopInteger`.
 * 2. Returns `-100` (`0xffffff9c`, VM stack error) if `!StackPopObject(&oidSource) || !StackPopObject(&oidTarget) || !StackPopInteger(&nParam1) || StackPopInteger(&nParam2)`. (Note the inverted polarity check `jne` on the fourth `StackPopInteger` call in the original binary.)
 * 3. Copies `oidSource` and `oidTarget` into local temporaries and resolves `pSource` and `pTarget` via `GetGameObjectByRef`.
 * 4. If both `pSource`, `pSource->AsCreature()`, `pTarget`, and `pTarget->AsCreature()` are non-NULL, invokes `pSource->AsCreature()->ApplyRelation(pTarget->AsCreature(), nParam1, nParam2)` (0x004e2550).
 * 5. Returns `0` (`VM_SUCCESS`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - The 24-byte stack frame (`sub esp, 0x18`) allocates six 4-byte locals: `oidSource` (`-0x18`), `oidSourceCopy` (`-0x14`), `oidTarget` (`-0x10`), `oidTargetCopy` (`-0x0c`), `nParam2` (`-0x08`), and `nParam1` (`-0x04`).
 * - Combining `GetClientState()` inline getter with explicit local copies `oidSourceCopy`/`oidTargetCopy` matches MSVC 7.1 `/O2` scheduling and register assignment verbatim (`81/81` instructions, `stack_delta = 0`).
 */

class CCreature {
public:
    void ApplyRelation(CCreature* pTarget, int32_t nValue1, int32_t nValue2);
};

class CGameObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual CCreature* AsCreature();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOutObjectId);
    int32_t StackPopInteger(int32_t* pOutValue);
};

class CClientState {
public:
    CGameObject* GetGameObjectByRef(uint32_t* pObjectId);
    CGameObject* GetGameObject(uint32_t oid) {
        return GetGameObjectByRef(&oid);
    }
};

class CClientExoApp {
public:
    uint8_t          m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientState*    m_pClientState;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientState* GetClientState() { return m_pClientState; }
};

extern CClientExoApp* g_pClientExoApp;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetRelation(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandSetRelation(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pClientExoApp->GetVirtualMachine();

    uint32_t oidSource;
    uint32_t oidTarget;
    int32_t nParam2;
    int32_t nParam1;

    if (!pVM->StackPopObject(&oidSource) ||
        !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nParam1) ||
        pVM->StackPopInteger(&nParam2)) {
        return -100;
    }

    uint32_t oidSourceCopy = oidSource;
    CGameObject* pSource = g_pClientExoApp->GetClientState()->GetGameObjectByRef(&oidSourceCopy);
    uint32_t oidTargetCopy = oidTarget;
    CGameObject* pTarget = g_pClientExoApp->GetClientState()->GetGameObjectByRef(&oidTargetCopy);

    if (pSource != 0 && pSource->AsCreature() != 0 &&
        pTarget != 0 && pTarget->AsCreature() != 0) {
        pSource->AsCreature()->ApplyRelation(pTarget->AsCreature(), nParam1, nParam2);
    }

    return 0;
}
