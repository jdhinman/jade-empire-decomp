// Function: je_crt_004327f0
// Address:  0x004327f0 (1461 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:10.496Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004327f0
/*
 * Notes:
 * CPathMesh::CheckSweepPath (0x004327f0, 1,461 bytes, Engine_Runtime_CRT.cpp) constructs an oriented bounding footprint around a candidate navigation segment between two path nodes and delegates swept-box collision testing to CPathMesh::TestSweepBox (0x00432170), called from je_anim_004a95f0. Calling convention is __thiscall with CPathMesh* this in ECX (preserved in ESI), six 32-bit stack arguments (`int nStartId`, `int nEndId`, `int nHeightIdA`, `int nHeightIdB`, `float fRadius`, `CCollisionFilter* pFilter`; callee cleans 0x18 bytes via `ret 0x18`), int return in EAX, and a 0xB0-byte local stack frame (`sub esp, 0xb0`). Key struct layouts & callees: CPathMesh dispatches virtual `CVector GetPointPosition(int)` at vtable +0x78 (slot 30) and `float GetPointHeight(int)` at vtable +0x88 (slot 34), plus `TestSweepBox` (0x00432170). `CCollisionFilter` exposes `int m_bIgnoreZ` at +0x58. Math helpers are `VectorNormalize` (0x005c0ad0) and `VectorCross` (0x005c0c00). Algorithm & edge cases: fetches endpoints `vStart`/`vEnd` and vertical bounds `fZMin`/`fZMax`. Computes `vDiff = vEnd - vStart`; when `pFilter` is non-null and `pFilter->m_bIgnoreZ` is non-zero, zeroes `vDiff.z` to project onto the XY plane. Normalizes `vDiff` into `vDir`, crosses `vUp = (0, 0, 1)` with `vDir` and normalizes to obtain lateral axis `vRight`, then scales both by `fRadius + 0.1f` into `vFwd` and `vSide`. Builds four swept-quad corners (`vSide + vStart`, `vSide + vEnd + vFwd`, `vEnd - vSide + vFwd`, `vStart - vSide`), computes axis-aligned extrema expanded by `+/- fRadius` in X/Y and `+/- 0.05f` in Z (`fZMax + 0.05f`, `fZMin - 0.05f`), and returns `TestSweepBox(nStartId, nEndId, &vMin, &vMax, fRadius, pFilter)`. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: declaring `CVector vUp(0.0f, 0.0f, 1.0f)` as a named local places it at `-0x18` between `vRight` (`-0x0c`) and `vDiff` (`-0x24`), while enclosing `vMax`, `vMin`, and the final `TestSweepBox` call in a lexical `{ ... }` block allows c2.dll stack-slot packing to coalesce `vMax` onto dead `vFwd` (`-0x74` / `[esp+0x4c]`) and `vMin` onto the dead corner temporary (`-0x80` / `[esp+0x40]`), shrinking the frame from `0xbc` to the exact `0xb0` bytes and matching all 412/412 instructions.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator+(const CVector& rhs) const {
        return CVector(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }
};

extern CVector VectorNormalize(const CVector& v);
extern CVector VectorCross(const CVector& a, const CVector& b);

struct CCollisionFilter {
    int m_pad00[22];
    int m_bIgnoreZ; // +0x58
};

#define MAX_F(a, b) (((a) > (b)) ? (a) : (b))
#define MIN_F(a, b) (((a) < (b)) ? (a) : (b))

class CPathMesh {
public:
    virtual void VFunc00() {} virtual void VFunc01() {} virtual void VFunc02() {} virtual void VFunc03() {}
    virtual void VFunc04() {} virtual void VFunc05() {} virtual void VFunc06() {} virtual void VFunc07() {}
    virtual void VFunc08() {} virtual void VFunc09() {} virtual void VFunc10() {} virtual void VFunc11() {}
    virtual void VFunc12() {} virtual void VFunc13() {} virtual void VFunc14() {} virtual void VFunc15() {}
    virtual void VFunc16() {} virtual void VFunc17() {} virtual void VFunc18() {} virtual void VFunc19() {}
    virtual void VFunc20() {} virtual void VFunc21() {} virtual void VFunc22() {} virtual void VFunc23() {}
    virtual void VFunc24() {} virtual void VFunc25() {} virtual void VFunc26() {} virtual void VFunc27() {}
    virtual void VFunc28() {} virtual void VFunc29() {}
    virtual CVector GetPointPosition(int nPointId); // +0x78 (slot 30)
    virtual void VFunc31() {} virtual void VFunc32() {} virtual void VFunc33() {}
    virtual float GetPointHeight(int nPointId);     // +0x88 (slot 34)

    int TestSweepBox(int nStartId, int nEndId, const CVector* pMin, const CVector* pMax, float fRadius, CCollisionFilter* pFilter);
    int CheckSweepPath(int nStartId, int nEndId, int nHeightIdA, int nHeightIdB, float fRadius, CCollisionFilter* pFilter);
};

int CPathMesh::CheckSweepPath(int nStartId, int nEndId, int nHeightIdA, int nHeightIdB, float fRadius, CCollisionFilter* pFilter) {
    CVector vStart = GetPointPosition(nStartId);
    CVector vEnd = GetPointPosition(nEndId);
    float fZMin = GetPointHeight(nHeightIdA);
    float fZMax = GetPointHeight(nHeightIdB);

    CVector vDir(0.0f, 0.0f, 0.0f);
    CVector vDiff = vEnd - vStart;
    if (pFilter != 0 && pFilter->m_bIgnoreZ != 0) {
        vDiff.z = 0.0f;
    }

    vDir = VectorNormalize(vDiff);
    CVector vUp(0.0f, 0.0f, 1.0f);
    CVector vRight = VectorNormalize(VectorCross(vUp, vDir));

    CVector vFwd = vDir * (fRadius + 0.1f);
    CVector vSide = vRight * (fRadius + 0.1f);

    CVector vCorners[4];
    vCorners[0] = vSide + vStart;
    vCorners[1] = vSide + vEnd + vFwd;
    vCorners[2] = vEnd - vSide + vFwd;
    vCorners[3] = vStart - vSide;

    {
        CVector vMax;
        CVector vMin;
        vMax.x = MAX_F(vCorners[0].x, MAX_F(vCorners[1].x, MAX_F(vCorners[2].x, vCorners[3].x))) + fRadius;
        vMax.y = MAX_F(vCorners[0].y, MAX_F(vCorners[1].y, MAX_F(vCorners[2].y, vCorners[3].y))) + fRadius;
        vMax.z = fZMax + 0.05f;

        vMin.x = MIN_F(vCorners[0].x, MIN_F(vCorners[1].x, MIN_F(vCorners[2].x, vCorners[3].x))) - fRadius;
        vMin.y = MIN_F(vCorners[0].y, MIN_F(vCorners[1].y, MIN_F(vCorners[2].y, vCorners[3].y))) - fRadius;
        vMin.z = fZMin - 0.05f;

        return TestSweepBox(nStartId, nEndId, &vMin, &vMax, fRadius, pFilter);
    }
}
