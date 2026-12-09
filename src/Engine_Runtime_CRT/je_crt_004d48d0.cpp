// Function: je_crt_004d48d0
// Address:  0x004d48d0 (588 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:00:38.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d48d0
/*
 * Notes:
 * CSteeringAgent::ComputeAvoidanceForce (0x004d48d0, 588 bytes) computes a 2D planar repulsion and velocity-damping steering vector for an AI movement agent avoiding a nearby target position.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CSteeringAgent containing m_vPos (+0x00, 3D float vector), m_vVel (+0x18, 3D float velocity vector), and m_bTooClose (+0x50, integer proximity flag).
 * - vTargetPos (+0x08..+0x10): Target 3D position passed by value (12 bytes).
 * - vUnused (+0x14..+0x1c): Secondary 3D vector argument passed by value (12 bytes, unused in the body).
 * - Return value: 3D SteeringVec returned by value via hidden sret pointer (+0x04), ret 0x1c.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes vForce.x = vForce.y = 0.0f and clears m_bTooClose = 0.
 * 2. Computes vDiff = vTargetPos - m_vPos and fDist = VectorLength(vDiff). If fDist < g_fAvoidRadius (global float 2.0f at 0x0075b464), calls VectorNormalize(vDiff) (discarding its by-value normalized return), sets vForce = (-vDiff) * (1.0f / g_fAvoidRadius), adds m_vVel * (g_fAvoidRadius - fDist), and sets m_bTooClose = 1 if fDist < g_fAvoidRadius * 0.1 (double literal 0.1 at 0x006e5768).
 * 3. Performs a second identical avoidance check against vTargetPos - m_vPos, accumulating vForce += (-vDiff) * (1.0f / g_fAvoidRadius) and vForce += m_vVel * (g_fAvoidRadius - fDist), and re-checking the 0.1 * g_fAvoidRadius proximity threshold.
 * 4. Zeroes vForce.z = 0.0f and returns vForce by value.
 * 
 * Compiler Codegen Note:
 * Pre-declaring vDiff so the first subtraction uses copy-assignment (matching the temporary-to-local copy at [esp+0x24] -> [esp+0x18]), using (-vDiff) * (1.0f / g_fAvoidRadius), and using vector operator+= with m_vVel * (g_fAvoidRadius - fDist) reproduce all 159 instructions and the exact 0x38 stack frame.
 */

#include "je_common.h"

struct SteeringVec {
    float x;
    float y;
    float z;

    SteeringVec() {}
    SteeringVec(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SteeringVec operator-(const SteeringVec& o) const {
        return SteeringVec(x - o.x, y - o.y, z - o.z);
    }

    SteeringVec operator-() const {
        return SteeringVec(-x, -y, -z);
    }

    SteeringVec operator*(float s) const {
        return SteeringVec(x * s, y * s, z * s);
    }

    SteeringVec& operator+=(const SteeringVec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

extern float VectorLength(const SteeringVec& v);
extern SteeringVec VectorNormalize(const SteeringVec& v);

extern float g_fAvoidRadius;

class CSteeringAgent {
public:
    SteeringVec m_vPos;
    unsigned char m_pad0C[0x0c];
    SteeringVec m_vVel;
    unsigned char m_pad24[0x2c];
    int m_bTooClose;

    SteeringVec ComputeAvoidanceForce(SteeringVec vTargetPos, SteeringVec vUnused);
};

SteeringVec CSteeringAgent::ComputeAvoidanceForce(SteeringVec vTargetPos, SteeringVec vUnused) {
    SteeringVec vForce;
    vForce.x = 0.0f;
    vForce.y = 0.0f;
    m_bTooClose = 0;

    SteeringVec vDiff;
    vDiff = vTargetPos - m_vPos;
    float fDist = VectorLength(vDiff);
    if (fDist < g_fAvoidRadius) {
        VectorNormalize(vDiff);
        vForce = (-vDiff) * (1.0f / g_fAvoidRadius);
        vForce += m_vVel * (g_fAvoidRadius - fDist);
        if (fDist < g_fAvoidRadius * 0.1) {
            m_bTooClose = 1;
        }
    }

    vDiff = vTargetPos - m_vPos;
    fDist = VectorLength(vDiff);
    if (fDist < g_fAvoidRadius) {
        VectorNormalize(vDiff);
        vForce += (-vDiff) * (1.0f / g_fAvoidRadius);
        vForce += m_vVel * (g_fAvoidRadius - fDist);
        if (fDist < g_fAvoidRadius * 0.1) {
            m_bTooClose = 1;
        }
    }

    vForce.z = 0.0f;
    return vForce;
}
