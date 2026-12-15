// Function: je_anim_0045e150
// Address:  0x0045e150 (421 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:38:18.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045e150
/*
 * Notes:
 * Computes a blended and speed-clamped 3D motion velocity vector from previous and target animation velocities (CAnimMotionBlender::ComputeBlendedVelocity, __thiscall returning CVector by value via hidden output pointer, 2 stack arguments, ret 0x8).
 * 
 * Parameters and key fields:
 * - pParams (const SMoveBlendParams*): animation/locomotion blend descriptor:
 *   - +0x10 (unsigned char m_nFlags): bit 1 (0x02) forces an immediate snap to m_vTargetVelocity without interpolation.
 *   - +0x20 (float m_fMaxSpeed): maximum allowed velocity magnitude; vectors longer than this are rescaled to m_fMaxSpeed.
 *   - +0x24 (float m_fDeltaTime): frame delta time in seconds.
 *   - +0x2C (float m_fBlendRate): interpolation rate multiplier combined with m_fDeltaTime to produce blend factor fAlpha.
 *   - +0x54 (CVector m_vPrevVelocity): previous frame's velocity vector (accessed via by-value getter GetPrevVelocity).
 *   - +0x60 (CVector m_vTargetVelocity): desired target velocity vector (accessed via by-value getter GetTargetVelocity).
 * - Returns CVector by value (hidden first stack parameter written with the final 12-byte vector and returned in EAX).
 * 
 * Algorithm and edge cases:
 * 1. Initializes vResult to (0, 0, 0).
 * 2. If GetPrevVelocity() == (0, 0, 0), GetTargetVelocity() == (0, 0, 0), or (m_nFlags & 0x02) is set, skips interpolation and assigns vResult = GetTargetVelocity().
 * 3. Otherwise computes fAlpha = m_fBlendRate * m_fDeltaTime and calls this->InterpolateVelocity(GetPrevVelocity(), GetTargetVelocity(), fAlpha).
 * 4. Computes fLength = VectorMagnitude(vResult); if fLength > m_fMaxSpeed, scales vResult in place via operator*=(m_fMaxSpeed / fLength).
 * 5. Copies vResult into the hidden return-value slot and returns its pointer in EAX.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * Returning CVector by value from GetPrevVelocity()/GetTargetVelocity() produces the 0x30-byte stack frame (four 12-byte CVector slots for vResult and temporary arguments/return value). Storing `float fAlpha = pParams->m_fBlendRate * pParams->m_fDeltaTime;` in a local variable before the InterpolateVelocity call triggers the exact `fstp DWORD PTR [esp+0x48]; mov ecx, [esp+0x48]; push ecx` spill into the dead pParams argument slot and preserves register allocation across all four branches.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector& operator*=(float fScale);
};

extern int operator==(const CVector& a, const CVector& b);
extern float VectorMagnitude(const CVector& v);

struct SMoveBlendParams {
    unsigned char m_pad00[0x10];
    unsigned char m_nFlags;
    unsigned char m_pad11[0x20 - 0x11];
    float m_fMaxSpeed;
    float m_fDeltaTime;
    unsigned char m_pad28[0x2C - 0x28];
    float m_fBlendRate;
    unsigned char m_pad30[0x54 - 0x30];
    CVector m_vPrevVelocity;
    CVector m_vTargetVelocity;

    CVector GetPrevVelocity() const { return m_vPrevVelocity; }
    CVector GetTargetVelocity() const { return m_vTargetVelocity; }
};

class CAnimMotionBlender {
public:
    CVector InterpolateVelocity(const CVector& vFrom, const CVector& vTo, float fAlpha);
    CVector ComputeBlendedVelocity(const SMoveBlendParams* pParams);
};

CVector CAnimMotionBlender::ComputeBlendedVelocity(const SMoveBlendParams* pParams) {
    CVector vResult(0.0f, 0.0f, 0.0f);

    if (pParams->GetPrevVelocity() == CVector(0.0f, 0.0f, 0.0f)) {
        vResult = pParams->GetTargetVelocity();
    } else if (pParams->GetTargetVelocity() == CVector(0.0f, 0.0f, 0.0f)) {
        vResult = pParams->GetTargetVelocity();
    } else if ((pParams->m_nFlags & 2) != 0) {
        vResult = pParams->GetTargetVelocity();
    } else {
        float fAlpha = pParams->m_fBlendRate * pParams->m_fDeltaTime;
        vResult = InterpolateVelocity(
            pParams->GetPrevVelocity(),
            pParams->GetTargetVelocity(),
            fAlpha
        );
    }

    float fLength = VectorMagnitude(vResult);
    if (fLength > pParams->m_fMaxSpeed) {
        vResult *= (pParams->m_fMaxSpeed / fLength);
    }

    return vResult;
}
