// Function: je_render_005e2d90
// Address:  0x005e2d90 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:16:53.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2d90
/*
 * Notes:
 * CAurQuadNode::ComputeCenter (Aurora renderer / planar quad geometry subsystem) computes the 3D centroid of a four-corner quad node by summing its four corner positions and dividing by 4.0f.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurQuadNode instance containing an embedded CCornerList member m_corners at +0x6C with accessor GetCorner(int32_t) at 0x5D6290 returning Vector&.
 * - Hidden sret pointer ([esp+0x24] after prologue): receives the returned 12-byte Vector centroid directly from operator/(const Vector&, float) at 0x4185C0 and is returned in eax (ret 0x4).
 * 
 * Algorithm & Side Effects:
 * 1. Queries corners 0 and 1 via m_corners.GetCorner(1) and m_corners.GetCorner(0) (evaluated right-to-left as arguments to VectorAdd) and stores their component-wise sum in v01.
 * 2. Queries corner 2 and sums v01 + corner 2 into v012.
 * 3. Queries corner 3, sums v012 + corner 3 back into v01, and returns v01 / 4.0f (0x40800000) directly into the caller's hidden return slot. Pure read-only query with no state mutations.
 * 
 * Compiler Codegen Notes:
 * Providing a trivial Vector() default constructor triggers MSVC 7.1 RVO so operator/(v01, 4.0f) writes straight into the caller's sret pointer, and using an inline VectorAdd(Vector& out, const Vector& a, const Vector& b) helper reproduces the exact 0x18-byte two-temporary stack frame and the exact SymCmp fld [edi]; fadd [eax] vs fld [eax+4]; fadd [edi+4] operand order.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
};

inline void VectorAdd(Vector& out, const Vector& a, const Vector& b) {
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
}

extern Vector operator/(const Vector& v, float fScale);

class CCornerList {
public:
    Vector& GetCorner(int32_t nIndex);
};

class CAurQuadNode {
public:
    uint8_t m_pad00[0x6C];
    CCornerList m_corners;

    Vector ComputeCenter();
};

Vector CAurQuadNode::ComputeCenter() {
    Vector v01;
    VectorAdd(v01, m_corners.GetCorner(0), m_corners.GetCorner(1));
    Vector v012;
    VectorAdd(v012, v01, m_corners.GetCorner(2));
    VectorAdd(v01, v012, m_corners.GetCorner(3));
    return v01 / 4.0f;
}
