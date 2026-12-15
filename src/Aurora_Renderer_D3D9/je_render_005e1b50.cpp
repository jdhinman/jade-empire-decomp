// Function: je_render_005e1b50
// Address:  0x005e1b50 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:51:59.100Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1b50
/*
 * Notes:
 * Role and Subsystem:
 * CAurBoundingVolume::IntersectsSphere (Aurora_Renderer_D3D9.cpp, VA 0x005e1b50) performs a 3D sphere-sphere (or point-with-tolerance) intersection test against a bounding volume's world-space center using squared Euclidean distance to avoid a square root.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CAurBoundingVolume* with 3D center vector CAurVector3 m_vCenter at offsets +0x44 (x), +0x48 (y), and +0x4c (z).
 * - pCenter ([esp+4], const CAurVector3*): pointer to the query sphere center (x at +0x00, y at +0x04, z at +0x08).
 * - fRadiusA ([esp+8], float): first radius (or query sphere radius).
 * - fRadiusB ([esp+0xc], float): second radius (or margin/bounding radius), callee-cleaned via ret 0xc.
 * - Return value (AL): bool (1 if intersecting/touching, 0 otherwise).
 * 
 * Algorithm and Side Effects:
 * Pure, side-effect-free geometric test:
 * 1. Computes fSumRadius = fRadiusA + fRadiusB.
 * 2. Computes vDiff = *pCenter - m_vCenter componentwise (dx, dy, dz).
 * 3. Computes vDiff.LengthSquared() = dx*dx + dy*dy + dz*dz and compares it against fSumRadius * fSumRadius.
 * 4. Returns true if LengthSquared() <= fSumRadius * fSumRadius, false otherwise.
 * 
 * Edge Cases and Invariants:
 * Boundary tangency (distance == fRadiusA + fRadiusB) returns true due to the inclusive <= comparison. If any input is NaN, the x87 fcompp sets C0=1 (bit 0x1 of AH), causing test ah, 1 / jne to return false.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): completely leaf function with zero stack frame; inlining CAurVector3's constructor-based operator- and LengthSquared() keeps all four intermediates (fSumRadius, dx, dy, dz) live on the x87 FPU stack, sums squared terms in (dz^2 + dx^2) + dy^2 order via fld/fmul/faddp, compares with fcompp, pops the 4 remaining FPU registers via four fstp st(0) instructions interleaved with fnstsw ax and test ah, 1, and returns via mov al, 1 / xor al, al with ret 0xc.
 */

#include "je_common.h"

struct CAurVector3 {
    float x;
    float y;
    float z;

    CAurVector3() {}
    CAurVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};

inline CAurVector3 operator-(const CAurVector3& lhs, const CAurVector3& rhs) {
    return CAurVector3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

class CAurBoundingVolume {
public:
    unsigned char m_pad00[0x44];
    CAurVector3 m_vCenter;

    bool IntersectsSphere(const CAurVector3* pCenter, float fRadiusA, float fRadiusB);
};

bool CAurBoundingVolume::IntersectsSphere(const CAurVector3* pCenter, float fRadiusA, float fRadiusB) {
    float fSumRadius = fRadiusA + fRadiusB;
    CAurVector3 vDiff = *pCenter - m_vCenter;
    if (vDiff.LengthSquared() <= fSumRadius * fSumRadius) {
        return true;
    }
    return false;
}
