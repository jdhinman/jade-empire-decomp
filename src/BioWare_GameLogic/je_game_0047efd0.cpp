// Function: je_game_0047efd0
// Address:  0x0047efd0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:26:51.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047efd0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSignalTimerEvent (0x0047EFD0, __thiscall, 2 stack args, ret 0x8) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a target object ID and an integer timer parameter from the VM stack, converts the parameter into scheduled day/time components, and enqueues an event onto the global event queue.
 * 
 * Parameters & Key Offsets:
 * - this (ECX -> ebx): CNWVirtualMachineCommands with m_oidObjectRunScript at +0x08.
 * - nCommandId, nParameters: standard VM command args (8 bytes cleaned via ret 0x8).
 * - g_pAppManager (0x0076C924): holds m_pVirtualMachine (+0x9C), m_pEventQueue (+0xA8), and m_pWorldTimer (+0xD0).
 * - g_nDefaultEventType (0x006E1494): global uint32_t event type constant (3).
 * 
 * Algorithm & Codegen:
 * 1. Pops oidTarget (0x00694CA0) and nParam (0x00694970) via separate if checks so MSVC 7.1 (/O2 /EHsc) emits the -100 (0xFFFFFF9C) underflow return inline before the main body.
 * 2. Resolves nDay (0x004A5A00) and nTime (0x004A5A70) via inline GetWorldTimer().
 * 3. Copies oidTarget and m_oidObjectRunScript to stack locals, constructs a temporary 8-byte CScriptEventHolder (0x00401290 / 0x004012A0 under fs:0 SEH), calls QueueEvent (0x00402B20) via inline GetEventQueue(), and returns 0.
 */

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* poidOut);
    int32_t StackPopInteger(int32_t* pnOut);
};

class CWorldTimer {
public:
    int32_t GetEventDay(int32_t nParam);
    int32_t GetEventTime(int32_t nParam);
};

struct CEventPayload {
    uint32_t m_nLow;
    uint32_t m_nHigh;
};

class CScriptEventHolder {
public:
    CEventPayload m_payload;

    CScriptEventHolder();
    ~CScriptEventHolder();
};

class CEventQueue {
public:
    void QueueEvent(
        int32_t nDay,
        int32_t nTime,
        uint32_t* poidCaller,
        uint32_t* poidTarget,
        uint32_t nEventType,
        CEventPayload payload);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x08];
    CEventQueue* m_pEventQueue;
    uint8_t m_padAC[0x24];
    CWorldTimer* m_pWorldTimer;

    CWorldTimer* GetWorldTimer() {
        return m_pWorldTimer;
    }

    CEventQueue* GetEventQueue() {
        return m_pEventQueue;
    }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nDefaultEventType;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_oidObjectRunScript;

    int32_t ExecuteCommandSignalTimerEvent(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSignalTimerEvent(int32_t nCommandId, int32_t nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidTarget;
    int32_t nParam;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam)) {
        return -100;
    }

    int32_t nDay = g_pAppManager->GetWorldTimer()->GetEventDay(nParam);
    int32_t nTime = g_pAppManager->GetWorldTimer()->GetEventTime(nParam);
    uint32_t oidDest = oidTarget;
    uint32_t oidCaller = m_oidObjectRunScript;

    g_pAppManager->GetEventQueue()->QueueEvent(
        nDay,
        nTime,
        &oidCaller,
        &oidDest,
        g_nDefaultEventType,
        CScriptEventHolder().m_payload);

    return 0;
}
