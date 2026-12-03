// Function: je_game_0068d840
// Address:  0x0068d840 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:45.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068d840
/*
 * Notes:
 * Purpose: Spawns and initializes projectiles for every emitter node attached to a launcher/weapon object (BioWare_GameLogic.cpp, sub_0068d840). For each emitter index i in [0, m_aEmitters.num), it spawns a projectile via je_game_00686610(m_pConfig->m_nProjectileId, 1, i), queries the launcher transform position (vtable +0xac) and orientation (vtable +0xb0), composes the emitter's local (w,x,y,z) quaternion offset (CEmitterNode +0x14) with the launcher orientation, and extracts the rotated +Y forward axis vector. It then adds a global Y-axis velocity/bias term (g_pGlobalConfig->m_fGravityOrBias at +0x434 divided by proj->m_fSpeed at +0x08) and stores the resulting direction at proj->m_vDirection (+0x40). If the projectile has a transform object (proj->m_pTransform at +0x10), it converts the direction vector to Euler degrees (yaw = (dir.y < 0 ? 180 : 0) - atan2(dir.x, dir.y)*57.29578f, pitch = asin(dir.z)*57.29578f, roll = 0.0f) via je_render_005c4cc0 and applies the resulting quaternion via SetOrientation (vtable +0xa0). Finally, it binds the launcher as owner via vtable +0x28, resets proj->m_nState (+0x50) to 0, calls je_game_00685cf0, and sets a 2.0f fallback parameter via vtable +0x24 if that check returns false.
 * 
 * Struct offsets: CLauncher (+0x10 m_pTransform, +0x60 CExoArrayList<CEmitterNode*> m_aEmitters with element at +0x60 and num at +0x64, +0xe4 m_pConfig); CLauncherConfig (+0x1c m_nProjectileId); CEmitterNode (+0x14 Quat m_qOffset in w,x,y,z order); CProjectile (+0x08 m_fSpeed, +0x10 m_pTransform, +0x40 Vector3 m_vDirection, +0x50 m_nState, vtable +0x24/+0x28); CTransformObject (vtable +0xa0 SetOrientation, +0xac GetPosition, +0xb0 GetOrientation); CGlobalConfig (+0x434 float bias).
 * 
 * ABI/codegen rationale: __thiscall member function with 0x5c stack frame and no SEH frame. Using CExoArrayList::operator[] preserves the address calculation (lea ebx,[ecx+ebp*4]) across GetOrientation(), keeping the returned orientation temporary in EAX as a const Quat& while scalar quaternion intermediates stay on the x87 FPU stack without spilling. Caching proj->m_pTransform in a local prevents reloading across the __cdecl MakeQuatFromEuler call, whose 16-byte stack argument space is reused directly for passing the returned Quat by value to SetOrientation. Casting atan2/asin to float before multiplying by 57.29578f yields 32-bit fmul DWORD PTR instructions.
 * 
 * Edge cases: Exits immediately if m_aEmitters.num <= 0; skips null projectiles returned by SpawnProjectile; skips orientation update when proj->m_pTransform is null; divides by proj->m_fSpeed without a zero guard, so modded projectiles must keep m_fSpeed non-zero.
 */

#include "je_common.h"
#include <math.h>

template <class T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;
    T& operator[](int32_t idx) { return element[idx]; }
};

struct Quat {
    float w, x, y, z;
};

static __forceinline Vector3 MultiplyAndGetForward(const Quat& a, const Quat& b) {
    float qw = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    float qx = a.x * b.w + (a.y * b.z + a.w * b.x) - a.z * b.y;
    float qy = a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w;
    float qz = a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w;
    Vector3 v;
    v.x = (qy * qx - qz * qw) * 2.0f;
    v.y = 1.0f - (qz * qz + qx * qx) * 2.0f;
    v.z = (qz * qy + qx * qw) * 2.0f;
    return v;
}

struct CGlobalConfig {
    uint8_t pad_00[0x434];
    float m_fGravityOrBias;
};

extern CGlobalConfig* g_pGlobalConfig;
extern Quat __cdecl MakeQuatFromEuler(float yaw, float pitch, float roll);

struct CTransformObject {
    virtual void vf_00();
    virtual void vf_04();
    virtual void vf_08();
    virtual void vf_0c();
    virtual void vf_10();
    virtual void vf_14();
    virtual void vf_18();
    virtual void vf_1c();
    virtual void vf_20();
    virtual void vf_24();
    virtual void vf_28();
    virtual void vf_2c();
    virtual void vf_30();
    virtual void vf_34();
    virtual void vf_38();
    virtual void vf_3c();
    virtual void vf_40();
    virtual void vf_44();
    virtual void vf_48();
    virtual void vf_4c();
    virtual void vf_50();
    virtual void vf_54();
    virtual void vf_58();
    virtual void vf_5c();
    virtual void vf_60();
    virtual void vf_64();
    virtual void vf_68();
    virtual void vf_6c();
    virtual void vf_70();
    virtual void vf_74();
    virtual void vf_78();
    virtual void vf_7c();
    virtual void vf_80();
    virtual void vf_84();
    virtual void vf_88();
    virtual void vf_8c();
    virtual void vf_90();
    virtual void vf_94();
    virtual void vf_98();
    virtual void vf_9c();
    virtual Quat SetOrientation(Quat q);
    virtual void vf_a4();
    virtual void vf_a8();
    virtual Vector3 GetPosition();
    virtual Quat GetOrientation();
};

struct CLauncher;

struct CProjectile {
    virtual void vf_00();
    virtual void vf_04();
    virtual void vf_08();
    virtual void vf_0c();
    virtual void vf_10();
    virtual void vf_14();
    virtual void vf_18();
    virtual void vf_1c();
    virtual void vf_20();
    virtual void SetLifetime(float val);
    virtual void AttachOwner(CLauncher* owner, int flags);

    uint8_t pad_04[0x4];
    float m_fSpeed;
    uint8_t pad_0c[0x4];
    CTransformObject* m_pTransform;
    uint8_t pad_14[0x2c];
    Vector3 m_vDirection;
    uint8_t pad_4c[0x4];
    uint32_t m_nState;

    bool UpdateState();
};

struct CEmitterNode {
    uint8_t pad_00[0x14];
    Quat m_qOffset;
};

struct CLauncherConfig {
    uint8_t pad_00[0x1c];
    uint32_t m_nProjectileId;
};

struct CLauncher {
    uint8_t pad_00[0x10];
    CTransformObject* m_pTransform;
    uint8_t pad_14[0x4c];
    CExoArrayList<CEmitterNode*> m_aEmitters;
    uint8_t pad_6c[0x78];
    CLauncherConfig* m_pConfig;

    CProjectile* SpawnProjectile(uint32_t projId, int flag, int index);
    void sub_0068d840();
};

void CLauncher::sub_0068d840() {
    for (int i = 0; i < m_aEmitters.num; ++i) {
        CProjectile* proj = SpawnProjectile(m_pConfig->m_nProjectileId, 1, i);
        if (proj) {
            Vector3 pos = m_pTransform->GetPosition();
            Vector3 dir = MultiplyAndGetForward(m_aEmitters[i]->m_qOffset, m_pTransform->GetOrientation());
            dir.y += g_pGlobalConfig->m_fGravityOrBias / proj->m_fSpeed;
            proj->m_vDirection = dir;
            CTransformObject* projTransform = proj->m_pTransform;
            if (projTransform) {
                float yawOffset = (dir.y < 0.0f) ? 180.0f : 0.0f;
                projTransform->SetOrientation(
                    MakeQuatFromEuler(
                        yawOffset - (float)atan2((double)dir.x, (double)dir.y) * 57.29578f,
                        (float)asin((double)dir.z) * 57.29578f,
                        0.0f
                    )
                );
            }
            proj->AttachOwner(this, 0);
            proj->m_nState = 0;
            if (!proj->UpdateState()) {
                proj->SetLifetime(2.0f);
            }
        }
    }
}
