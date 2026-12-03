// Function: je_game_00421350
// Address:  0x00421350 (516 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:59.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00421350
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall camera/target orientation update method (VA 0x00421350, 516 bytes, ret 0x4, local frame 0x4c). Operates on a controller object with SceneObject pointers at +0x10 (primary/reference actor), +0x38 (optional focus target), and +0x3c (controlled node), a target world position Vec3 at +0x7c..+0x84, and a 32-bit mode flag at +0x94. In normal tracking mode (m_pObj3C != NULL && m_bMode94 == 0), it computes the normalized direction vector from m_pObj3C->GetPosition() (vtable +0xac) to m_vTargetPos, builds a look-at quaternion via QuatLookAt (0x005dfbe0) using a global up vector, and spherically interpolates from m_pObj10->GetOrientation() (vtable +0xb0) using an exponential frame-rate-independent damping factor 1.0f - pow(0.01f, deltaTime * k) via QuatSlerp (0x005c1180) before applying SetOrientation (vtable +0xa0). It then updates the sub-target position (vtable +0x180 -> +0x40): if m_pObj38 and its sub-target are non-null it syncs to m_pObj38->GetPosition(), otherwise it falls back to m_pObj10's sub-target positioned at CameraData::m_vPos (+0x44) fetched through g_pApp->m_pSubSystem (+0xa0)->GetCameraData() (0x00424700). In alternate mode (m_bMode94 != 0 && m_pObj3C != NULL), it extracts yaw from CameraData::m_qOrient (+0x50) via 0x005c1480, constructs a fixed-pitch (90.0f, 0.0f) quaternion via 0x005c4cc0, and assigns it to m_pObj3C. ABI/codegen notes: function-scoped diff/targetQuat/blended locals yield the exact 0x4c frame with branch 2's SetOrientation sret at -0x10; the VC7.1 <math.h> float pow(float, float) overload reproduces the exact x87 __CIpow and fsubr DWORD PTR scheduling, while QuatFromEuler returning Quaternion* matches branch 2's ecx/esi register allocation. Edge cases: if m_pObj3C is null, both branches are skipped safely without side effects.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    void Set(float ix, float iy, float iz) { x = ix; y = iy; z = iz; }
    void Normalize();
};

inline void SubTo(Vec3 &out, const Vec3 &a, const Vec3 &b) {
    out.Set(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct SubTarget {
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
    virtual void SetPosition(Vec3 pos);
};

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
    virtual Quaternion SetOrientation(Quaternion q);
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
    virtual Quaternion GetOrientation();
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
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual SubTarget *GetSubTarget();
};

struct CameraData {
    uint8_t m_pad00[0x44];
    Vec3 m_vPos;
    Quaternion m_qOrient;
};

struct GameSubSystem {
    CameraData *GetCameraData();
};

struct AppRoot {
    uint8_t m_pad00[0xa0];
    GameSubSystem *m_pSubSystem;
};

extern AppRoot *g_pApp;
extern Vec3 g_vUp;

void __cdecl QuatLookAt(Quaternion *out, const Vec3 *dir, const Vec3 *up);
void __cdecl QuatSlerp(Quaternion *out, Quaternion q1, const Quaternion &q2, float t);
float __cdecl GetQuatYaw(const Quaternion *q);
Quaternion *__cdecl QuatFromEuler(Quaternion *out, float yaw, float pitch, float roll);

struct CameraController {
    uint8_t m_pad00[0x10];
    SceneObject *m_pObj10;
    uint8_t m_pad14[0x24];
    SceneObject *m_pObj38;
    SceneObject *m_pObj3C;
    uint8_t m_pad40[0x3c];
    Vec3 m_vTargetPos;
    uint8_t m_pad88[0x0c];
    int32_t m_bMode94;

    void sub_00421350(float deltaTime);
};

void CameraController::sub_00421350(float deltaTime) {
    Vec3 diff;
    Quaternion targetQuat;
    Quaternion blended;
    if (m_pObj3C != 0 && m_bMode94 == 0) {
        SubTo(diff, m_vTargetPos, m_pObj3C->GetPosition());
        diff.Normalize();
        QuatLookAt(&targetQuat, &diff, &g_vUp);
        QuatSlerp(&blended, m_pObj10->GetOrientation(), targetQuat, 1.0f - pow(0.01f, deltaTime * 3.0f));
        m_pObj3C->SetOrientation(blended);
        SceneObject *p38 = m_pObj38;
        if (p38 != 0 && p38->GetSubTarget() != 0) {
            SceneObject *pObj = m_pObj38;
            pObj->GetSubTarget()->SetPosition(pObj->GetPosition());
        } else {
            CameraData *cam = g_pApp->m_pSubSystem->GetCameraData();
            m_pObj10->GetSubTarget()->SetPosition(cam->m_vPos);
        }
    } else if (m_bMode94 != 0 && m_pObj3C != 0) {
        CameraData *cam = g_pApp->m_pSubSystem->GetCameraData();
        Quaternion q;
        m_pObj3C->SetOrientation(*QuatFromEuler(&q, GetQuatYaw(&cam->m_qOrient), 90.0f, 0.0f));
    }
}
