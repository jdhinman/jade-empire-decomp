// Function: je_game_0045c720
// Address:  0x0045c720 (597 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:01.263Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c720
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall movement/turn-clamping controller method (VA 0x0045C720, 597 bytes, ret 0x4, local frame 0x34) that computes and stores the character's clamped velocity vector at `this+0x60` (`m_vVelocity`) from a desired input vector `pInput`. It first copies `*pInput` into `vResult`, then queries the owning actor/creature pointer at `this+0x90` (`m_pOwner`) through virtual slot +0x118 (vtable index 70) to check whether turn-clamping is active. When disabled, `*pInput` is written directly to `this+0x60`. When active, it calls `this->ComputeTurn` (je_game_0045c190) passing the owner's facing vector at `m_pOwner+0x50` and `*pInput` by value to obtain a signed turn angle in degrees (`fAngle`) and an angular sector/zone index (`nZone`). If `m_pOwner` virtual slot +0x28 (vtable index 10) returns non-zero (e.g. player-controlled actor), it updates global turn-tracking state (`g_nLastZone`, `g_fLastAngle`) and sets a turn timer global: when `nZone != 0 && (nZone <= 3 || nZone > 5)` it copies a default/saved float global; otherwise (`nZone` in `{0, 4, 5}`) it computes `0.2f - g_pClock->m_fTime` (clock offset +0x20). Next, it constructs a `(w, x, y, z)` quaternion via `je_render_005c3010` around the negated global up-axis `-(0, 0, 1)` by `fAngle * 0.01745329f` (degrees to radians), rotates `m_pOwner+0x50` via an inlined quaternion-vector product with a fast identity check (`q.w == 1.0f || q.w == -1.0f`, which MSVC .NET 2003 lowers to direct IEEE-754 integer compares against `0x3f800000` and `0xbf800000`), scales the rotated unit direction by `Vec3Length(pInput)` (`je_render_005c09a0`, __cdecl) via `Vec3::Scale` (`je_render_005c0c90`, __thiscall), and stores the resulting vector into `this+0x60`. Scoping `fTmpAngle` and `nZone` before the quaternion rotation allows MSVC 2003 stack coloring to reuse both dead address-taken slots (`esp+0x44` and `esp+0x14`) for the spilled `yz` and `wy` cross-terms, producing the exact 0x34-byte stack frame and 189/189 instruction match.
 */

#include "je_common.h"

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3 operator-() const {
        Vec3 r;
        r.x = -x;
        r.y = -y;
        r.z = -z;
        return r;
    }

    void Scale(float s);
};

extern float Vec3Length(const Vec3 *v);

struct BioQuaternion {
    float w, x, y, z;
    BioQuaternion(Vec3 axis, float angle);
};

__forceinline Vec3 RotateVec(const BioQuaternion &q, const Vec3 &v) {
    Vec3 out;
    if (q.w == 1.0f || q.w == -1.0f) {
        out = v;
    } else {
        float xx = q.x * q.x;
        float yy = q.y * q.y;
        float zz = q.z * q.z;
        float xy = q.y * q.x;
        float xz = q.z * q.x;
        float wx = q.w * q.x;
        float yz = q.z * q.y;
        float wy = q.w * q.y;
        float wz = q.w * q.z;
        out.x = 2.0f * (-(yy + zz) * v.x + (xy - wz) * v.y + (wy + xz) * v.z) + v.x;
        out.y = 2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) + v.y;
        out.z = 2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) + v.z;
    }
    return out;
}

struct ClockState {
    uint8_t pad00[0x20];
    float m_fTime;
};

struct OwnerObject {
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
    virtual int32_t vfn_28();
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
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual int32_t vfn_118();

    uint8_t pad04[0x4c];
    Vec3 m_vFacing;
};

extern int32_t g_nLastZone;
extern float g_fLastAngle;
extern float g_fDefaultTime;
extern float g_fTimer;
extern ClockState *g_pClock;
extern Vec3 g_vUpAxis;

struct MotionController {
    uint8_t pad00[0x60];
    Vec3 m_vVelocity;
    uint8_t pad6c[0x24];
    OwnerObject *m_pOwner;

    void ComputeTurn(Vec3 facing, Vec3 target, float &outAngle, int32_t &outZone);
    void sub_0045c720(const Vec3 *pInput);
};

void MotionController::sub_0045c720(const Vec3 *pInput) {
    Vec3 vResult = *pInput;
    if (m_pOwner->vfn_118()) {
        float fAngle;
        {
            float fTmpAngle;
            int32_t nZone;
            ComputeTurn(m_pOwner->m_vFacing, *pInput, fTmpAngle, nZone);
            if (m_pOwner->vfn_28()) {
                g_nLastZone = nZone;
                g_fLastAngle = fTmpAngle;
                if (nZone != 0 && (nZone <= 3 || nZone > 5)) {
                    g_fTimer = g_fDefaultTime;
                } else {
                    g_fTimer = 0.2f - g_pClock->m_fTime;
                }
            }
            fAngle = fTmpAngle;
        }
        vResult = RotateVec(BioQuaternion(-g_vUpAxis, fAngle * 0.01745329f), m_pOwner->m_vFacing);
        vResult.Scale(Vec3Length(pInput));
    }
    m_vVelocity = vResult;
}
