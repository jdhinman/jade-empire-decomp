// Function: je_game_004bc7f0
// Address:  0x004bc7f0 (1030 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:38.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc7f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall actor look-at / proximity target update method (VA 0x004BC7F0, 1030 bytes, 301 instructions, 0 stack arguments, 0x30-byte local stack frame). Purpose: Evaluates nearby actors and interactive objects within a 4.0-unit radius (16.0f squared distance threshold) and updates the actor's active target via SetTarget (+thiscall je_game_004b7820). First checks virtual IsDead() (vtable +0xA4); if dead, immediately clears the target with SetTarget(g_InvalidObjId, 0.0f, 0). Otherwise copies the actor's world position from +0x44 (Vec3) and checks the active action flag at +0x588; if non-zero, queries the embedded action subobject at +0x58C (je_game_0046f240 and je_game_0046f370) and aborts early if either returned ID differs from the expected idle/default action constants. It then tests up to three target candidates in priority order, tracking the closest visible target via CanSee(target, 0) (je_game_004b7700) and squared 3D distance against bestDistSq (initialized to 16.0f): (1) the player object from g_pApp->GetWorld()->GetPlayer() (WorldManager at g_pApp+0xA0) when this actor's ID (+0x08) differs from the player's ID (+0x08); (2) the nearest living creature/NPC (spatial query type 2, radius 4.0f, flag 0 if player else 1, verified alive via vtable +0x18 -> vtable +0xA4); and (3) the nearest placeable/interactive object (spatial query type 9, radius 4.0f, flag 0). Target positions are read from target->GetTransform() (vtable +0x74) at offset +0x04. If a valid bestTarget is found, calls SetTarget(bestTarget, 4.0f, 0). Otherwise looks up an override timer entry for `this` in g_pApp->GetOverrideMap() (+0xEBA0) or falls back to m_nTimerId at +0x52C; if non-negative and expired per g_pApp->m_timerSub (+0x18), clears the target. ABI/codegen notes: Inline GetWorld()/GetOverrideMap() getters match MSVC 7.1 register selection across all spatial query branches; declaring `Vec3 diff` before `Vec3 myPos(0,0,0)` and `float distSq` before `float bestDistSq = 16.0f` reproduces the exact 0x30 stack layout and x87 FPU codegen without SEH.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    float LengthSq() const {
        return x * x + y * y + z * z;
    }
};

struct TransformData {
    uint32_t m_nField00;
    Vec3 m_vPos;
};

struct CreatureState {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual int32_t IsDead();
};

struct GameObject {
    uint32_t m_nField04;
    uint32_t m_nObjectId;
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual CreatureState* GetState();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual TransformData* GetTransform();
};

struct QueryIter {
    uint32_t m_handle;
    QueryIter();
    uint32_t* GetIdPtr();
};

struct WorldManager {
    GameObject* GetPlayer();
    QueryIter FindNearest(const Vec3& pos, int32_t objType, float radius, int32_t flag);
    GameObject* GetObjectById(uint32_t* pId);
};

struct OverrideEntry {
    uint32_t m_nKey;
    int32_t m_nValue;
};

struct OverrideMap {
    OverrideEntry* Find(void* key);
};

struct TimerSub {
    int32_t CheckExpired(int32_t timerId, int32_t flag);
};

struct AppManager {
    uint8_t m_pad00[0x18];
    TimerSub m_timerSub;
    uint8_t m_pad1c[0x84];
    WorldManager* m_pWorld;
    uint8_t m_padA4[0xeafc];
    OverrideMap* m_pOverrideMap;

    WorldManager* GetWorld() { return m_pWorld; }
    OverrideMap* GetOverrideMap() { return m_pOverrideMap; }
};

struct ActionSub {
    void GetFirst(uint32_t* out);
    void GetSecond(uint32_t* out);
};

extern uint32_t g_InvalidObjId;
extern uint32_t g_ActionConst1;
extern uint32_t g_ActionConst2;
extern AppManager* g_pApp;

struct Actor : public CreatureState {
    uint32_t m_nField04;
    uint32_t m_nObjectId;
    uint8_t m_pad0c[0x38];
    Vec3 m_vPosition;
    uint8_t m_pad50[0x4dc];
    int32_t m_nTimerId;
    uint8_t m_pad530[0x58];
    int32_t m_nHasAction;
    ActionSub m_actionSub;

    void SetTarget(uint32_t targetId, float range, int32_t flag);
    int32_t CanSee(GameObject* target, int32_t flag);
    void sub_004bc7f0();
};

void Actor::sub_004bc7f0() {
    uint32_t bestTarget = g_InvalidObjId;
    uint32_t curTarget = g_InvalidObjId;
    Vec3 diff;
    Vec3 myPos(0.0f, 0.0f, 0.0f);
    if (IsDead()) {
        SetTarget(g_InvalidObjId, 0.0f, 0);
        return;
    }
    float distSq;
    float bestDistSq = 16.0f;
    myPos = m_vPosition;
    if (m_nHasAction != 0) {
        uint32_t tmp;
        m_actionSub.GetFirst(&tmp);
        if (tmp != g_ActionConst1) {
            return;
        }
        m_actionSub.GetSecond(&tmp);
        if (tmp != g_ActionConst2) {
            return;
        }
    }
    if (m_nObjectId != g_pApp->GetWorld()->GetPlayer()->m_nObjectId) {
        curTarget = g_pApp->GetWorld()->GetPlayer()->m_nObjectId;
        GameObject* target = g_pApp->GetWorld()->GetPlayer();
        if (target != 0) {
            diff = myPos - target->GetTransform()->m_vPos;
            distSq = diff.LengthSq();
            if (distSq < bestDistSq && CanSee(target, 0)) {
                bestTarget = curTarget;
                bestDistSq = distSq;
            }
        }
    }
    if (m_nObjectId == g_pApp->GetWorld()->GetPlayer()->m_nObjectId) {
        curTarget = *g_pApp->GetWorld()->FindNearest(myPos, 2, 4.0f, 0).GetIdPtr();
    } else {
        curTarget = *g_pApp->GetWorld()->FindNearest(myPos, 2, 4.0f, 1).GetIdPtr();
    }
    GameObject* target = g_pApp->GetWorld()->GetObjectById(&curTarget);
    if (target != 0 && !target->GetState()->IsDead()) {
        diff = myPos - target->GetTransform()->m_vPos;
        distSq = diff.LengthSq();
        if (distSq < bestDistSq && CanSee(target, 0)) {
            bestTarget = curTarget;
            bestDistSq = distSq;
        }
    }
    curTarget = *g_pApp->GetWorld()->FindNearest(myPos, 9, 4.0f, 0).GetIdPtr();
    target = g_pApp->GetWorld()->GetObjectById(&curTarget);
    if (target != 0) {
        diff = myPos - target->GetTransform()->m_vPos;
        distSq = diff.LengthSq();
        if (distSq < bestDistSq && CanSee(target, 0)) {
            bestTarget = curTarget;
        }
    }
    if (bestTarget != g_InvalidObjId) {
        SetTarget(bestTarget, 4.0f, 0);
        return;
    }
    OverrideEntry* entry = g_pApp->GetOverrideMap()->Find(this);
    int32_t timerId = (entry != 0) ? entry->m_nValue : m_nTimerId;
    if (timerId >= 0 && g_pApp->m_timerSub.CheckExpired(timerId, 0)) {
        SetTarget(g_InvalidObjId, 0.0f, 0);
    }
}
