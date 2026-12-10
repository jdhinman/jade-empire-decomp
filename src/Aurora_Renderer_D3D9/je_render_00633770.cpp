// Function: je_render_00633770
// Address:  0x00633770 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:45:30.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633770
/*
 * Notes:
 * CParticleEmitterBounds::UpdateBoundingRadius recomputes an emitter's conservative bounding radius (`m_fBoundingRadius` at offset `+0x124`) relative to its attached scene anchor node (`m_pAnchorNode` at offset `+0x22c`).
 * 
 * If `m_pAnchorNode` is null, it writes `0.0f` to `m_fBoundingRadius` and returns immediately. Otherwise, it queries the anchor's 3D world position via virtual `GetWorldPosition()` (vtable `+0xac`), subtracts the emitter's local origin `m_vOrigin` (offset `+0x184..+0x18c`), and computes the Euclidean offset distance via `__cdecl VectorMagnitude` (0x005c09a0), storing that base distance into `m_fBoundingRadius`.
 * 
 * Next, it finds the maximum of the six half-extent/size floats `m_afExtent[0..5]` (offsets `+0x54..+0x68`) using a chain of five direct ternary `(a > b) ? a : b` comparisons (`fcomp`/`fcom` with `test ah, 0x41`), and adds that maximum extent onto `m_fBoundingRadius` (`m_fBoundingRadius += fMaxExtent`).
 * 
 * Under MSVC 7.1 `/O2`, constructor-return RVO on `CFloatVec3::operator-` evaluates `z`, `y`, `x` in right-to-left order directly into the 0x18-byte stack frame (two 12-byte vectors), while direct ternary expressions (instead of a by-value inline function) keep the running maximum on the x87 stack without a 4-byte temporary slot, matching all 67 instructions identically.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CFloatVec3 operator-(const CFloatVec3& rhs) const {
        return CFloatVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" float __cdecl VectorMagnitude(const CFloatVec3& v);

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

class CSceneAnchorNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {}
    virtual CFloatVec3 GetWorldPosition() { return CFloatVec3(0.0f, 0.0f, 0.0f); }
};

class CParticleEmitterBounds {
public:
    uint8_t m_pad00[0x54];
    float m_afExtent[6];
    uint8_t m_pad6C[0xB8];
    float m_fBoundingRadius;
    uint8_t m_pad128[0x5C];
    CFloatVec3 m_vOrigin;
    uint8_t m_pad190[0x9C];
    CSceneAnchorNode* m_pAnchorNode;

    void UpdateBoundingRadius();
};

void CParticleEmitterBounds::UpdateBoundingRadius() {
    if (!m_pAnchorNode) {
        m_fBoundingRadius = 0.0f;
        return;
    }

    m_fBoundingRadius = VectorMagnitude(m_pAnchorNode->GetWorldPosition() - m_vOrigin);

    float fMaxExtent = (m_afExtent[0] > m_afExtent[1]) ? m_afExtent[0] : m_afExtent[1];
    fMaxExtent = (fMaxExtent > m_afExtent[2]) ? fMaxExtent : m_afExtent[2];
    fMaxExtent = (fMaxExtent > m_afExtent[3]) ? fMaxExtent : m_afExtent[3];
    fMaxExtent = (fMaxExtent > m_afExtent[4]) ? fMaxExtent : m_afExtent[4];
    fMaxExtent = (fMaxExtent > m_afExtent[5]) ? fMaxExtent : m_afExtent[5];

    m_fBoundingRadius += fMaxExtent;
}
