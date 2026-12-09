// Function: je_game_00496e40
// Address:  0x00496e40 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:12:36.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496e40
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSignalEvent (VA 0x00496e40, BioWare_GameLogic.cpp) implements the NWScript SignalEvent(object oObject, event evToRun) engine command, dispatching a script event to a target game object through the server AI event queue.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands instance; +0x08 holds uint32_t m_oidObjectSelf (current script owner).
 * - nCommandId ([esp+4]), nParameters ([esp+8]): standard VM command dispatch arguments (unused in body).
 * - g_pAppManager (0x0076c924): +0x9C CVirtualMachine*, +0xA0 CObjectArray*, +0xA8 CServerAIMaster*.
 * - g_nObjectArraySuccess (0x006e8470): uint8_t status constant (0) indicating successful object lookup.
 * - g_nEventTypeSignalEvent (0x006e148c): uint32_t event type ID (1) for SignalEvent scheduling.
 * 
 * Algorithm & Side Effects:
 * 1. Pops target object ID via CVirtualMachine::StackPopObject (0x00694ca0) and event engine structure (type 1) via StackPopEngineStructure (0x00694bd0); returns -100 (0xFFFFFF9C, stack underflow error) if either pop fails.
 * 2. Initializes oidCaller to 0xFFFFFFFF (OBJECT_INVALID) and validates m_oidObjectSelf via CObjectArray::GetGameObject (0x004610b0); if valid, sets oidCaller = m_oidObjectSelf.
 * 3. Validates oidTarget via GetGameObject; if valid, constructs an 8-byte CEventPayload (0x004012c0) wrapping pEvent and queues an immediate event (delta 0 days, 0 ms) via CServerAIMaster::AddEventDeltaTime (0x00402b20).
 * 4. Returns 0 on completion.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) constructs CEventPayload directly in the outgoing stack slot (sub esp, 8; mov ecx, esp; mov [esp+0x2c], esp) because CEventPayload declares a copy constructor and destructor, while omitting an SEH frame since subsequent argument expressions are trivial CObjectId conversions. Inline getters GetObjectArray() and GetServerAIMaster() preserve the exact receiver evaluation order in ECX/EDX.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CGameObject;
class CScriptEvent;

struct CEventPayload {
    uint32_t m_nFlags;
    void* m_pData;

    CEventPayload(void* pData);
    CEventPayload(const CEventPayload& other);
    ~CEventPayload();
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopEngineStructure(int32_t nStructId, void** ppStruct);
};

class CObjectArray {
public:
    uint8_t GetGameObject(const CObjectId& oid, CGameObject** ppObject);
};

class CServerAIMaster {
public:
    void AddEventDeltaTime(uint32_t nDaysFromNow, uint32_t nTimeFromNow,
                           const CObjectId& oidCaller, const CObjectId& oidObject,
                           uint32_t nEventId, CEventPayload payload);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectArray* m_pObjectArray;
    uint32_t m_nReservedA4;
    CServerAIMaster* m_pServerAIMaster;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
    CServerAIMaster* GetServerAIMaster() { return m_pServerAIMaster; }
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectArraySuccess;
extern uint32_t g_nEventTypeSignalEvent;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x8];
    uint32_t m_oidObjectSelf;

    int32_t ExecuteCommandSignalEvent(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSignalEvent(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget;
    void* pRawEvent;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(1, &pRawEvent)) {
        return -100;
    }
    CScriptEvent* pEvent = (CScriptEvent*)pRawEvent;

    uint32_t oidCaller = 0xFFFFFFFF;
    CGameObject* pCallerObj;
    if (g_pAppManager->GetObjectArray()->GetGameObject(m_oidObjectSelf, &pCallerObj) == g_nObjectArraySuccess) {
        oidCaller = m_oidObjectSelf;
    }

    CGameObject* pTargetObj;
    if (g_pAppManager->GetObjectArray()->GetGameObject(oidTarget, &pTargetObj) == g_nObjectArraySuccess) {
        g_pAppManager->GetServerAIMaster()->AddEventDeltaTime(
            0, 0, oidCaller, oidTarget, g_nEventTypeSignalEvent, pEvent);
    }

    return 0;
}
