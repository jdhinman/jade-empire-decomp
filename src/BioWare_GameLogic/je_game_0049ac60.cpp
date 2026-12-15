// Function: je_game_0049ac60
// Address:  0x0049ac60 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:37:16.515Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049ac60
/*
 * Notes:
 * Role & Subsystem:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandSetAnimTarget`) in Jade Empire: Special Edition's game logic subsystem (`BioWare_GameLogic.cpp`, VA 0x0049ac60, 186 bytes). Pops two object IDs from the NWScript VM stack, resolves the first object as a creature with an active animation controller, and assigns the second object ID as its animation target.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, unused): `CNWVirtualMachineCommands` dispatcher instance.
 * - `nCommandId`, `nNumParams` (`int`, `int`, 8 bytes callee-popped via `ret 0x8`): standard NWScript command handler arguments.
 * - `g_pAppManager` (VA 0x0076c924): global application manager pointer with:
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` at VA 0x00694ca0).
 *   - `+0xa0`: `CGameObjectArray* m_pObjectArray` (`GetGameObject` at VA 0x00461950).
 * - `CGameObject`: vtable slot 9 (`+0x24`) returns `CGameCreature*` (or `NULL` if the object is not a creature).
 * - `CGameCreature`: offset `+0x1b8` holds `CAnimationController* m_pAnimController` (`SetTargetObject` at VA 0x004fd6e0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `oidObject = 0xFFFFFFFF`, `oidTarget = 0xFFFFFFFF`, and `nError = 0`.
 * 2. Pops `oidObject` and `oidTarget` via `g_pAppManager->GetVM()->StackPopObject(...)`. If either pop fails, sets `nError = -100` (`0xffffff9c`, standard VM stack underflow error) and returns `-100`.
 * 3. Resolves `pObj = g_pAppManager->GetObjectArray()->GetGameObject(oidObject)`.
 * 4. If `pObj`, `pObj->AsCreature()`, and `pObj->AsCreature()->GetAnimController()` are all non-null, constructs a `CObjectID` copy of `oidTarget` and calls `pCreature->GetAnimController()->SetTargetObject(targetCopy)`.
 * 5. Returns `nError` (`0`).
 * 
 * Compiler Codegen Details:
 * Using `int nError = 0` with `if (!pop1 || !pop2) nError = -100; else { ... } return nError;` causes MSVC 7.1 `/O2` to hoist `xor edi, edi` before the first pop, push `esi` lazily in the `else` block, emit `cmp DWORD PTR [eax+0x1b8], edi`, and split the `0` / `-100` epilogues. Inline accessor methods (`GetVM`, `GetObjectArray`, `GetAnimController`) align the scratch-register round-robin phase (`eax`/`ecx`/`edx`), and constructing `CObjectID targetCopy(oidTarget)` before calling `AsCreature()` reproduces the 16-byte stack frame (`sub esp, 0x10`) and post-vcall argument push.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nId;
    CObjectID(uint32_t nId) : m_nId(nId) {}
};

class CAnimationController {
public:
    void SetTargetObject(const CObjectID& oidTarget);
};

class CGameCreature {
public:
    unsigned char m_pad00[0x1b8];
    CAnimationController* m_pAnimController;
    CAnimationController* GetAnimController() { return m_pAnimController; }
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual CGameCreature* AsCreature() = 0;
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t& outObjectId);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectID& oidObject);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetAnimTarget(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetAnimTarget(int nCommandId, int nNumParams) {
    uint32_t oidObject = 0xFFFFFFFF;
    uint32_t oidTarget = 0xFFFFFFFF;
    int nError = 0;

    if (!g_pAppManager->GetVM()->StackPopObject(oidObject) ||
        !g_pAppManager->GetVM()->StackPopObject(oidTarget)) {
        nError = -100;
    } else {
        CGameObject* pObj = g_pAppManager->GetObjectArray()->GetGameObject(oidObject);
        if (pObj != 0 && pObj->AsCreature() != 0 && pObj->AsCreature()->GetAnimController() != 0) {
            CObjectID targetCopy(oidTarget);
            CGameCreature* pCreature = pObj->AsCreature();
            pCreature->GetAnimController()->SetTargetObject(targetCopy);
        }
    }

    return nError;
}
