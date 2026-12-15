// Function: je_crt_004bb980
// Address:  0x004bb980 (380 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:44:53.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bb980
/*
 * Notes:
 * CSWSCreature::SetCurrentHitPoints updates a creature's current health value (offset 0x478) with immunity/flag guards, clamping, HUD display synchronization, and zero-HP event dispatch in the Aurora server creature subsystem.
 * 
 * Parameters & Key Offsets:
 * - this (CSWSCreature*, ECX): m_oidObject at +0x08, m_fCurrentHitPoints (float) at +0x478, m_pEffectManager at +0x550, m_fDisplayHitPoints (float) at +0x614, m_aCreatureFlags at +0x678, and virtual uint32_t GetMaxHitPoints() at vtable +0xE4 (slot 57).
 * - fHitPoints (float): target health value.
 * - bForce (int): when zero, the update is blocked if GetEffectManager()->HasEffect(1) returns non-zero (invulnerability/effect guard).
 * 
 * Algorithm & Side Effects:
 * 1. If bForce is zero, queries GetEffectManager()->HasEffect(1) and returns early if active.
 * 2. Checks m_aCreatureFlags.Contains(0x2E) and returns early if that creature state flag is set.
 * 3. Clamps fHitPoints into [0.0f, (float)GetMaxHitPoints()] and stores it in m_fCurrentHitPoints.
 * 4. If m_fDisplayHitPoints > m_fCurrentHitPoints, lowers m_fDisplayHitPoints to match.
 * 5. If m_fCurrentHitPoints == 0.0f, allocates a 0x34-byte CScriptEvent, sets type 0x0B and integer slot 0 to 0x3FE (1022), and queues an immediate signal event to self via g_pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(0, 0, &m_oidObject, &m_oidObject, g_nEventSignalEvent, CServerAIEventData(pEvent)).
 * 
 * Compiler Codegen Notes:
 * - Declaring both a copy constructor and destructor on CServerAIEventData makes MSVC 7.1 construct the 8-byte by-value payload directly on the outgoing stack via sub esp, 8 and emit lea eax, [esi+8] instead of mutating esi.
 * - Calling GetServerAIMaster() and GetEffectManager() inline getters reproduces the exact global load order and esi/edi callee-saved register assignment.
 */

#include "je_common.h"

class CEffectManager {
public:
    int HasEffect(int nEffectType);
};

class CCreatureFlagList {
public:
    int Contains(int nFlag);
};

class CScriptEvent {
public:
    uint16_t m_nType;
    unsigned char m_pad02[0x32];

    CScriptEvent();
    void SetInteger(int nIndex, int nValue);
    void SetType(uint16_t nType) { m_nType = nType; }
};

struct CServerAIEventData {
    int m_nType;
    void* m_pData;

    CServerAIEventData(CScriptEvent* pEvent);
    CServerAIEventData(const CServerAIEventData& other);
    ~CServerAIEventData();
};

class CServerAIMaster {
public:
    void AddEventDeltaTime(
        uint32_t nDaysFromNow,
        uint32_t nTimeFromNow,
        uint32_t* pCallerObjectId,
        uint32_t* pTargetObjectId,
        uint32_t nEventId,
        CServerAIEventData eventData
    );
};

class CServerExoApp {
public:
    unsigned char m_pad00[0xa8];
    CServerAIMaster* m_pServerAIMaster;

    CServerAIMaster* GetServerAIMaster() { return m_pServerAIMaster; }
};

extern CServerExoApp* g_pServerExoApp;
extern uint32_t g_nEventSignalEvent;

class CSWSCreature {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual uint32_t GetMaxHitPoints();

    unsigned char m_pad04[0x4];
    uint32_t m_oidObject;
    unsigned char m_pad0c[0x46c];
    float m_fCurrentHitPoints;
    unsigned char m_pad47c[0xd4];
    CEffectManager* m_pEffectManager;
    unsigned char m_pad554[0xc0];
    float m_fDisplayHitPoints;
    unsigned char m_pad618[0x60];
    CCreatureFlagList m_aCreatureFlags;

    CEffectManager* GetEffectManager() { return m_pEffectManager; }
    void SetCurrentHitPoints(float fHitPoints, int bForce);
};

void CSWSCreature::SetCurrentHitPoints(float fHitPoints, int bForce) {
    if (!bForce) {
        bForce = !GetEffectManager()->HasEffect(1);
    }
    if (!bForce) {
        return;
    }

    if (m_aCreatureFlags.Contains(0x2e)) {
        return;
    }

    if (fHitPoints < 0.0f) {
        m_fCurrentHitPoints = 0.0f;
    } else if (fHitPoints > (float)GetMaxHitPoints()) {
        m_fCurrentHitPoints = (float)GetMaxHitPoints();
    } else {
        m_fCurrentHitPoints = fHitPoints;
    }

    if (m_fDisplayHitPoints > m_fCurrentHitPoints) {
        m_fDisplayHitPoints = m_fCurrentHitPoints;
    }

    if (m_fCurrentHitPoints == 0.0f) {
        CScriptEvent* pEvent = new CScriptEvent();
        pEvent->SetType(0xb);
        pEvent->SetInteger(0, 0x3fe);
        g_pServerExoApp->GetServerAIMaster()->AddEventDeltaTime(
            0,
            0,
            &m_oidObject,
            &m_oidObject,
            g_nEventSignalEvent,
            CServerAIEventData(pEvent)
        );
    }
}
