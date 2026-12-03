// Function: je_game_00448560
// Address:  0x00448560 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:08:18.752Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448560
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall evade/dodge movement direction initializer (VA 0x00448560, 584 bytes, 1 stack arg `nMode`, `ret 0x4`, local frame 0x24). Operates on a controller struct with planar movement vector `m_vMoveDir` (+0x2c..+0x34), owner `GameObject*` (+0x38), target `ObjectId` (+0x3c), and discrete direction enum `m_nDirection` (+0x50). Owner and target `GameObject` structs store world position at +0x44 and facing orientation at +0x50. When `nMode != 0`, a 4-entry switch maps modes 1..4 relative to the owner's orientation: mode 1 sets `-vOrient` (dir 0, backward), mode 2 sets `+vOrient` (dir 1, forward), mode 3 sets `(-vOrient.y, vOrient.x)` (dir 3, 90 deg CCW), and mode 4 sets `(vOrient.y, -vOrient.x)` (dir 2, 90 deg CW); out-of-range modes skip direction updates and fall through to flattening `m_vMoveDir.z = 0.0f` and normalizing via `je_render_005c0a70`. When `nMode == 0` (auto/target-relative mode), it resolves `m_TargetId` through `GameApp::GetInstance()->GetObjectManager()->GetObjectById` (`[g_pApp+0xa0]`, `je_game_004611b0`). If a valid non-self target is found, it computes a vector away from a point projected behind the target (`owner.pos - (target.pos - target.orient * scale)`); otherwise it falls back to `-owner.orient`. Finally it flattens Z, normalizes `m_vMoveDir`, and passes `(vOrient, m_vMoveDir)` by value to `je_game_00447c50` to classify `m_nDirection`. Codegen details: MSVC 7.1 stack-packs the temporary `ObjectId` into the dead `nMode` parameter slot `[esp+0x38]`, inlines `ObjectId::operator=` with its `this != &o` check, tail-duplicates the `z=0; Normalize()` epilogue across switch cases, and requires `GameApp::GetInstance()->GetObjectManager()` so `s_pInstance` loads via `mov eax, ds:<addr>`, aligning register coloring through the epilogue.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& r) const { return Vec3(x - r.x, y - r.y, z - r.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    void Normalize();
};

struct ObjectId {
    uint32_t m_id;
    ObjectId() {}
    ObjectId(const ObjectId& o) { *this = o; }
    ObjectId& operator=(const ObjectId& o) {
        if (this != &o) {
            m_id = o.m_id;
        }
        return *this;
    }
};

struct GameObject {
    uint8_t m_pad00[0x44];
    Vec3 m_vPosition;
    Vec3 m_vOrientation;
    const Vec3& GetPosition() const { return m_vPosition; }
    const Vec3& GetOrientation() const { return m_vOrientation; }
};

struct ObjectManager {
    GameObject* GetObjectById(const ObjectId& id);
};

struct GameApp {
    uint8_t m_pad00[0xa0];
    ObjectManager* m_pObjectManager;
    static GameApp* s_pInstance;
    static GameApp* GetInstance() { return s_pInstance; }
    ObjectManager* GetObjectManager() { return m_pObjectManager; }
};

struct EvadeController {
    uint8_t m_pad00[0x2c];
    Vec3 m_vMoveDir;
    GameObject* m_pOwner;
    ObjectId m_TargetId;
    uint8_t m_pad40[0x10];
    int32_t m_nDirection;

    ObjectId GetTargetId() const { return m_TargetId; }
    int32_t ComputeDirection(Vec3 vOrient, Vec3 vDir);
    void sub_00448560(int32_t nMode);
};

void EvadeController::sub_00448560(int32_t nMode) {
    Vec3 vOrient = m_pOwner->GetOrientation();
    if (nMode != 0) {
        switch (nMode) {
        case 1:
            m_vMoveDir = -vOrient;
            m_nDirection = 0;
            break;
        case 2:
            m_vMoveDir = vOrient;
            m_nDirection = 1;
            break;
        case 3:
            m_vMoveDir.x = -vOrient.y;
            m_vMoveDir.y = vOrient.x;
            m_nDirection = 3;
            break;
        case 4:
            m_nDirection = 2;
            m_vMoveDir.y = -vOrient.x;
            m_vMoveDir.x = vOrient.y;
            break;
        }
        m_vMoveDir.z = 0.0f;
        m_vMoveDir.Normalize();
    } else {
        GameObject* pTarget = GameApp::GetInstance()->GetObjectManager()->GetObjectById(GetTargetId());
        if (pTarget != 0 && pTarget != m_pOwner) {
            m_vMoveDir = m_pOwner->GetPosition() - (pTarget->GetPosition() - pTarget->GetOrientation() * 1.5f);
        } else {
            m_vMoveDir = -m_pOwner->GetOrientation();
        }
        m_vMoveDir.z = 0.0f;
        m_vMoveDir.Normalize();
        m_nDirection = ComputeDirection(vOrient, m_vMoveDir);
    }
}
