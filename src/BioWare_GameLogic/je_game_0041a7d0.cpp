// Function: je_game_0041a7d0
// Address:  0x0041a7d0 (483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:08:00.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a7d0
/*
 * Notes:
 * Subsystem & Purpose: CCutsceneCamera::Boom (VA 0x0041a7d0, 483 bytes, 150 instructions, BioWare_GameLogic.cpp) implements vertical camera booming (translation along the world +Z up axis) for Jade Empire's cutscene camera controller, sitting directly alongside sibling motion primitives CCutsceneCamera::Truck (0x0041a330, bit 0x1), CCutsceneCamera::Dolly (0x0041a580, bit 0x2), and CCutsceneCamera::Pan (0x0041a9c0, bit 0x8).
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall (this in ECX, preserved in ESI) taking 4 stack arguments (float fDistance, float fDuration, int bCancelExisting, int nEaseMode) with callee cleanup (ret 0x10), void return, and a 0x30-byte local stack frame (pushing EBX, EBP, ESI, EDI).
 * 
 * Struct Layout & Callees:
 * - CCutsceneCamera +0x38: CAurObject* m_pCameraObj (vtable +0x20 virtual Vec3 SetPosition(Vec3); +0x28 virtual Vec3 GetPosition()).
 * - +0xcc: uint32_t m_nPrevStateFlags (previous snapshot of m_nStateFlags); +0xd0: uint32_t m_nStateFlags (bit 0x4 = active Boom motion).
 * - +0x12c: int m_nBoomEaseMode (0 = linear velocity, non-zero = symmetric ease-in/ease-out acceleration).
 * - +0x130: float m_fBoomDuration; +0x134: float m_fBoomRemainingTime; +0x138: float m_fBoomAccel; +0x13c: float m_fBoomSpeed.
 * - +0x140: Vec3 m_vBoomTargetPos (12 bytes); +0x14c: Vec3 m_vBoomStartPos (12 bytes).
 * - Callees: je_render_005c09a0 (extern "C" float __cdecl VectorLength(const Vec3&)) at L77/L129; je_game_00419990 (CancelState(int)) at L140.
 * 
 * Behavior & Edge Cases: Computes pos = Vec3(0, 0, 1) * fDistance + m_pCameraObj->GetPosition(). When fDuration <= 0.0f, it immediately teleports via m_pCameraObj->SetPosition(pos) and returns without modifying boom parameters or state flags. When fDuration > 0.0f, it measures displacement length, stores ease mode, target/start positions, and duration/remaining time, and configures either constant speed (m_fBoomAccel = 0.0f, m_fBoomSpeed = fDistance / fDuration) when m_nBoomEaseMode == 0 or symmetric parabolic acceleration (m_fBoomSpeed = 0.0f, m_fBoomAccel = VectorLength(m_vBoomTargetPos - GetPosition()) / (0.25f * fDuration^2)) otherwise. If bCancelExisting != 0, CancelState(4) is invoked before saving m_nStateFlags into m_nPrevStateFlags and setting bit 0x4.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) Codegen Rationale: Matching BioWare's default-argument Vec3(0,0,0) constructor, declaring scalar temporaries (float x = s * v.x; ...) inside inline operator*(const Vec3&, float), separating Vec3 pos; from pos = m_pCameraObj->GetPosition();, evaluating Vec3(0,0,1) * fDistance + pos, and reusing fDistance in-place for VectorLength(...) reproduces the exact 0x30 stack frame, mov [esp+0x30], ecx scheduling before fadd [esp+0x10], and fld [esp+0x2c]; fadd [esp+0x14] / fld [esp+0x30]; fadd [esp+0x18] commutative operand order across all 150/150 instructions.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3(float x_ = 0.0f, float y_ = 0.0f, float z_ = 0.0f) : x(x_), y(y_), z(z_) {}
};
inline Vec3 operator*(const Vec3 &v, float s) { float x = s * v.x; float y = s * v.y; float z = s * v.z; return Vec3(x, y, z); }
inline Vec3 operator+(const Vec3 &a, const Vec3 &b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator-(const Vec3 &a, const Vec3 &b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }

extern "C" float __cdecl VectorLength(const Vec3& v);

class CAurObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual Vec3 SetPosition(Vec3 vPos);
    virtual void VFunc24();
    virtual Vec3 GetPosition();
};

class CCutsceneCamera {
public:
    unsigned char m_pad00[0x38];
    CAurObject* m_pCameraObj;
    unsigned char m_pad3C[0x90];
    uint32_t m_nPrevStateFlags;
    uint32_t m_nStateFlags;
    unsigned char m_padD4[0x58];
    int m_nBoomEaseMode;
    float m_fBoomDuration;
    float m_fBoomRemainingTime;
    float m_fBoomAccel;
    float m_fBoomSpeed;
    Vec3 m_vBoomTargetPos;
    Vec3 m_vBoomStartPos;

    void CancelState(int nFlag);
    void Boom(float fDistance, float fDuration, int bCancelExisting, int nEaseMode);
};

void CCutsceneCamera::Boom(float fDistance, float fDuration, int bCancelExisting, int nEaseMode) {
    Vec3 pos;
    pos = m_pCameraObj->GetPosition();
    pos = Vec3(0.0f, 0.0f, 1.0f) * fDistance + pos;

    if (fDuration <= 0.0f) {
        m_pCameraObj->SetPosition(pos);
        return;
    }

    fDistance = VectorLength(m_pCameraObj->GetPosition() - pos);
    m_nBoomEaseMode = nEaseMode;
    m_vBoomTargetPos = pos;
    m_vBoomStartPos = m_pCameraObj->GetPosition();
    m_fBoomDuration = fDuration;
    m_fBoomRemainingTime = fDuration;

    if (m_nBoomEaseMode == 0) {
        m_fBoomAccel = 0.0f;
        m_fBoomSpeed = fDistance / fDuration;
    } else {
        m_fBoomSpeed = 0.0f;
        m_fBoomAccel = VectorLength(m_vBoomTargetPos - m_pCameraObj->GetPosition()) / (fDuration * fDuration * 0.25f);
    }

    if (bCancelExisting != 0) {
        CancelState(4);
    }

    m_nPrevStateFlags = m_nStateFlags;
    m_nStateFlags |= 4;
}
