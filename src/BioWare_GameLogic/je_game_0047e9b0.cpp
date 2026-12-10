// Function: je_game_0047e9b0
// Address:  0x0047e9b0 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:05:00.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e9b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandObjectEvent handles NWScript commands 0xAE (trigger event) and 0xAF (clear event) on a target server object's event handler, routing command 0xAE through a creature-specific handler when the target is a creature.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands* (unused inside this handler).
 * - nCommandId ([esp+4]): int32_t NWScript command ID (0xAE or 0xAF).
 * - nParameters ([esp+8]): int32_t script argument count.
 * - Global CAppManager* g_pAppManager supplies CVirtualMachine* m_pVirtualMachine (+0x9C) and CServerExoApp* m_pServerExoApp (+0xA0).
 * - CServerObject exposes virtual AsCreature() at vtable +0x18 and virtual GetEventHandler() at vtable +0x78.
 * 
 * Algorithm & Side Effects:
 * 1. Pops oidTarget (StackPopObject), nEventId (StackPopInteger), and nSubFlag (StackPopInteger) in one compound disjunction; returns -100 on any pop failure.
 * 2. Looks up pObj = pServerExoApp->GetGameObject(oidTarget) and checks pObj != NULL && pObj->GetEventHandler() != NULL.
 * 3. For nCommandId == 0xAE: if pObj->AsCreature() is non-null, calls pObj->AsCreature()->TriggerEvent((uint16_t)nEventId, (uint8_t)nSubFlag, 0); otherwise calls pObj->GetEventHandler()->TriggerObjectEvent(nEventId, nSubFlag, 0).
 * 4. For nCommandId == 0xAF: calls pObj->GetEventHandler()->ClearObjectEvent(nEventId, nSubFlag).
 * 5. Returns 0.
 * 
 * Codegen Details:
 * Declaring CServerCreature::TriggerEvent with int32_t parameters while explicitly casting (uint16_t)nEventId and (uint8_t)nSubFlag produces the exact movzx edx, WORD / movzx ecx, BYTE sequence and preserves the hoisted push 0 across both branches, matching all 90 instructions identically.
 */

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& o) : m_nId(o.m_nId) {}
};

class CVirtualMachine {
public:
    int32_t StackPopObject(CObjectId* pOutId);
    int32_t StackPopInteger(int32_t* pOutVal);
};

class CServerCreature {
public:
    void TriggerEvent(int32_t nEventId, int32_t nSubFlag, int32_t nExtra);
};

class CObjectEventHandler {
public:
    void TriggerObjectEvent(int32_t nEventId, int32_t nSubFlag, int32_t nExtra);
    void ClearObjectEvent(int32_t nEventId, int32_t nSubFlag);
};

class CServerObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual CServerCreature* AsCreature() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    virtual void Slot24() = 0;
    virtual void Slot28() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot30() = 0;
    virtual void Slot34() = 0;
    virtual void Slot38() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot40() = 0;
    virtual void Slot44() = 0;
    virtual void Slot48() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot50() = 0;
    virtual void Slot54() = 0;
    virtual void Slot58() = 0;
    virtual void Slot5C() = 0;
    virtual void Slot60() = 0;
    virtual void Slot64() = 0;
    virtual void Slot68() = 0;
    virtual void Slot6C() = 0;
    virtual void Slot70() = 0;
    virtual void Slot74() = 0;
    virtual CObjectEventHandler* GetEventHandler() = 0;
};

class CServerExoApp {
public:
    CServerObject* GetGameObjectByRef(const CObjectId& oid);
    CServerObject* GetGameObject(CObjectId oid) { return GetGameObjectByRef(oid); }
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandObjectEvent(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandObjectEvent(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oidTarget;
    int32_t nEventId;
    int32_t nSubFlag;

    if (!pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nEventId) ||
        !pVM->StackPopInteger(&nSubFlag)) {
        return -100;
    }

    CServerObject* pObj = g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);
    if (pObj && pObj->GetEventHandler()) {
        if (nCommandId == 0xAE) {
            if (pObj->AsCreature()) {
                pObj->AsCreature()->TriggerEvent((uint16_t)nEventId, (uint8_t)nSubFlag, 0);
            } else {
                pObj->GetEventHandler()->TriggerObjectEvent(nEventId, nSubFlag, 0);
            }
        } else if (nCommandId == 0xAF) {
            pObj->GetEventHandler()->ClearObjectEvent(nEventId, nSubFlag);
        }
    }

    return 0;
}
