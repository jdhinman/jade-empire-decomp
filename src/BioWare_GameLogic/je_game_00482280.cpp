// Function: je_game_00482280
// Address:  0x00482280 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:40:04.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482280
/*
 * Notes:
 * Role & Subsystem:
 * CNWVirtualMachineCommands::ExecuteCommandGetSetCreatureStat (VA 0x00482280, 248 bytes, BioWare_GameLogic.cpp) is the NWScript virtual machine command dispatcher implementing paired creature stat/appearance commands `0x11a` (setter) and `0x11b` (getter).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CNWVirtualMachineCommands*`): unused inside the body; the VM and object lookup table are accessed through the global `g_pServerExoApp` (`0x0076c924`).
 * - `nCommandId` (`int32_t`): NWScript command opcode (`0x11a` = set stat, `0x11b` = get stat).
 * - `nParameters` (`int32_t`): NWScript parameter count (unused directly; arguments are popped from the VM stack).
 * - `CServerExoApp`: holds `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CServerExoAppInternal* m_pInternal` at `+0xa0`.
 * - `CGameObject`: virtual `AsCreature()` cast at vtable offset `+0x18`.
 * - `CCreature`: stores the 32-bit stat/appearance value at offset `+0x730` (`m_nStatValue`) and exposes the mutator method at `0x004b8550(int32_t nValue, int32_t bFlag, float/int32_t 0)`.
 * 
 * Algorithm & Side Effects:
 * Acquires `pVM = g_pServerExoApp->m_pVirtualMachine`, initializes `nResult = -1` and `nValue = 0`, and pops the target object ID via `StackPopObject` (`0x00694ca0`), returning `-100` (`0xffffff9c`, VM stack underflow) on failure. For command `0x11a`, pops the integer argument via `StackPopInteger` (`0x006948f0`), again returning `-100` on failure. Resolves the object through `g_pServerExoApp->GetInternal()->GetGameObject(oidObject)` (`0x00461950`). If the object is non-null and `AsCreature()` succeeds: command `0x11b` reads `pCreature->m_nStatValue` into `nResult`; command `0x11a` invokes `SetStatValue(nValue, 1, 0)`. Finally, for command `0x11b`, pushes `nResult` (defaulting to `-1` if the target was missing or not a creature) via `StackPushInteger` (`0x00694940`), returning `-99` (`0xffffff9d`, VM stack overflow) if pushing fails, or `0` on success.
 * 
 * Edge Cases & Codegen Details:
 * Declaring `oidObject` as `int32_t` while `CServerExoAppInternal::GetGameObject` takes `const uint32_t&` creates an implicit conversion temporary in the dead `nCommandId` parameter slot (`[esp+0x1c]`), and calling `g_pServerExoApp->GetInternal()->GetGameObject(...)` matches the exact `mov ecx, g_pServerExoApp; lea edx, [esp+0x1c]; mov [esp+0x1c], eax; mov ecx, [ecx+0xa0]; push edx` instruction sequence. Caching `CCreature* pCreature` in the `0x11b` branch yields exact `ebx`/`ebp` coloring (`nResult` in `ebx`, `pVM` in `ebp`).
 */

#include "je_common.h"

struct CVirtualMachine {
    int32_t StackPopObject(int32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushInteger(int32_t nValue);
};

struct CCreature {
    uint8_t m_pad00[0x730];
    int32_t m_nStatValue;

    void SetStatValue(int32_t nValue, int32_t bFlag1, int32_t bFlag2);
};

struct CGameObject {
    virtual ~CGameObject();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual CCreature* AsCreature();
};

struct CServerExoAppInternal {
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

struct CServerExoApp {
    uint8_t                m_pad00[0x9c];
    CVirtualMachine*       m_pVirtualMachine;
    CServerExoAppInternal* m_pInternal;

    CServerExoAppInternal* GetInternal() const { return m_pInternal; }
};

extern CServerExoApp* g_pServerExoApp;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandGetSetCreatureStat(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetSetCreatureStat(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    int32_t nResult = -1;
    int32_t oidObject;
    int32_t nValue = 0;

    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    if (nCommandId == 0x11a) {
        if (!pVM->StackPopInteger(&nValue)) {
            return -100;
        }
    }

    CGameObject* pObj = g_pServerExoApp->GetInternal()->GetGameObject(oidObject);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        if (nCommandId == 0x11b) {
            CCreature* pCreature = pObj->AsCreature();
            nResult = pCreature->m_nStatValue;
        } else if (nCommandId == 0x11a) {
            pObj->AsCreature()->SetStatValue(nValue, 1, 0);
        }
    }

    if (nCommandId == 0x11b) {
        if (!pVM->StackPushInteger(nResult)) {
            return -99;
        }
    }

    return 0;
}
