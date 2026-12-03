// Function: je_anim_004ec6b0
// Address:  0x004ec6b0 (513 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:32.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec6b0
/*
 * Notes:
 * Animation_Skeleton.cpp __thiscall method (VA 0x004EC6B0, 513 bytes, ret 0x4, 0x24-byte local frame) that updates an animation skeleton bone controller toward a nearby valid target relative to a passed 4-byte ObjectId handle. On entry, if the uint8_t bone index at [this+0x1144] is 0xFF (invalid/unassigned), the function returns immediately without querying the world. Otherwise it initializes a local ObjectId from the global invalid-ID sentinel and iterates through objects of type 4 within a 100.0f (0x42C80000) radius of the skeleton origin Vector3 at [this+0x44] by calling AppManager::GetWorld()->FindNearestObject ([g_pApp+0xA0], je_game_004246d0 -> je_game_004ad720) with an incrementing uint8_t index starting at 0. Each candidate ObjectId is resolved via GetObject (je_game_00461950) and cast via vtable slot +0x24. Non-null actors assert that their sub-data pointer at [actor+0x1C] is non-null (source line 0x168 / 360 via [g_pAssertSystem+0x8] -> je_res_006531f0) and must satisfy three checks: [subData+0xC0] != 0, vtable slot +0x94 != 0, and the spatial checker at [actor+0x198] (je_anim_004fe440) returning non-zero. For the first matching actor, it computes a Vector3 anchor via je_anim_004faec0(targetId) (passing ObjectId by value through its self-assignment-guarded copy constructor), resolves targetId via GetObject -> vtable +0x74 to read the target Vector3 at [holder+0x04], and computes delta = targetPos - anchor using x87 FPU arithmetic. It then zero-extends [this+0x1144] to query the bone controller via je_game_004e8220; if non-null, it calls SetTargetPoint(&anchor, 1) (je_crt_004c6be0) and SetLookDirection(delta, 1, 0, 360.0f) (je_game_004bf770, passing delta by value and 0x43B40000 = 360.0f), finishes with je_anim_004e64c0 on this, and returns. Using an inline AppManager::GetWorld() accessor causes MSVC 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) to materialize [g_pApp+0xA0] into ECX before argument pushes, matching all 155 target instructions cleanly.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;

struct ObjectId {
    uint32_t m_nId;

    ObjectId() : m_nId(g_nInvalidObjectId) {}
    ObjectId(const ObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

struct SearchHandle {
    uint32_t m_nRaw;
    SearchHandle();
    const uint32_t* GetObjectId();
};

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* expr);
};

struct AssertSystem {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AssertLogger* m_pLogger;
};

extern AssertSystem* g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

struct TargetSubData {
    uint8_t m_pad00[0xc0];
    uint32_t m_nActiveFlag;
};

struct TargetChecker {
    int32_t CheckPosition(const Vector3* pos);
};

struct TargetActor {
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
    virtual int32_t IsValidTarget();

    uint8_t m_pad04[0x18];
    TargetSubData* m_pSubData;
    uint8_t m_pad20[0x178];
    TargetChecker m_checker;

    Vector3 ComputeAnchor(ObjectId targetId);
};

struct PositionHolder {
    uint32_t m_nPad00;
    Vector3 m_vPos;
};

struct GameObjectProxy {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual TargetActor* AsActor();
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
    virtual PositionHolder* GetPositionHolder();
};

struct BoneController {
    void SetTargetPoint(const Vector3* pos, int32_t flag);
    void SetLookDirection(Vector3 dir, int32_t a, int32_t b, float speed);
};

struct WorldArea {
    SearchHandle FindNearestObject(const Vector3& origin, int32_t objectType, float radius, uint8_t index);
    GameObjectProxy* GetObject(const ObjectId& id);
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    WorldArea* m_pWorld;
    WorldArea* GetWorld() { return m_pWorld; }
};

extern AppManager* g_pApp;

struct AnimationSkeleton {
    uint8_t m_pad00[0x44];
    Vector3 m_vOrigin;
    uint8_t m_pad50[0x10f4];
    uint8_t m_nBoneIndex;

    BoneController* GetBoneController(int32_t index);
    void OnLookAtUpdated();
    void sub_004ec6b0(ObjectId targetId);
};

void AnimationSkeleton::sub_004ec6b0(ObjectId targetId) {
    if (m_nBoneIndex == 0xff) {
        return;
    }

    ObjectId candidateId;
    uint8_t nIndex = 0;
    candidateId.m_nId = *g_pApp->GetWorld()->FindNearestObject(m_vOrigin, 4, 100.0f, 0).GetObjectId();
    while (candidateId.m_nId != g_nInvalidObjectId) {
        TargetActor* pActor = g_pApp->GetWorld()->GetObject(candidateId)->AsActor();
        if (pActor != 0) {
            if (pActor->m_pSubData == 0) {
                g_pAssertSystem->m_pLogger->Report(0x168, g_szAssertFile, g_szAssertExpr);
            }
            if (pActor->m_pSubData->m_nActiveFlag != 0 &&
                pActor->IsValidTarget() != 0 &&
                pActor->m_checker.CheckPosition(&m_vOrigin) != 0) {
                Vector3 anchor;
                anchor.x = 0.0f;
                anchor.y = 0.0f;
                anchor.z = 0.0f;
                anchor = pActor->ComputeAnchor(targetId);

                PositionHolder* pHolder = g_pApp->GetWorld()->GetObject(targetId)->GetPositionHolder();
                const Vector3& targetPos = pHolder->m_vPos;
                Vector3 delta;
                delta.x = targetPos.x - anchor.x;
                delta.y = targetPos.y - anchor.y;
                delta.z = targetPos.z - anchor.z;

                BoneController* pCtrl = GetBoneController(m_nBoneIndex);
                if (pCtrl != 0) {
                    pCtrl->SetTargetPoint(&anchor, 1);
                    pCtrl->SetLookDirection(delta, 1, 0, 360.0f);
                }
                OnLookAtUpdated();
                return;
            }
        }
        nIndex++;
        candidateId.m_nId = *g_pApp->GetWorld()->FindNearestObject(m_vOrigin, 4, 100.0f, nIndex).GetObjectId();
    }
}
