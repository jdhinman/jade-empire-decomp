// Function: je_game_0041a580
// Address:  0x0041a580 (590 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:35.490Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a580
/*
 * Notes:
 * Purpose: Initiates a backward/knockback slide or instant positional displacement along the actor's facing direction in BioWare_GameLogic.cpp. The method reads the visual object's current position (vtable +0x28) and quaternion orientation (vtable +0x2c, stored in BioWare w,x,y,z layout), extracts the local +Z forward axis via quaternion rotation (2*(z*x+y*w), 2*(z*y-x*w), 1-2*(x*x+y*y)), normalizes it with je_render_005c0b50, and offsets the current position by -fDistance along that unit vector.
 * 
 * Struct offsets on this (MovementController):
 * - +0x38: VisualObject* m_pVisual (virtual SetPosition at +0x20 taking/returning BioVec3 by value; GetPosition at +0x28; GetOrientation at +0x2c)
 * - +0xcc: uint32_t m_nPrevFlags (saved copy of m_nFlags before setting bit 0x2)
 * - +0xd0: uint32_t m_nFlags (bit 0x2 marks active slide state)
 * - +0x100: int m_nSlideMode (0 = constant velocity, non-zero = constant acceleration)
 * - +0x104: float m_fSlideDuration (initialized to fDuration)
 * - +0x108: float m_fSlideRemaining (initialized to fDuration)
 * - +0x10c: float m_fSlideAccel (0.0f in mode 0; d / (0.5f * t^2) in accelerated mode using je_render_005c09a0 vector length)
 * - +0x110: float m_fSlideSpeed (d / t in mode 0; 0.0f in accelerated mode)
 * - +0x114: BioVec3 m_vTargetPos (destination position)
 * - +0x120: BioVec3 m_vStartPos (starting position snapshot)
 * 
 * Edge cases and ABI/codegen notes: When fDuration <= 0.0f, the actor teleports directly via m_pVisual->SetPosition(vPos) and returns early without mutating slide fields or flags. When fDuration > 0.0f, if bNotify != 0 the method invokes this->je_game_00419990(2) before updating m_nPrevFlags/m_nFlags. Under MSVC .NET 2003 (/O2 /Oy), declaring BioVec3 with BioWare's default-argument constructor BioVec3(0,0,0), separating vPos declaration from assignment, and updating fDistance in-place via (fDistance = -fDistance) yields the exact 0x34 stack frame, x87 FPU scheduling, and 190/190 instruction match.
 */

#include "je_common.h"

struct BioVec3 {
    float x, y, z;
    BioVec3(float vx = 0.0f, float vy = 0.0f, float vz = 0.0f) : x(vx), y(vy), z(vz) {}
    BioVec3 operator+(const BioVec3& o) const {
        return BioVec3(x + o.x, y + o.y, z + o.z);
    }
    BioVec3 operator-(const BioVec3& o) const {
        return BioVec3(x - o.x, y - o.y, z - o.z);
    }
    BioVec3 operator*(float s) const {
        return BioVec3(x * s, y * s, z * s);
    }
};

struct BioQuat {
    float w, x, y, z;
    BioVec3 GetForward() const {
        return BioVec3(
            2.0f * (z * x + y * w),
            2.0f * (z * y - x * w),
            1.0f - 2.0f * (x * x + y * y)
        );
    }
};

extern "C" {
    BioVec3 __cdecl je_render_005c0b50(const BioVec3& v);
    float __cdecl je_render_005c09a0(const BioVec3& v);
}

struct VisualObject {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual BioVec3 SetPosition(BioVec3 pos);
    virtual void v24();
    virtual BioVec3 GetPosition();
    virtual BioQuat GetOrientation();
};

class MovementController {
public:
    uint8_t pad_00[0x38];
    VisualObject* m_pVisual;
    uint8_t pad_3c[0x90];
    uint32_t m_nPrevFlags;
    uint32_t m_nFlags;
    uint8_t pad_d4[0x2c];
    int m_nSlideMode;
    float m_fSlideDuration;
    float m_fSlideRemaining;
    float m_fSlideAccel;
    float m_fSlideSpeed;
    BioVec3 m_vTargetPos;
    BioVec3 m_vStartPos;

    void je_game_00419990(int flag);
    void sub_0041a580(float fDistance, float fDuration, int bNotify, int nMode);
};

void MovementController::sub_0041a580(float fDistance, float fDuration, int bNotify, int nMode) {
    BioVec3 vPos;
    vPos = m_pVisual->GetPosition();
    vPos = vPos + je_render_005c0b50(m_pVisual->GetOrientation().GetForward()) * (fDistance = -fDistance);

    if (fDuration <= 0.0f) {
        m_pVisual->SetPosition(vPos);
        return;
    }

    fDistance = je_render_005c09a0(m_pVisual->GetPosition() - vPos);
    m_nSlideMode = nMode;
    m_vTargetPos = vPos;
    m_vStartPos = m_pVisual->GetPosition();
    m_fSlideDuration = fDuration;
    m_fSlideRemaining = fDuration;

    if (m_nSlideMode == 0) {
        m_fSlideAccel = 0.0f;
        m_fSlideSpeed = fDistance / fDuration;
    } else {
        m_fSlideSpeed = 0.0f;
        m_fSlideAccel = je_render_005c09a0(m_vTargetPos - m_pVisual->GetPosition()) / (fDuration * fDuration * 0.5f);
    }

    if (bNotify != 0) {
        je_game_00419990(2);
    }
    m_nPrevFlags = m_nFlags;
    m_nFlags |= 2;
}
