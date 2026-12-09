// Function: je_game_00447ce0
// Address:  0x00447ce0 (710 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:08:05.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447ce0
/*
 * Notes:
 * CCreatureSinkEffect::Update (0x00447ce0, 710 bytes, __thiscall) drives the per-tick environmental hazard sinking and fade-out sequence for a creature trapped in a lethal sink hazard (such as quicksand or a swallow-into-ground effect).
 * 
 * Key state and struct layout:
 * - this+0x00 (m_pCreature): owning CNWSCreature* (vtable +0x7C GetAI(), +0xCC GetModel(); fields +0x44 m_vPosition, +0x470 m_fMaxHealth, +0x574 m_pHazard with origin vector at +0x14).
 * - this+0x0C (m_fMaxDepth): cumulative sink depth threshold that triggers lethal completion.
 * - this+0x18 (m_nVfxId): uint16_t visual effect handle destroyed via VisualEffect_Destroy upon completion.
 * - this+0x1C (m_fCurrentDepth): accumulated vertical sink distance, incremented by 0.2f each tick after step 0.
 * - this+0x20 (m_nStepCount): integer phase counter (0 = initial launch/offset step, >=1 = active sinking, reset to 0 on completion).
 * - this+0x24 (m_vCurrentPos): cached world-space CVector position updated each tick.
 * 
 * Algorithm and side effects:
 * 1. Validates m_pCreature->GetModel() and its primary node (index 0xFF); returns early if either is null.
 * 2. Applies combat states 7 and 6 (duration 2.0f) and clears the creature's AI action queue.
 * 3. On the first tick (m_nStepCount < 1), computes the normalized direction from the hazard origin to the creature's position, displaces the creature 3.0f units along that vector via SetPosition(vDir, 1), increments m_nStepCount, and stores the position in m_vCurrentPos.
 * 4. On subsequent ticks (m_nStepCount >= 1), lowers m_vCurrentPos.z by 0.2f, updates the creature position, advances m_fCurrentDepth by 0.2f, and fades node 0xFF (and optional secondary node 0xFE) alpha by -0.02f clamped to 0.0f.
 * 5. Once m_fCurrentDepth >= m_fMaxDepth, zeroes alpha on nodes 0xFF and 0xFE, destroys m_nVfxId, refreshes the player's combat camera via g_pAppManager->m_pWorld->GetPlayerCreature(0), applies combat state 0x29 (duration 2.0f), kills the creature via ModifyHealth((float)(-2 * (int)m_fMaxHealth), 0), and resets m_nStepCount to 0.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2) inlines CVector::operator-, operator*, and operator+ into the 0x2C-byte stack frame, evaluates 0.0f > fAlpha as fld 0.0f / fcomp fAlpha / test ah,0x41 / jne, and lowers (int)m_fMaxHealth * -2 via inline fnstcw/fldcw/fistp/neg/add/fild.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    __forceinline CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    __forceinline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
    __forceinline CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
    __forceinline CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
    void Normalize();
};

struct CModelNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void SetAlpha(float fAlpha) = 0;          // +0x114
    virtual float GetAlpha() = 0;                     // +0x118
};

struct CCreatureModel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual CModelNode* GetNode(int nIndex) = 0;      // +0x0C
};

struct CCreatureAI {
    void ClearActions();
};

struct CHazardVolume {
    uint8_t m_pad00[0x14];
    CVector m_vOrigin;
};

struct CNWSCreature {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureAI* GetAI() = 0;                 // +0x7C
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual CCreatureModel* GetModel() = 0;           // +0xCC

    uint8_t m_pad04[0x40];
    CVector m_vPosition;                              // +0x44
    uint8_t m_pad50[0x420];
    float m_fMaxHealth;                               // +0x470
    uint8_t m_pad474[0x100];
    CHazardVolume* m_pHazard;                         // +0x574

    void AddCombatState(int nState, int nParam1, int nParam2, float fDuration);
    void SetPosition(const CVector& vPos, int bUpdate);
    void VisualEffect_Destroy(uint16_t nVfxId);
    void RefreshCombatCamera();
    void ModifyHealth(float fDelta, int nFlags);
};

struct CWorldManager {
    CNWSCreature* GetPlayerCreature(int nIndex);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CWorldManager* m_pWorld;
};

extern CAppManager* g_pAppManager;

struct CCreatureSinkEffect {
    CNWSCreature* m_pCreature;    // +0x00
    uint8_t m_pad04[0x08];
    float m_fMaxDepth;            // +0x0C
    uint8_t m_pad10[0x08];
    uint16_t m_nVfxId;            // +0x18
    uint16_t m_pad1A;
    float m_fCurrentDepth;        // +0x1C
    int m_nStepCount;             // +0x20
    CVector m_vCurrentPos;        // +0x24

    void Update();
};

void CCreatureSinkEffect::Update() {
    CCreatureModel* pModel = m_pCreature->GetModel();
    if (!pModel || !pModel->GetNode(0xFF)) {
        return;
    }

    m_pCreature->AddCombatState(7, 0, -1, 2.0f);
    m_pCreature->AddCombatState(6, 0, -1, 2.0f);
    m_pCreature->GetAI()->ClearActions();

    if (m_nStepCount < 1) {
        CVector vDir = m_pCreature->m_vPosition - m_pCreature->m_pHazard->m_vOrigin;
        vDir.Normalize();
        vDir = (vDir * 3.0f) + m_pCreature->m_vPosition;
        m_pCreature->SetPosition(vDir, 1);
        m_nStepCount++;
        m_vCurrentPos = vDir;
    } else {
        CVector vPos = m_vCurrentPos;
        vPos.z -= 0.2f;
        m_pCreature->SetPosition(vPos, 1);
        m_fCurrentDepth += 0.2f;
        m_vCurrentPos = vPos;

        float fAlpha = pModel->GetNode(0xFF)->GetAlpha() - 0.02f;
        if (0.0f > fAlpha) {
            fAlpha = 0.0f;
        }
        pModel->GetNode(0xFF)->SetAlpha(fAlpha);
        if (pModel->GetNode(0xFE)) {
            pModel->GetNode(0xFE)->SetAlpha(fAlpha);
        }
    }

    if (m_fCurrentDepth >= m_fMaxDepth) {
        pModel->GetNode(0xFF)->SetAlpha(0.0f);
        if (pModel->GetNode(0xFE)) {
            pModel->GetNode(0xFE)->SetAlpha(0.0f);
        }
        m_pCreature->VisualEffect_Destroy(m_nVfxId);
        g_pAppManager->m_pWorld->GetPlayerCreature(0)->RefreshCombatCamera();
        m_pCreature->AddCombatState(0x29, 0, -1, 2.0f);
        m_pCreature->ModifyHealth((float)(-2 * (int)m_pCreature->m_fMaxHealth), 0);
        m_nStepCount = 0;
    }
}
