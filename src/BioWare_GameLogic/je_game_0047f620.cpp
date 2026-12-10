// Function: je_game_0047f620
// Address:  0x0047f620 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:00:43.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f620
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionQueue handles a pair of NWScript creature-targeted action commands (command ID 0x152 queuing action 0x0A with an extra integer mode parameter, and its sibling command queuing action 0x17) on the calling server object.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands* holding m_oidCaller (CObjectId at +0x08).
 * - nCommandId ([esp+4]): int32_t NWScript command opcode (0x152 selects action 0x0A; otherwise action 0x17).
 * - nParameters ([esp+8]): int32_t script parameter count.
 * - Global CAppManager* g_pAppManager provides CVirtualMachine* m_pVirtualMachine (+0x9C) and CServerExoApp* m_pServerExoApp (+0xA0).
 * - CServerObject exposes virtual AsCreature() at vtable +0x3C and 26-argument AddAction(...) with trailing default zeros.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves pCaller = pServerExoApp->GetGameObject(m_oidCaller).
 * 2. Pops oidTarget (StackPopObject) and nFlag (StackPopInteger) from the VM stack; returns -100 (0xFFFFFF9C) on either failure.
 * 3. Resolves pTarget = pServerExoApp->GetGameObject(oidTarget) and downcasts via pTarget->AsCreature().
 * 4. When pCaller and pTargetCreature are non-null and nFlag == 0, queues either AddAction(0xA, 0xFFFF, 3, &oidTarget, 1, &nMode) (for nCommandId == 0x152) or AddAction(0x17, 0xFFFF, 3, &oidTarget), then returns 0.
 * 
 * Codegen Details:
 * Giving CObjectId an explicit copy constructor schedules both temporary oid copies ahead of m_pServerExoApp loads, while split StackPop error returns and default-zero AddAction arguments trigger the 20 hoisted push 0 instructions, matching all 98 instructions identically.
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

class CServerCreature;

class CServerObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    virtual void Slot24() = 0;
    virtual void Slot28() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot30() = 0;
    virtual void Slot34() = 0;
    virtual void Slot38() = 0;
    virtual CServerCreature* AsCreature() = 0;

    void AddAction(
        uint32_t nActionId,
        uint16_t nGroupId,
        uint32_t nParamType1 = 0, void* pParam1 = 0,
        uint32_t nParamType2 = 0, void* pParam2 = 0,
        uint32_t nParamType3 = 0, void* pParam3 = 0,
        uint32_t nParamType4 = 0, void* pParam4 = 0,
        uint32_t nParamType5 = 0, void* pParam5 = 0,
        uint32_t nParamType6 = 0, void* pParam6 = 0,
        uint32_t nParamType7 = 0, void* pParam7 = 0,
        uint32_t nParamType8 = 0, void* pParam8 = 0,
        uint32_t nParamType9 = 0, void* pParam9 = 0,
        uint32_t nParamType10 = 0, void* pParam10 = 0,
        uint32_t nParamType11 = 0, void* pParam11 = 0,
        uint32_t nParamType12 = 0, void* pParam12 = 0
    );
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
    uint8_t m_pad00[0x8];
    CObjectId m_oidCaller;

    int32_t ExecuteCommandActionQueue(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandActionQueue(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oidTarget;
    int32_t nFlag;
    int32_t nMode = 1;

    CServerObject* pCaller = g_pAppManager->m_pServerExoApp->GetGameObject(m_oidCaller);
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFlag)) {
        return -100;
    }

    CServerObject* pTarget = g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);
    CServerCreature* pTargetCreature = pTarget->AsCreature();

    if (pCaller && pTargetCreature && !nFlag) {
        if (nCommandId == 0x152) {
            pCaller->AddAction(0xA, 0xFFFF, 3, &oidTarget, 1, &nMode);
        } else {
            pCaller->AddAction(0x17, 0xFFFF, 3, &oidTarget);
        }
    }

    return 0;
}
