// Function: je_game_0047e880
// Address:  0x0047e880 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:54:40.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e880
/*
 * Notes:
 * BioWare Odyssey/Aurora NWScript VM command handler CVirtualMachineCommands::ExecuteCommandChangeFaction (VA 0x0047e880, 290 bytes, 93 instructions, BioWare_GameLogic). Handles script opcodes 0xAD (ChangeFaction: copy faction ID from a source object) and 0x19C (ChangeToStandardFaction: assign a standard faction ID in [1, 8]).
 * 
 * Calling Convention & Registers:
 * - __thiscall on CVirtualMachineCommands* (ECX, unused in body); stack args nCommandId ([esp+0x1c] after frame/saves) and nParameters ([esp+0x20]), callee cleans 8 bytes (ret 0x8). Returns int32_t VM status code in EAX (0 on success/no-op, -100 / 0xffffff9c on VM stack underflow). Callee-saved EDI caches CVirtualMachine* pVM and ESI holds uint32_t nFactionId.
 * 
 * Struct Layouts & Callees:
 * - g_pAppManager->m_pVirtualMachine (+0x9C): CVirtualMachine::StackPopObject (0x00694ca0) and StackPopInteger (0x006948f0).
 * - g_pAppManager->m_pObjectStorage (+0xA0): CObjectStorage::GetGameObject (0x004610b0), returning uint8_t compared against g_nObjectStorageSuccess.
 * - CGameObject virtual dispatch: IsProtected() at vtable +0x28 (slot 10) and GetFactionComponent() at vtable +0x7C (slot 31).
 * - CFactionComponent: uint32_t m_nFactionId (+0x08) and SetFactionId(uint32_t) (0x00479ad0).
 * 
 * Edge Cases & Invariants:
 * - Stack underflow on oidTarget, oidSource, or nFactionParam aborts with -100. Out-of-range standard faction values (<= 0 or > 8), unresolved object IDs, protected targets (IsProtected() != 0), or objects lacking a faction component exit cleanly with 0.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Checking nFactionParam <= 0 || nFactionParam > 8 emits test eax, eax / jle / cmp eax, 8 / jg (matching L56-59). - Caching pSourceFaction = pObj->GetFactionComponent() before reading m_nFactionId breaks the exact 4-ref vs 4-ref Chaitin-Briggs coloring tie between pVM and nFactionId in favor of pVM=EDI and nFactionId=ESI without disturbing the right-to-left push esi before call [edx+0x7c] at the final SetFactionId call, while the inline LookupGameObject helper reuses the dead nCommandId stack slot [esp+0x1c] for the temporary object ID copy.
 */

#include "je_common.h"

class CFactionComponent {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_nFactionId;

    void SetFactionId(uint32_t nFactionId);
};

class CGameObject {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {}
    virtual int32_t IsProtected() { return 0; }
    virtual void V0B() {} virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void V0F() {} virtual void V10() {} virtual void V11() {} virtual void V12() {}
    virtual void V13() {} virtual void V14() {} virtual void V15() {} virtual void V16() {}
    virtual void V17() {} virtual void V18() {} virtual void V19() {} virtual void V1A() {}
    virtual void V1B() {} virtual void V1C() {} virtual void V1D() {} virtual void V1E() {}
    virtual CFactionComponent* GetFactionComponent() { return 0; }
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutVal);
    int32_t StackPopObject(uint32_t* pOutOid);
};

class CObjectStorage {
public:
    uint8_t GetGameObject(uint32_t* pOid, CGameObject** ppOutObj);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectStorage* m_pObjectStorage;
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectStorageSuccess;

inline uint8_t LookupGameObject(uint32_t oid, CGameObject** ppOutObj) {
    CObjectStorage* pStorage = g_pAppManager->m_pObjectStorage;
    return pStorage->GetGameObject(&oid, ppOutObj);
}

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandChangeFaction(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandChangeFaction(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameObject* pObj;
    uint32_t oidSource;
    int32_t nFactionParam;
    uint32_t oidTarget;
    uint32_t nFactionId = 0;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    if (nCommandId == 0xAD) {
        if (!pVM->StackPopObject(&oidSource)) {
            return -100;
        }
        if (LookupGameObject(oidSource, &pObj) != g_nObjectStorageSuccess) {
            return 0;
        }
        if (!pObj->GetFactionComponent()) {
            return 0;
        }
        CFactionComponent* pSourceFaction = pObj->GetFactionComponent();
        nFactionId = pSourceFaction->m_nFactionId;
    } else if (nCommandId == 0x19C) {
        if (!pVM->StackPopInteger(&nFactionParam)) {
            return -100;
        }
        if (nFactionParam <= 0 || nFactionParam > 8) {
            return 0;
        }
        nFactionId = (uint16_t)nFactionParam;
    }

    if (LookupGameObject(oidTarget, &pObj) != g_nObjectStorageSuccess) {
        return 0;
    }
    if (pObj->IsProtected()) {
        return 0;
    }
    if (!pObj->GetFactionComponent()) {
        return 0;
    }
    pObj->GetFactionComponent()->SetFactionId(nFactionId);
    return 0;
}
