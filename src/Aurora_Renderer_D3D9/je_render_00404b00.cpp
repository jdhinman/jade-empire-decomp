// Function: je_render_00404b00
// Address:  0x00404b00 (547 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:33.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404b00
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall spline-projection method (VA 0x00404B00, 547 bytes, ret 0xc) on a piecewise cubic curve object. Parameters are pTarget (const Vec3*, input 3D point), pOut (Vec3*, receives final evaluated spline position), and bMultiSegment (int32_t, when non-zero allows stepping across multiple adjacent segments; when zero, advances at most one segment). Object layout: offset +0x00 holds an array of 0x30-byte (48-byte) SplineSegment entries containing four 12-byte Vec3 control points (p0 at +0x00, p1 at +0x0c, p2 at +0x18, p3 at +0x24); offset +0x1A0 stores int32_t m_nNumSegments; +0x1A4 stores int32_t m_nCurSegment; +0x1A8 stores float m_fSegLength; and +0x1AC stores float m_fSegParam. In the main while(!bDone) loop, each iteration copies the active segment's endpoints p0 and p3, calls __cdecl ClosestPointOnSegment (0x005D5260, discarding its x87 ST(0) float return via fstp st(0)), and compares pOut against p0 and p3 via __cdecl VectorsEqual (0x005C2930). Hitting p0 decrements m_nCurSegment if > 0; hitting p3 increments it if < m_nNumSegments - 1; both branches tail-merge the writeback to +0x1A4 and set bDone = (bMultiSegment == 0), producing MSVC 7.1's sete al / test eax, eax / je sequence. After segment selection, __thiscall PrepareSegment (0x00404980) updates m_fSegLength, the point is re-projected onto the final chord, delta = projPoint - segStart uses a value-returning Vec3::operator- (creating the fifth 12-byte stack slot in the 0x3C-byte frame), and m_fSegParam is set to 0.0f whenever m_fSegLength <= 0.0f (preventing divide-by-zero on degenerate segments) or VectorLength(&delta) / m_fSegLength via __cdecl 0x005C09A0. Finally, __thiscall EvaluateSegment (0x00404A10) evaluates the spline at (m_nCurSegment, m_fSegParam) into pOut.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" {
    float ClosestPointOnSegment(const Vec3* pPoint, const Vec3* pStart, const Vec3* pEnd, Vec3* pOut);
    int32_t VectorsEqual(const Vec3* a, const Vec3* b);
    float VectorLength(const Vec3* v);
}

struct SplineSegment {
    Vec3 p0;
    Vec3 p1;
    Vec3 p2;
    Vec3 p3;
};

struct SplinePath {
    SplineSegment m_segments[8];
    uint8_t m_pad180[0x20];
    int32_t m_nNumSegments;
    int32_t m_nCurSegment;
    float m_fSegLength;
    float m_fSegParam;

    void PrepareSegment(int32_t segIndex);
    void EvaluateSegment(int32_t segIndex, float t, Vec3* pOut);
    void sub_00404b00(const Vec3* pTarget, Vec3* pOut, int32_t bMultiSegment);
};

void SplinePath::sub_00404b00(const Vec3* pTarget, Vec3* pOut, int32_t bMultiSegment) {
    Vec3 delta;
    Vec3 projPoint;
    Vec3 segStart;
    Vec3 segEnd;
    int32_t bDone = 0;

    while (!bDone) {
        segStart = m_segments[m_nCurSegment].p0;
        segEnd = m_segments[m_nCurSegment].p3;
        ClosestPointOnSegment(pTarget, &segStart, &segEnd, pOut);
        if (VectorsEqual(pOut, &segStart)) {
            if (m_nCurSegment > 0) {
                m_nCurSegment--;
                bDone = (bMultiSegment == 0);
            } else {
                bDone = 1;
            }
        } else if (VectorsEqual(pOut, &segEnd)) {
            if (m_nCurSegment < m_nNumSegments - 1) {
                m_nCurSegment++;
                bDone = (bMultiSegment == 0);
            } else {
                bDone = 1;
            }
        } else {
            bDone = 1;
        }
    }

    PrepareSegment(m_nCurSegment);
    segStart = m_segments[m_nCurSegment].p0;
    segEnd = m_segments[m_nCurSegment].p3;
    ClosestPointOnSegment(pTarget, &segStart, &segEnd, &projPoint);
    delta = projPoint - segStart;
    if (m_fSegLength <= 0.0f) {
        m_fSegParam = 0.0f;
    } else {
        m_fSegParam = VectorLength(&delta) / m_fSegLength;
    }
    EvaluateSegment(m_nCurSegment, m_fSegParam, pOut);
}
