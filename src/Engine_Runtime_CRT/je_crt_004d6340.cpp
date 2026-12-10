// Function: je_crt_004d6340
// Address:  0x004d6340 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:14:16.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6340
/*
 * Notes:
 * CNavSteering::ComputeAvoidanceVector (0x004D6340, 304 bytes, Engine_Runtime_CRT.cpp) computes a flattened (Z=0) steering vector toward vTarget when a look-ahead probe point along the agent's velocity is clear of a navigation obstacle, or returns the zero vector if blocked.
 * 
 * Parameters & Key Offsets:
 * - this (CNavSteering*, ecx -> esi): steering agent state.
 *   - +0x0000 m_vPosition (SVector3: float x, y, z).
 *   - +0x0018 m_vVelocity (SVector3: float x, y, z).
 * - vTarget (SVector3, by value): destination world point.
 * - nReserved (int32_t): unused parameter (total callee stack cleanup ret 0x1C including hidden sret pointer).
 * - pObstacle (CNavObstacle*): obstacle tested via CheckPoint (0x004D5840).
 * - bInvert (int32_t): when non-zero, negates the probe point before testing.
 * - g_fAvoidanceDivisor (float, 0x0075B464): global divisor used to scale the unit direction vector (1.0f / g_fAvoidanceDivisor).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes vResult to (0, 0, 0), computes vDir = vTarget - m_vPosition, and normalizes vDir in place via NormalizeVector3 (0x005C09A0), discarding the returned length.
 * 2. Computes vProbe = m_vVelocity + m_vPosition, negating vProbe component-wise when bInvert != 0.
 * 3. Queries pObstacle->CheckPoint(&vProbe); if 0 (unblocked), sets vResult = vDir * (1.0f / g_fAvoidanceDivisor).
 * 4. Zeroes vResult.z and returns vResult via hidden sret pointer.
 * 
 * Codegen Details:
 * - Default-declaring SVector3 vDir before assigning vTarget - m_vPosition forces MSVC 7.1 to materialize the 12-byte subtraction temporary at [esp+0x1C] before copying into vDir at [esp+0x04], matching all 86 instructions and the 0x24-byte stack frame exactly.
 */

typedef signed int int32_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SVector3 operator-(const SVector3& o) const {
        return SVector3(x - o.x, y - o.y, z - o.z);
    }
    SVector3 operator+(const SVector3& o) const {
        return SVector3(x + o.x, y + o.y, z + o.z);
    }
    SVector3 operator-() const {
        return SVector3(-x, -y, -z);
    }
    SVector3 operator*(float s) const {
        return SVector3(x * s, y * s, z * s);
    }
};

float NormalizeVector3(SVector3* pVec);

extern float g_fAvoidanceDivisor;

class CNavObstacle {
public:
    int32_t CheckPoint(const SVector3* pPoint);
};

class CNavSteering {
public:
    SVector3 m_vPosition;
    unsigned char m_pad0C[0x0C];
    SVector3 m_vVelocity;

    SVector3 ComputeAvoidanceVector(SVector3 vTarget, int32_t nReserved, CNavObstacle* pObstacle, int32_t bInvert);
};

SVector3 CNavSteering::ComputeAvoidanceVector(SVector3 vTarget, int32_t nReserved, CNavObstacle* pObstacle, int32_t bInvert) {
    SVector3 vResult(0.0f, 0.0f, 0.0f);
    SVector3 vDir;
    vDir = vTarget - m_vPosition;
    NormalizeVector3(&vDir);

    SVector3 vProbe = m_vVelocity + m_vPosition;
    if (bInvert) {
        vProbe = -vProbe;
    }

    if (!pObstacle->CheckPoint(&vProbe)) {
        vResult = vDir * (1.0f / g_fAvoidanceDivisor);
    }

    vResult.z = 0.0f;
    return vResult;
}
