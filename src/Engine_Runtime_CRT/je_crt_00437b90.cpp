// Function: je_crt_00437b90
// Address:  0x00437b90 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:46:19.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437b90
/*
 * Notes:
 * CCombatController::TryCounterAttack (0x00437B90, 296 bytes, Engine_Runtime_CRT.cpp) evaluates AI counter-attack eligibility against the current combat target and, when all timing, range, probability, and facing-cone checks pass, enqueues a counter-attack combat action event on the owning creature.
 * 
 * Parameters & Key Offsets:
 * - this (CCombatController*, ecx -> esi): creature combat controller.
 *   - +0x0004 m_pOwner (CNWSCreature*: +0x44 m_vPosition, +0x50 m_vFacing, +0x358 m_pActionQueue [PushEvent at 0x00443D80], vtable +0x11C GetActiveStyleId, vtable +0x124 GetAttackSubType).
 *   - +0x000C m_pTarget (CNWSCreature*: +0x44 m_vPosition, +0x620 m_pCombatStats -> +0x98 m_fDistance).
 *   - +0x0010 m_bCounterReady (int32_t), +0x0014 m_fCooldownTimer (float).
 *   - CheckCounterChance (0x00437620): takes float probability (0.3f).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* -> +0x1EC uint32_t m_nPauseState.
 * - CCombatActionEvent (0x40 bytes on stack, ctor 0x00435AA0): +0x00 m_nActionType (0x66), +0x08 m_nStyleId, +0x0C m_nSubType (uint8_t), +0x20 m_nFlags20 (0), +0x30 m_nPriority30 (1).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pTarget is null, m_nPauseState > 0, or m_bCounterReady == 0.
 * 2. Checks m_fCooldownTimer > 5.0f, 10.0f > m_pTarget->m_pCombatStats->m_fDistance, and CheckCounterChance(0.3f).
 * 3. Computes flattened direction vDir = SubVector3(m_pTarget->m_vPosition, m_pOwner->m_vPosition) (0x00402CE0), sets vDir.z = 0.0f, normalizes via 0x005C0A70, and checks the dot product with m_pOwner->m_vFacing >= 0.866f (~30-degree half-angle).
 * 4. Constructs a CCombatActionEvent on the stack, fills action type 0x66, active style ID, attack subtype, priority 1, and flags 0, and pushes it onto m_pOwner->m_pActionQueue.
 * 
 * Codegen Details:
 * - Using nested positive float guards (m_fCooldownTimer > 5.0f && 10.0f > m_fDistance && ...) reproduces the exact fld/fcomp operand order and test ah, 0x41 / 0x01; jne branches in a 0x4C-byte stack frame without /GS padding.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    void Normalize();
};

SVector3* SubVector3(SVector3* pOut, const SVector3* pA, const SVector3* pB);

class CCombatActionEvent {
public:
    int32_t m_nActionType;
    int32_t m_nPad04;
    int32_t m_nStyleId;
    uint8_t m_nSubType;
    uint8_t m_bPad0D;
    uint8_t m_bPad0E;
    uint8_t m_bPad0F;
    int32_t m_nPad10;
    int32_t m_nPad14;
    int32_t m_nPad18;
    int32_t m_nPad1C;
    int32_t m_nFlags20;
    int32_t m_nPad24;
    int32_t m_nPad28;
    int32_t m_nPad2C;
    int32_t m_nPriority30;
    int32_t m_nPad34;
    int32_t m_nPad38;
    int32_t m_nPad3C;

    CCombatActionEvent();
};

class CActionEventQueue {
public:
    void PushEvent(CCombatActionEvent* pEvent, int32_t nParam);
};

class CCreatureCombatStats {
public:
    unsigned char m_pad00[0x98];
    float m_fDistance;
};

class CNWSCreature {
public:
    unsigned char m_pad04[0x40];
    SVector3 m_vPosition;
    SVector3 m_vFacing;
    unsigned char m_pad5C[0x2FC];
    CActionEventQueue* m_pActionQueue;
    unsigned char m_pad35C[0x2C4];
    CCreatureCombatStats* m_pCombatStats;

    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual void VFunc028();
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual int32_t GetActiveStyleId();
    virtual void VFunc120();
    virtual uint8_t GetAttackSubType();
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x1EC];
    uint32_t m_nPauseState;
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CCombatController {
public:
    unsigned char m_pad00[0x04];
    CNWSCreature* m_pOwner;
    unsigned char m_pad08[0x04];
    CNWSCreature* m_pTarget;
    int32_t m_bCounterReady;
    float m_fCooldownTimer;

    int32_t CheckCounterChance(float fChance);
    void TryCounterAttack();
};

void CCombatController::TryCounterAttack() {
    if (!m_pTarget) {
        return;
    }
    if (g_pAppManager->m_pServerExoApp->m_nPauseState > 0) {
        return;
    }
    if (!m_bCounterReady) {
        return;
    }
    if (m_fCooldownTimer > 5.0f &&
        10.0f > m_pTarget->m_pCombatStats->m_fDistance &&
        CheckCounterChance(0.3f)) {
        SVector3 vDir;
        SubVector3(&vDir, &m_pTarget->m_vPosition, &m_pOwner->m_vPosition);
        vDir.z = 0.0f;
        vDir.Normalize();

        SVector3* pFacing = &m_pOwner->m_vFacing;
        float fDot = vDir.y * pFacing->y + vDir.z * pFacing->z + vDir.x * pFacing->x;
        if (fDot >= 0.866f) {
            CCombatActionEvent evt;
            evt.m_nActionType = 0x66;
            evt.m_nStyleId = m_pOwner->GetActiveStyleId();
            evt.m_nSubType = m_pOwner->GetAttackSubType();
            evt.m_nPriority30 = 1;
            evt.m_nFlags20 = 0;
            m_pOwner->m_pActionQueue->PushEvent(&evt, 0);
        }
    }
}
