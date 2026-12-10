// Function: je_game_00483420
// Address:  0x00483420 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:50:31.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483420
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandCheckFactionRelation implements an NWScript virtual machine command handler that pops one or two object IDs, resolves their creature faction IDs, queries the global faction matrix, and pushes the boolean result back onto the VM stack.
 * 
 * Parameters and struct layout:
 * - `nCommandId` (`int32_t`, `[esp+0x14]`): NWScript command identifier.
 * - `nParameters` (`int32_t`, `[esp+0x18]`): number of arguments on the VM stack (`> 1` indicates an explicit second target object ID; otherwise `oidSecond` defaults to `-1`).
 * - `g_pServerExoApp` (`0x76c924`, `CServerExoApp*`): holds `CVirtualMachine* m_pVirtualMachine` at `+0x9c` (`StackPopObject` `0x694ca0`, `StackPushInteger` `0x694940`) and `CObjectLookupTable* m_pObjectTable` at `+0xa0` (`GetGameObject` `0x4610b0`).
 * - `CGameObject`: virtual `AsCreature()` at vtable `+0x7c` returning `CCreatureStats*` with `int32_t m_nFactionID` at `+0x08`.
 * - `g_pFactionManager` (`0x76c928`, `CFactionManager*`): holds embedded `CFactionMatrix m_matrix` at `+0x04` (`CheckRelation` `0x455f40`).
 * 
 * Algorithm and side effects:
 * Pops `oidFirst` from the VM stack and, if `nParameters > 1`, also pops `oidSecond`; returns `-100` (`0xffffff9c`) on any pop failure. Resolves `oidFirst` through the object table (comparing return byte against `g_nObjectLookupSuccess` at `0x6e8470`) and extracts `nFaction1` from `pObj->AsCreature()->m_nFactionID`, defaulting to `0` if invalid or non-creature. Resolves `oidSecond` identically into `nFaction2`, defaulting to `nFaction1` when invalid. Queries `g_pFactionManager->m_matrix.CheckRelation(nFaction2, nFaction1)` and pushes the zero-extended byte via `StackPushInteger`, returning `0` on success or `-99` (`0xffffff9d`) on push failure.
 * 
 * Compiler codegen notes:
 * Wrapping the post-first-pop logic inside an explicit `else` branch keeps the `-100` return block inline at L12..L15, while declaring `CGameObject* pObj` before the `if` fixes the exact 3-dword local stack layout (`sub esp, 0xc`). Passing `int32_t` IDs to `GetInternal()->GetGameObject(const uint32_t&, CGameObject**)` reproduces both the implicit `[esp+0x1c]` conversion temporary and the exact scratch register phase across all 85 instructions.
 */

#include "je_common.h"

extern uint8_t g_nObjectLookupSuccess;

struct CCreatureStats {
    uint8_t m_pad00[0x8];
    int32_t m_nFactionID;
};

struct CGameObject {
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual CCreatureStats* AsCreature();
};

struct CObjectLookupTable {
    uint8_t GetGameObject(const uint32_t& oidObject, CGameObject** ppObject);
};

struct CVirtualMachine {
    int32_t StackPopObject(int32_t* pOidOut);
    int32_t StackPushInteger(int32_t nValue);
};

struct CServerExoApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectLookupTable* m_pObjectTable;
    inline CObjectLookupTable* GetInternal() { return m_pObjectTable; }
};

struct CFactionMatrix {
    uint8_t CheckRelation(int32_t nTargetFaction, int32_t nSourceFaction);
};

struct CFactionManager {
    uint32_t m_nReserved;
    CFactionMatrix m_matrix;
};

extern CServerExoApp* g_pServerExoApp;
extern CFactionManager* g_pFactionManager;

struct CNWSVirtualMachineCommands {
    int32_t ExecuteCommandCheckFactionRelation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWSVirtualMachineCommands::ExecuteCommandCheckFactionRelation(int32_t nCommandId, int32_t nParameters) {
    int32_t oidFirst;
    int32_t oidSecond = -1;
    CGameObject* pObj;
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;

    if (!pVM->StackPopObject(&oidFirst)) {
        return -100;
    } else {
        if (nParameters > 1 && !pVM->StackPopObject(&oidSecond)) {
            return -100;
        }

        int32_t nFaction1;
        if (g_pServerExoApp->GetInternal()->GetGameObject(oidFirst, &pObj) == g_nObjectLookupSuccess && pObj->AsCreature()) {
            nFaction1 = pObj->AsCreature()->m_nFactionID;
        } else {
            nFaction1 = 0;
        }

        int32_t nFaction2;
        if (g_pServerExoApp->GetInternal()->GetGameObject(oidSecond, &pObj) == g_nObjectLookupSuccess && pObj->AsCreature()) {
            nFaction2 = pObj->AsCreature()->m_nFactionID;
        } else {
            nFaction2 = nFaction1;
        }

        return pVM->StackPushInteger(g_pFactionManager->m_matrix.CheckRelation(nFaction2, nFaction1)) ? 0 : -99;
    }
}
