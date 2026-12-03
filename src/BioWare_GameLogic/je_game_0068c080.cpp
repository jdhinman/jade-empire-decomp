// Function: je_game_0068c080
// Address:  0x0068c080 (1071 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:19:19.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c080
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall projectile firing method (VA 0x0068C080, 1071 bytes, 281 instructions, local_frame=0xA4, 0 stack args) on a FlyerWeapon/shooter entity used in the Jade Empire scrolling shooter minigame. Reads the active weapon index from [this+0xE4]->m_nWeaponIndex (+0x18) to index a 0x84-byte WeaponConfig entry in g_pWorldManager->m_pWeaponConfigs (+0x20DBC), caches g_pWorldManager->m_pTargets (+0x444, stride 0x298), and fetches the shooter position via [this+0x10]->GetPosition() (vtable +0xAC, sret Vector3). For homing/aimed weapon types (config->m_nType at +0x44 != 13), scans g_pWorldManager->m_nTargetCount (+0x440) targets, skipping entries with m_bInactive (+0x100) != 0, to select the closest target position via TargetEntry::GetTargetPosition() (je_game_00685c00) and Vec3_Length (je_render_005c09a0); aborts early if no active target is found. Then iterates j = 0 .. m_aEmitters.m_nCount ([this+0x58]), spawning each projectile via SpawnProjectile(weaponIdx, 0, j) (je_game_00686610). For non-null projectiles, computes launch position as m_aEmitters[j]->m_vOffset (+0x08) + m_pVisualObject->GetPosition(). When m_nType == 13 (forward-firing), queries emitter transform via vtable +0x0C with an identity (w,x,y,z) quaternion, extracts the rotated +Y forward vector, zeroes dir.z, and adds m_fScrollSpeed (+0x434) / proj->m_fSpeed (+0x08) to dir.y when m_fSpeed != 0.0f. Otherwise leads targetPos.y by (bestDist / m_fSpeed) * m_fScrollSpeed, computes dir = targetPos - pos, and normalizes via Vec3::operator/= (je_render_005c0cc0) when length >= 1e-6f (falling back to g_vDefaultDir if near-zero). Writes proj->m_vDirection (+0x40), orients proj->m_pVisualObject (+0x10) via vtable +0xA0 with Quat_FromEuler(atan2(dir.x, dir.y) * -57.29578f, asin(dir.z) * 57.29578f, 0.0f) (je_crt_006b3960 _CIasin + je_render_005c4cc0), invokes proj->OnLaunch(this, emitter) (vtable +0x28), and clears proj->m_nField50 (+0x50) = 0. ABI/codegen notes: EmitterArray::operator[] returning Emitter*& with a free inline Vec3 operator+ triggers pre-call address computation into EBP with Pentium 4 (/G7) add-doubling for j*4 and fld [ecx] / fadd [eax] ordering; caching proj->m_pVisualObject before atan2 reproduces the EBP spill at [esp+0x78] and exact 0xA4 stack frame.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 : Vector3 {
    Vec3() {}
    Vec3(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
    void operator/=(float s);
    
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    Vec3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

extern float Vec3_Length(const Vec3& v);
extern Vec3 g_vDefaultDir;

struct Quat {
    float w, x, y, z;
    Quat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
    Vec3 GetForward() const {
        Vec3 r;
        r.x = 2.0f * (y * x - w * z);
        r.y = 1.0f - 2.0f * (x * x + z * z);
        r.z = 2.0f * (z * y + w * x);
        return r;
    }
};

extern Quat Quat_FromEuler(float yawDeg, float pitchDeg, float rollDeg);

struct VisualObject {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual Quat SetOrientation(Quat q);
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
};

struct Emitter {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void GetTransform(Vec3* pos, Quat* rot);
    uint32_t m_nPad04;
    Vec3 m_vOffset;
};

struct FlyerWeapon;

struct Projectile {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24();
    virtual void OnLaunch(FlyerWeapon* owner, Emitter* emitter);
    uint32_t m_nPad04;
    float m_fSpeed;
    uint32_t m_nPad0C;
    VisualObject* m_pVisualObject;
    uint8_t m_pad14[0x2c];
    Vec3 m_vDirection;
    uint32_t m_nPad4C;
    uint32_t m_nField50;
};

struct TargetEntry {
    uint8_t m_pad00[0x100];
    uint8_t m_bInactive;
    uint8_t m_pad101[0x197];
    Vec3 GetTargetPosition();
};

struct WeaponConfig {
    uint8_t m_pad00[0x44];
    int32_t m_nType;
    uint8_t m_pad48[0x3c];
};

struct WorldManager {
    uint8_t m_pad00[0x434];
    float m_fScrollSpeed;
    uint8_t m_pad438[0x08];
    int32_t m_nTargetCount;
    TargetEntry* m_pTargets;
    uint8_t m_pad448[0x20974];
    WeaponConfig* m_pWeaponConfigs;
};

extern WorldManager* g_pWorldManager;

struct WeaponState {
    uint8_t m_pad00[0x18];
    int32_t m_nWeaponIndex;
};

struct EmitterArray {
    Emitter** m_pData;
    int32_t m_nCount;
    Emitter*& operator[](int32_t idx) { return m_pData[idx]; }
};

struct FlyerWeapon {
    uint8_t m_pad00[0x10];
    VisualObject* m_pVisualObject;
    uint8_t m_pad14[0x40];
    EmitterArray m_aEmitters;
    uint8_t m_pad5C[0x88];
    WeaponState* m_pWeaponState;

    Projectile* SpawnProjectile(int32_t weaponIndex, int32_t flags, int32_t emitterIndex);
    void sub_0068c080();
};

void FlyerWeapon::sub_0068c080() {
    WeaponConfig* config = &g_pWorldManager->m_pWeaponConfigs[m_pWeaponState->m_nWeaponIndex];
    TargetEntry* targets = g_pWorldManager->m_pTargets;
    Vec3 pos = m_pVisualObject->GetPosition();

    bool foundTarget = false;
    Vec3 dir(0.0f, 0.0f, 0.0f);
    Vec3 targetPos(0.0f, 0.0f, 0.0f);
    float bestDist = 3.402823466e+38f;

    if (config->m_nType != 13) {
        for (int32_t i = 0; i < g_pWorldManager->m_nTargetCount; ++i) {
            if (targets[i].m_bInactive == 0) {
                Vec3 diff = pos - targets[i].GetTargetPosition();
                if (Vec3_Length(diff) < bestDist) {
                    bestDist = Vec3_Length(diff);
                    targetPos = targets[i].GetTargetPosition();
                    foundTarget = true;
                }
            }
        }
        if (!foundTarget) {
            return;
        }
    }

    for (int32_t j = 0; j < m_aEmitters.m_nCount; ++j) {
        Projectile* proj = SpawnProjectile(m_pWeaponState->m_nWeaponIndex, 0, j);
        if (proj != 0) {
            pos = m_aEmitters[j]->m_vOffset + m_pVisualObject->GetPosition();
            if (config->m_nType == 13) {
                Quat rot;
                Vec3 dummyPos(0.0f, 0.0f, 0.0f);
                m_aEmitters[j]->GetTransform(&dummyPos, &rot);
                dir = rot.GetForward();
                dir.z = 0.0f;
                if (proj->m_fSpeed != 0.0f) {
                    dir.y += g_pWorldManager->m_fScrollSpeed / proj->m_fSpeed;
                }
            } else {
                targetPos.y += (bestDist / proj->m_fSpeed) * g_pWorldManager->m_fScrollSpeed;
                dir = targetPos - pos;
                float len = Vec3_Length(dir);
                if (len >= 1e-6f) {
                    dir /= len;
                } else {
                    dir = g_vDefaultDir;
                }
            }
            proj->m_vDirection = dir;
            VisualObject* projVis = proj->m_pVisualObject;
            float yaw = (float)atan2((double)dir.x, (double)dir.y);
            projVis->SetOrientation(Quat_FromEuler(yaw * -57.29578f, (float)asin((double)dir.z) * 57.29578f, 0.0f));
            proj->OnLaunch(this, m_aEmitters[j]);
            proj->m_nField50 = 0;
        }
    }
}
