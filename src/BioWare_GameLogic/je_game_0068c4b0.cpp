// Function: je_game_0068c4b0
// Address:  0x0068c4b0 (1095 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:18:13.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c4b0
/*
 * Notes:
 * ShipController::sub_0068c4b0 (BioWare_GameLogic.cpp, __thiscall, this in ECX, 0 stack args, x87 float math, 1095 B). It is a weapon-fire routine: it takes the active WeaponEntry (game manager weapon table indexed by m_pWeaponState->m_nWeaponIndex) and the TargetActor array. If the weapon type is not 13 it scans targets, skips inactive ones (byte at target+0x100), computes pos - target.GetPosition(), and keeps the nearest one by VectorLength, caching minDist, target position and a found flag; returns early when none is found. Then for every hardpoint (HardpointArray at +0x60, count at +0x64) it calls SpawnProjectile(weaponIndex, 1, i). For a live projectile it recomputes the muzzle position as hardpoint offset + ship position. For weapon type 13 or 7 it computes launch direction as hardpoint rotation * ship orientation (quaternion MulForward), adding scroll-speed/projectile-speed compensation on Y for type 13; otherwise it leads the target (targetPos.y += minDist/projSpeed * scrollSpeed), builds target-pos, normalizes it and uses it as direction. It stores the direction on the projectile, and when the projectile has a SceneObject it converts the direction to Euler angles -- atan2 for yaw with a 180-degree flip when Y is negative, asin for pitch, both scaled by 57.29578 rad-to-deg -- and calls SetOrientation(QuatFromEuler(...)), then Launch(this, 0) and clears the projectile field at +0x50. The qz fix lives in the inlined MulForward: the fenced temporaries are scheduling hints only, behaviour is unchanged.
 */

#include "je_common.h"
#include <math.h>

struct Vec3;
extern "C" float VectorLength(const Vec3* v);
extern Vec3 g_vZero;

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Divide(float s);
    void Normalize() {
        float len = VectorLength(this);
        if (len >= 1e-6f) {
            Divide(len);
        } else {
            *this = g_vZero;
        }
    }
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    Vec3 res;
    res.x = a.x + b.x;
    res.y = a.y + b.y;
    res.z = a.z + b.z;
    return res;
}

struct BioQuat {
    float w, x, y, z;
    __forceinline Vec3 MulForward(const BioQuat& b) const {
        const float* a = &w;
        const float* bp = &b.w;
        float qw = a[0] * bp[0] - a[1] * bp[1] - a[2] * bp[2] - a[3] * bp[3];
        float qx = a[2] * bp[3] + a[0] * bp[1] + a[1] * bp[0] - a[3] * bp[2];
        float qy = a[0] * bp[2] - a[1] * bp[3] + a[3] * bp[1] + a[2] * bp[0];
        float t = a[1] * bp[2];
        __assume(t == t);
        float aw = a[0];
        __assume(aw == aw);
        float qz = t + aw * bp[3] - a[2] * bp[1] + a[3] * bp[0];
        Vec3 v;
        v.x = (qy * qx - qz * qw) * 2.0f;
        v.y = 1.0f - (qz * qz + qx * qx) * 2.0f;
        v.z = (qz * qy + qx * qw) * 2.0f;
        return v;
    }
};

extern BioQuat QuatFromEuler(float yaw, float pitch, float roll);

struct SceneObject {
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
    virtual BioQuat SetOrientation(BioQuat q);
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
    virtual BioQuat GetOrientation();
};

struct Hardpoint {
    uint32_t pad00[2];
    Vec3 m_vOffset;
    BioQuat m_qRotation;
};

struct HardpointArray {
    Hardpoint** element;
    int32_t num;
    Hardpoint*& operator[](int32_t idx) { return element[idx]; }
};

struct WeaponState {
    uint32_t pad00[7];
    int32_t m_nWeaponIndex;
};

struct WeaponEntry {
    uint32_t pad00[17];
    int32_t m_nType;
    uint32_t pad48[15];
};

struct TargetActor {
    uint8_t pad00[0x100];
    uint8_t m_bInactive;
    uint8_t pad101[0x197];
    Vec3 GetPosition();
};

struct GameManager {
    uint8_t pad00[0x434];
    float m_fScrollSpeed;
    uint8_t pad438[0x8];
    int32_t m_nTargetCount;
    TargetActor* m_pTargets;
    uint8_t pad448[0x20974];
    WeaponEntry* m_pWeaponTable;
};

extern GameManager* g_pGameMgr;

struct ShipController;

struct Projectile {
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
    virtual void Launch(ShipController* owner, int32_t flag);

    uint32_t pad04;
    float m_fSpeed;
    uint32_t pad0c;
    SceneObject* m_pObject;
    uint8_t pad14[0x2c];
    Vec3 m_vDirection;
    uint32_t pad4c;
    int32_t m_nField50;
};

struct ShipController {
    uint8_t pad00[0x10];
    SceneObject* m_pObject;
    uint8_t pad14[0x4c];
    HardpointArray m_Hardpoints;
    uint8_t pad68[0x7c];
    WeaponState* m_pWeaponState;

    Projectile* SpawnProjectile(int32_t weaponIndex, int32_t flag, int32_t hardpointIndex);
    void sub_0068c4b0();
};

void ShipController::sub_0068c4b0() {
    WeaponEntry* entry = &g_pGameMgr->m_pWeaponTable[m_pWeaponState->m_nWeaponIndex];
    TargetActor* targets = g_pGameMgr->m_pTargets;
    Vec3 pos = m_pObject->GetPosition();
    bool foundTarget = false;
    Vec3 targetPos(0.0f, 0.0f, 0.0f);
    float minDist = 3.402823466e+38f;
    Vec3 launchDir(0.0f, 0.0f, 0.0f);

    if (entry->m_nType != 13) {
        for (int32_t i = 0; i < g_pGameMgr->m_nTargetCount; ++i) {
            if (targets[i].m_bInactive == 0) {
                Vec3 diff = pos - targets[i].GetPosition();
                if (VectorLength(&diff) < minDist) {
                    minDist = VectorLength(&diff);
                    targetPos = targets[i].GetPosition();
                    foundTarget = true;
                }
            }
        }
        if (!foundTarget) {
            return;
        }
    }

    for (int32_t i = 0; i < m_Hardpoints.num; ++i) {
        Projectile* proj = SpawnProjectile(m_pWeaponState->m_nWeaponIndex, 1, i);
        if (proj != 0) {
            pos = m_Hardpoints[i]->m_vOffset + m_pObject->GetPosition();
            if (entry->m_nType == 13 || entry->m_nType == 7) {
                launchDir = m_Hardpoints[i]->m_qRotation.MulForward(m_pObject->GetOrientation());
                if (entry->m_nType == 13) {
                    launchDir.y += g_pGameMgr->m_fScrollSpeed / proj->m_fSpeed;
                }
            } else {
                targetPos.y += (minDist / proj->m_fSpeed) * g_pGameMgr->m_fScrollSpeed;
                Vec3 dir;
                dir.x = targetPos.x - pos.x;
                dir.y = targetPos.y - pos.y;
                dir.z = targetPos.z - pos.z;
                dir.Normalize();
            }
            proj->m_vDirection = launchDir;
            SceneObject* projObj = proj->m_pObject;
            if (projObj != 0) {
                float yawOffset = (launchDir.y < 0.0f) ? 180.0f : 0.0f;
                projObj->SetOrientation(QuatFromEuler(
                    yawOffset - (float)atan2((double)launchDir.x, (double)launchDir.y) * 57.29578f,
                    (float)asin((double)launchDir.z) * 57.29578f,
                    0.0f));
            }
            proj->Launch(this, 0);
            proj->m_nField50 = 0;
        }
    }
}
