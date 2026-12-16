// Function: je_game_004b7700
// Address:  0x004b7700 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:56:49.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7700
/*
 * Notes:
 * Subsystem & Purpose: BioWare_GameLogic.cpp actor/creature horizontal vision-cone test (CCreature::IsTargetInVisionCone, VA 0x004B7700, 186 bytes). Evaluates whether pTarget lies within this creature's horizontal (XY-plane) field-of-view cone relative to its current facing orientation. Called by the actor look-at/proximity target updater (je_game_004bc7f0) and target setter (je_game_004b7820).
 * 
 * Calling Convention & Registers: __thiscall (`this` in ecx, preserved in esi across virtual/member calls; two 4-byte stack arguments: pTarget at [esp+0x20], bHalfAngle at [esp+0x24]; callee cleans 8 bytes via `ret 0x8`). Allocates a 0x18-byte local stack frame holding vOrient ([esp+0x04..0x0c]) and vToTarget ([esp+0x10..0x18]). Returns 1 in eax if the target is inside or on the cone boundary (fDot >= cos(fAngle)), or 0 if outside.
 * 
 * Struct Layouts & Callees: CCreature stores world position Vector m_vPosition at +0x44, facing Vector m_vOrientation at +0x50, and vision-cone angle (in degrees) float m_fVisionConeAngle at +0x55c. CGameObject::GetTransform() is dispatched through vtable slot 29 (+0x74) and returns CObjectTransform* whose world position Vector m_vPosition lies at +0x04. Calls Vector::Normalize() (je_render_005c0a00) twice on the Z-flattened vectors vToTarget and vOrient.
 * 
 * Algorithm & Edge Cases: Computes delta vToTarget = pTarget->GetTransform()->m_vPosition - m_vPosition, zeroes both Z components to project onto the horizontal plane, normalizes both vectors, and takes their dot product. Adds a 5.0-degree tolerance margin to m_fVisionConeAngle, halves the angle when bHalfAngle != 0, converts degrees to radians via * 0.017453292f (pi/180), and compares fDot against cos(fAngle) using x87 fcos/fcompp.
 * 
 * MSVC .NET 2003 Codegen Rationale (/O2 /Ob2 /Oi /Oy /GS /EHsc): Writing the dot product directly as `vToTarget.x * vOrient.x + vToTarget.y * vOrient.y + vToTarget.z * vOrient.z` (rather than through an inline const-reference helper) lets MSVC 7.1 evaluate the right-hand y-term first (`fld [esp+0x08]`), interleave the independent `cmp DWORD PTR [esp+0x24], 0` directly between `fld [esp+0x08]` and `fmul [esp+0x14]`, and fold `m_fVisionConeAngle + 5.0f` before the conditional branch for a 100% byte-exact match.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CObjectTransform {
    int m_nPad00;
    Vector m_vPosition;
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual CObjectTransform* GetTransform();
};

class CCreature {
public:
    unsigned char m_pad00[0x44];
    Vector m_vPosition;
    Vector m_vOrientation;
    unsigned char m_pad5C[0x500];
    float m_fVisionConeAngle;

    int IsTargetInVisionCone(CGameObject* pTarget, int bHalfAngle);
};

int CCreature::IsTargetInVisionCone(CGameObject* pTarget, int bHalfAngle) {
    Vector vToTarget = pTarget->GetTransform()->m_vPosition - m_vPosition;
    Vector vOrient = m_vOrientation;
    vToTarget.z = 0.0f;
    vOrient.z = 0.0f;

    vToTarget.Normalize();
    vOrient.Normalize();

    float fDot = vToTarget.x * vOrient.x + vToTarget.y * vOrient.y + vToTarget.z * vOrient.z;
    float fAngle;
    if (bHalfAngle) {
        fAngle = (m_fVisionConeAngle + 5.0f) * 0.5f;
    } else {
        fAngle = m_fVisionConeAngle + 5.0f;
    }
    fAngle *= 0.017453292f;

    if (fDot < cos(fAngle)) {
        return 0;
    }
    return 1;
}
