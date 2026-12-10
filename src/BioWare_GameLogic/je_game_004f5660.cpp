// Function: je_game_004f5660
// Address:  0x004f5660 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:18:41.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5660
/*
 * Notes:
 * CProjectileMover::AdvanceTowardTarget (gameplay / projectile & kinematic entity movement subsystem) moves an object along the normalized direction toward a target position by a time-derived step length and synchronizes the orientation of its attached visual entity.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CProjectileMover instance.
 *   - +0x08: Vector m_vPosition (current 3D world position).
 *   - +0x1C: CAttachedEntity* m_pEntity (optional attached entity; +0x40 COrientationMatrix m_orientation, +0x50 Vector m_vVisualAngles, +0x300 CVisualNode* m_pVisualNode with virtual +0x38 SetOrientation(Vector)).
 * - pTargetPos ([esp+0x28] after sub esp, 0x24): const Vector* destination point.
 * - fDeltaTime ([esp+0x3C] during call setup): elapsed step duration passed to ComputeStepLength (0x4F5480). Callee cleans 8 bytes via ret 0x8.
 * 
 * Algorithm & Side Effects:
 * 1. Computes vDelta = *pTargetPos - m_vPosition and normalizes it into vDir via VectorNormalizeOut (0x5C0B50).
 * 2. Calls ComputeStepLength(fDeltaTime) to obtain the scalar advance distance fStep, and updates m_vPosition = (vDir * fStep) + m_vPosition.
 * 3. If m_pEntity is non-null, calls m_pEntity->m_orientation.SetFromDirection(&vDir) (0x418670), and if m_pEntity->m_pVisualNode is non-null, passes m_pEntity->m_vVisualAngles by value to virtual slot +0x38.
 * 
 * Compiler Codegen Notes:
 * Scoping vDelta inside an inline NormalizeDiff helper allows MSVC 7.1 to reuse its 12-byte stack slot [esp+0x8..0x10] for the operator+ result (yielding sub esp, 0x24 instead of 0x30), RVO operator* eliminates an intermediate copy, and caching m_pEntity in a local pointer avoids reloading [esi+0x1C].
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vector operator*(const Vector& v, float f) {
    return Vector(v.x * f, v.y * f, v.z * f);
}

inline Vector operator+(const Vector& a, const Vector& b) {
    Vector r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

extern "C" void VectorNormalizeOut(Vector* pOut, const Vector* pIn);

inline void NormalizeDiff(Vector* pOut, const Vector* pA, const Vector* pB) {
    Vector vDelta;
    vDelta.x = pA->x - pB->x;
    vDelta.y = pA->y - pB->y;
    vDelta.z = pA->z - pB->z;
    VectorNormalizeOut(pOut, &vDelta);
}

class CVisualNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13();
    virtual void SetOrientation(Vector vAngles);
};

class COrientationMatrix {
public:
    void SetFromDirection(const Vector* pDir);
};

class CAttachedEntity {
public:
    uint8_t m_pad00[0x40];
    COrientationMatrix m_orientation;
    uint8_t m_pad41[0x0F];
    Vector m_vVisualAngles;
    uint8_t m_pad5C[0x2A4];
    CVisualNode* m_pVisualNode;
};

class CProjectileMover {
public:
    uint8_t m_pad00[0x08];
    Vector m_vPosition;
    uint8_t m_pad14[0x08];
    CAttachedEntity* m_pEntity;

    float ComputeStepLength(float fDeltaTime);
    void AdvanceTowardTarget(const Vector* pTargetPos, float fDeltaTime);
};

void CProjectileMover::AdvanceTowardTarget(const Vector* pTargetPos, float fDeltaTime) {
    Vector vDir;
    NormalizeDiff(&vDir, pTargetPos, &m_vPosition);

    float fStep = ComputeStepLength(fDeltaTime);
    m_vPosition = (vDir * fStep) + m_vPosition;

    CAttachedEntity* pEntity = m_pEntity;
    if (pEntity) {
        pEntity->m_orientation.SetFromDirection(&vDir);
        if (pEntity->m_pVisualNode) {
            pEntity->m_pVisualNode->SetOrientation(pEntity->m_vVisualAngles);
        }
    }
}
