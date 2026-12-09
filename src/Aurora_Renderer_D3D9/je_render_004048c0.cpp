// Function: je_render_004048c0
// Address:  0x004048c0 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:53:23.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004048c0
/*
 * Notes:
 * Function: CBezierTrack::AddCurve(const Vector& vP0, const Vector& vP1, const Vector& vP2, const Vector& vP3)
 * Subsystem: Renderer / Camera & Path Spline System (beziertrack.cpp)
 * 
 * Role: Appends a cubic Bezier curve segment defined by four 3D control points (start point vP0, two intermediate tangents vP1 and vP2, and end point vP3) to a fixed-capacity CBezierTrack and updates the cached track length/parameterization table.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CBezierTrack instance containing:
 *   - +0x000: CBezierCurve m_aCurves[8] (each curve is 0x30 = 48 bytes: four consecutive 12-byte Vector control points at offsets +0x00, +0x0c, +0x18, +0x24; total 0x180 bytes).
 *   - +0x1a0: int m_nNumCurves (current count of stored segments, max 8).
 * - vP0..vP3 (const Vector&): Four 3-float control point references passed on the stack.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether m_nNumCurves >= 8. If full, reports an assertion via g_pExoBase->m_pExoDebug->Assert(0x56, ".\\beziertrack.cpp", "CBezierTrack::AddCurve() - No Curves Left.") and returns early without mutating the track.
 * 2. Copies vP0..vP3 into m_aCurves[m_nNumCurves].m_vControl[0..3].
 * 3. Increments m_nNumCurves by 1 and calls RecalculateLength() (0x00404860) to refresh derived segment arc-length data.
 * 
 * Compiler Notes:
 * MSVC 7.1 reloads m_nNumCurves before each control-point store because const Vector& parameters can alias this, and shrink-wraps the esi save past the capacity-check branch. Uses /G7 add-by-1 encoding for m_nNumCurves++.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CBezierCurve {
    Vector m_vControl[4];
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CBezierTrack {
public:
    CBezierCurve m_aCurves[8];
    unsigned char m_pad180[0x20];
    int m_nNumCurves;

    void RecalculateLength();
    void AddCurve(const Vector& vP0, const Vector& vP1, const Vector& vP2, const Vector& vP3);
};

void CBezierTrack::AddCurve(const Vector& vP0, const Vector& vP1, const Vector& vP2, const Vector& vP3) {
    if (m_nNumCurves >= 8) {
        g_pExoBase->m_pExoDebug->Assert(0x56, ".\\beziertrack.cpp", "CBezierTrack::AddCurve() - No Curves Left.");
        return;
    }

    m_aCurves[m_nNumCurves].m_vControl[0] = vP0;
    m_aCurves[m_nNumCurves].m_vControl[1] = vP1;
    m_aCurves[m_nNumCurves].m_vControl[2] = vP2;
    m_aCurves[m_nNumCurves].m_vControl[3] = vP3;
    m_nNumCurves++;
    RecalculateLength();
}
