// Function: je_game_00446bd0
// Address:  0x00446bd0 (926 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:07:20.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00446bd0
/*
 * Notes:
 * Role & Subsystem:
 * CCombatCD::ProcessWeaponHit (BioWare_GameLogic.cpp) resolves a detected melee/weapon collision event between an attacking creature and a defending creature during Jade Empire combat collision detection, computing the visual hit position, triggering impact VFX, classifying frontal hits, clearing blocking/defensive states, dispatching damage resolution, and triggering combat follow-up actions.
 * 
 * Parameters & Key Struct Offsets:
 * - nAttackIndex (int, stack +0x04): index into the 32-byte CAttackRecord array (stride 0x20: +0x00 m_oidAttacker, +0x04 m_oidDefender).
 * - nBodyPart (int, stack +0x08): hit model part index into CCreature->m_pModelInfo (+0x37c) -> m_ppParts (+0x14) -> CModelPart->m_vCenter (+0x60).
 * - pAttacks (CAttackRecord*, stack +0x0c): base pointer to active attack collision records.
 * - CCreature fields: m_vPos (+0x44), m_vFacing (+0x50), m_pModelInfo (+0x37c), m_nAttackState (+0x62c), vtable+0x28 IsPlayer().
 * - CAppManager->m_pWorld (+0xa0) -> m_pCameraMgr (+0x124, vtable+0x2c GetOrientation()), GetObjectById(), GetEffectSystem().
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes vHitPos (GameVec3), quadMesh (48-byte CQuadMesh of 4 GameVec3 vertices), and bFrontHit (0).
 * 2. Resolves attacker and defender CCreature pointers via CGameWorld::GetObjectById + CGameObject::AsCreature (vtable+0x18); returns immediately if either is null.
 * 3. Computes vHitPos = m_ppParts[nBodyPart]->m_vCenter - (cameraOrientation.GetForward() * 0.1f) to pull the impact point slightly toward the camera so VFX are not clipped by defender geometry.
 * 4. If the attacker is the player or slow-motion mode is active, spawns hit visual effect ID 0x2249 at vHitPos via CEffectSystem::SpawnHitEffect.
 * 5. For body part indices 8 or 9 (weapon/hand parts), fetches CModelPart::GetWeaponBox (vtable+0x88); if non-null, copies its 48-byte bounds into quadMesh and evaluates VectorCross on the quad edges (result unused in release build).
 * 6. Computes the dot product of VectorNormalize(attackerPos - defenderPos) against defender->m_vFacing; sets bFrontHit = 1 when 0.0f < dot < 1.0f.
 * 7. If defender has state 2, clears state 0x1d; dispatches ApplyCombatHit(nAttackIndex, pAttacks, &vHitPos, bFrontHit, nBodyPart); and if attacker->m_nAttackState == 1 and attacker lacks state 0x1b, triggers attacker->TriggerFollowup().
 * 
 * Compiler & Codegen Details (MSVC 7.1 /O2):
 * Local frame is 0x68 bytes with no /GS cookie (quadMesh uses four GameVec3 members rather than a byte array). Using inline CCreature::DotFacing keeps m_vFacing.x as an indexed memory operand (OP_ADD ebx+0x50) against the zero-offset return pointer [eax] of VectorNormalize, matching MSVC's exact x87 fld/fmul operand order across all three dot-product terms while tail-merging the dot product after both weapon-box and non-box branches.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3 operator*(float fScale) const {
        return GameVec3(x * fScale, y * fScale, z * fScale);
    }
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct GameQuat {
    float x;
    float y;
    float z;
    float w;

    GameVec3 GetForward() const;
};

struct CQuadMesh {
    GameVec3 m_v0;
    GameVec3 m_v1;
    GameVec3 m_v2;
    GameVec3 m_v3;

    CQuadMesh()
        : m_v0(0.0f, 0.0f, 0.0f),
          m_v1(0.0f, 0.0f, 0.0f),
          m_v2(0.0f, 0.0f, 0.0f),
          m_v3(0.0f, 0.0f, 0.0f) {}

    GameVec3* GetVertex(int nIndex);
};

struct CWeaponBox {
    const CQuadMesh* GetBounds();
};

struct CModelPart {
    virtual ~CModelPart();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual CWeaponBox* GetWeaponBox(); // vtable + 0x88

    uint8_t m_pad04[0x5c];
    GameVec3 m_vCenter; // +0x60
};

struct CModelInfo {
    uint8_t m_pad00[0x14];
    CModelPart** m_ppParts; // +0x14
};

struct CCreature {
    virtual ~CCreature();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual int IsPlayer(); // vtable + 0x28

    uint8_t m_pad04[0x40];
    GameVec3 m_vPos;    // +0x44
    GameVec3 m_vFacing; // +0x50
    uint8_t m_pad5C[0x320];
    CModelInfo* m_pModelInfo; // +0x37c
    uint8_t m_pad380[0x2ac];
    int m_nAttackState; // +0x62c

    float DotFacing(const GameVec3& v) const {
        return v.x * m_vFacing.x + v.y * m_vFacing.y + v.z * m_vFacing.z;
    }

    int HasState(int nState);
    void ClearState(int nState);
    void TriggerFollowup();
};

struct CGameObject {
    virtual ~CGameObject();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual CCreature* AsCreature(); // vtable + 0x18
};

struct CCameraManager {
    virtual ~CCameraManager();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual GameQuat GetOrientation(); // vtable + 0x2c
};

struct CEffectSystem {
    void SpawnHitEffect(int nEffectId, int nParam1, int nParam2, GameVec3* pPos, int nParam3, int nParam4);
};

struct CObjectId {
    uint32_t m_nId;
};

struct CGameWorld {
    uint8_t m_pad00[0x124];
    CCameraManager* m_pCameraMgr; // +0x124

    CGameObject* GetObjectById(CObjectId* pOid);
    CEffectSystem* GetEffectSystem();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld; // +0xa0
};

extern CAppManager* g_pAppManager;

struct CAttackRecord {
    CObjectId m_oidAttacker; // +0x00
    CObjectId m_oidDefender; // +0x04
    uint8_t m_pad08[0x18];
}; // size 0x20

extern "C" int __cdecl IsSlowMoActive();
extern "C" GameVec3 __cdecl VectorCross(const GameVec3& a, const GameVec3& b);
extern "C" GameVec3 __cdecl VectorNormalize(const GameVec3& v);
extern "C" void __cdecl ApplyCombatHit(int nAttackIndex, CAttackRecord* pAttacks, GameVec3* pHitPos, int bFrontHit, int nBodyPart);

class CCombatCD {
public:
    void ProcessWeaponHit(int nAttackIndex, int nBodyPart, CAttackRecord* pAttacks);
};

void CCombatCD::ProcessWeaponHit(int nAttackIndex, int nBodyPart, CAttackRecord* pAttacks) {
    GameVec3 vHitPos(0.0f, 0.0f, 0.0f);
    CQuadMesh quadMesh;
    int bFrontHit = 0;

    CGameWorld* pWorld = g_pAppManager->m_pWorld;
    CCreature* pAttacker = pWorld->GetObjectById(&pAttacks[nAttackIndex].m_oidAttacker)->AsCreature();
    CCreature* pDefender = g_pAppManager->m_pWorld->GetObjectById(&pAttacks[nAttackIndex].m_oidDefender)->AsCreature();

    if (!pAttacker || !pDefender) {
        return;
    }

    CModelPart** ppParts = pDefender->m_pModelInfo->m_ppParts;
    GameVec3 vPartPos = ppParts[nBodyPart]->m_vCenter;
    vHitPos = vPartPos - (g_pAppManager->m_pWorld->m_pCameraMgr->GetOrientation().GetForward() * 0.1f);

    if (pAttacker->IsPlayer() || IsSlowMoActive()) {
        CGameWorld* pFxWorld = g_pAppManager->m_pWorld;
        pFxWorld->GetEffectSystem()->SpawnHitEffect(0x2249, 1, 1, &vHitPos, 0, 0);
    }

    CWeaponBox* pBox = NULL;
    if (nBodyPart == 9 || nBodyPart == 8) {
        CModelPart* pPart = NULL;
        switch (nBodyPart) {
        case 8:
            pPart = pDefender->m_pModelInfo->m_ppParts[8];
            break;
        case 9:
            pPart = pDefender->m_pModelInfo->m_ppParts[9];
            break;
        }
        pBox = pPart->GetWeaponBox();
    }

    float fDot;
    if (pBox) {
        quadMesh = *pBox->GetBounds();
        VectorCross(*quadMesh.GetVertex(1) - *quadMesh.GetVertex(2), *quadMesh.GetVertex(0) - *quadMesh.GetVertex(1));
        fDot = pDefender->DotFacing(VectorNormalize(pAttacker->m_vPos - pDefender->m_vPos));
    } else {
        fDot = pDefender->DotFacing(VectorNormalize(pAttacker->m_vPos - pDefender->m_vPos));
    }

    if (fDot > 0.0f && fDot < 1.0f) {
        bFrontHit = 1;
    }

    if (pDefender->HasState(2)) {
        pDefender->ClearState(0x1d);
    }

    ApplyCombatHit(nAttackIndex, pAttacks, &vHitPos, bFrontHit, nBodyPart);

    if (pAttacker->m_nAttackState == 1 && !pAttacker->HasState(0x1b)) {
        pAttacker->TriggerFollowup();
    }
}
