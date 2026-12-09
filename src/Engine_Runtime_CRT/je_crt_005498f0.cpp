// Function: je_crt_005498f0
// Address:  0x005498f0 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:56:15.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005498f0
/*
 * Notes:
 * CHudTargetPanel::UpdateTargetHealth(float fDeltaTime) (0x005498f0, 236 bytes) updates the target health bar widget and dead/depleted status flag on a HUD target panel each frame.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CHudTargetPanel instance.
 *   - 0x4ec (uint32_t bitfield): bit 1 (mask 0x2, m_bTargetDead) tracks whether the target's truncated integer health is <= 0.
 *   - 0x6a4 (CHudHealthBar m_HealthBar): embedded progress bar widget updated via SetMaxValue (0x0051f8f0) and SetCurrentValue (0x0051f920).
 * - fDeltaTime (stack +0x4, float): frame delta forwarded to CHudTargetPanel::BaseUpdate (0x0051b920).
 * - Globals: g_pAppManager (0x0076c924), whose m_pClientState pointer lives at +0xa0; g_InvalidObjectId (0x0075b394, 0xffffffff).
 * - Target CGameCreature: vtable slot +0xe0 returns maximum health (int32_t); offset +0x470 stores current health as a 32-bit float.
 * 
 * Algorithm & Side Effects:
 * 1. Calls BaseUpdate(fDeltaTime) on this.
 * 2. Fetches the player creature via g_pAppManager->GetClientState()->GetPlayerCreature() (0x00424700) and queries its target object ID via GetTargetObjectId() (0x004e7240, returned via hidden sret pointer into a stack CObjectId).
 * 3. If targetId != g_InvalidObjectId, resolves the creature via GetCreatureById(targetId) (0x004611b0).
 * 4. If non-null, reads pTarget->GetMaxHealth(), sets m_HealthBar max and current values ((int32_t)pTarget->m_fHealth, bForce=0), and updates bit 1 of the flags word at +0x4ec to ((int32_t)pTarget->m_fHealth <= 0).
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7, which emits inline x87 control-word truncation (fnstcw / or ah,0xc / fldcw / fistp / fldcw) for both (int32_t)pTarget->m_fHealth conversions, and uses an inline GetClientState() getter plus a local nMaxHealth variable to preserve exact ecx/edx register scheduling and vcall order.
 */

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) : m_nId(other.m_nId) {}
};

extern CObjectId g_InvalidObjectId;

class CGameCreature {
public:
    uint8_t m_pad04[0x46c];
    float   m_fHealth;

    virtual void Dummy00();
    virtual void Dummy04();
    virtual void Dummy08();
    virtual void Dummy0C();
    virtual void Dummy10();
    virtual void Dummy14();
    virtual void Dummy18();
    virtual void Dummy1C();
    virtual void Dummy20();
    virtual void Dummy24();
    virtual void Dummy28();
    virtual void Dummy2C();
    virtual void Dummy30();
    virtual void Dummy34();
    virtual void Dummy38();
    virtual void Dummy3C();
    virtual void Dummy40();
    virtual void Dummy44();
    virtual void Dummy48();
    virtual void Dummy4C();
    virtual void Dummy50();
    virtual void Dummy54();
    virtual void Dummy58();
    virtual void Dummy5C();
    virtual void Dummy60();
    virtual void Dummy64();
    virtual void Dummy68();
    virtual void Dummy6C();
    virtual void Dummy70();
    virtual void Dummy74();
    virtual void Dummy78();
    virtual void Dummy7C();
    virtual void Dummy80();
    virtual void Dummy84();
    virtual void Dummy88();
    virtual void Dummy8C();
    virtual void Dummy90();
    virtual void Dummy94();
    virtual void Dummy98();
    virtual void Dummy9C();
    virtual void DummyA0();
    virtual void DummyA4();
    virtual void DummyA8();
    virtual void DummyAC();
    virtual void DummyB0();
    virtual void DummyB4();
    virtual void DummyB8();
    virtual void DummyBC();
    virtual void DummyC0();
    virtual void DummyC4();
    virtual void DummyC8();
    virtual void DummyCC();
    virtual void DummyD0();
    virtual void DummyD4();
    virtual void DummyD8();
    virtual void DummyDC();
    virtual int32_t GetMaxHealth();

    CObjectId GetTargetObjectId();
};

class CClientGameState {
public:
    CGameCreature* GetPlayerCreature();
    CGameCreature* GetCreatureById(const CObjectId& id);
};

class CAppManager {
public:
    uint8_t m_pad00[0xa0];
    CClientGameState* m_pClientState;

    CClientGameState* GetClientState() { return m_pClientState; }
};

extern CAppManager* g_pAppManager;

class CHudHealthBar {
public:
    void SetMaxValue(int32_t nMax);
    void SetCurrentValue(int32_t nVal, int32_t bForce);
};

class CHudTargetPanel {
public:
    uint8_t m_pad00[0x4ec];
    uint32_t m_bVisible : 1;
    uint32_t m_bTargetDead : 1;
    uint8_t m_pad4F0[0x1b4];
    CHudHealthBar m_HealthBar;

    void BaseUpdate(float fDeltaTime);
    void UpdateTargetHealth(float fDeltaTime);
};

void CHudTargetPanel::UpdateTargetHealth(float fDeltaTime) {
    BaseUpdate(fDeltaTime);
    CObjectId targetId = g_pAppManager->GetClientState()->GetPlayerCreature()->GetTargetObjectId();
    if (targetId.m_nId != g_InvalidObjectId.m_nId) {
        CGameCreature* pTarget = g_pAppManager->GetClientState()->GetCreatureById(targetId);
        if (pTarget != 0) {
            int32_t nMaxHealth = pTarget->GetMaxHealth();
            m_HealthBar.SetMaxValue(nMaxHealth);
            m_HealthBar.SetCurrentValue((int32_t)pTarget->m_fHealth, 0);
            m_bTargetDead = ((int32_t)pTarget->m_fHealth <= 0);
        }
    }
}
