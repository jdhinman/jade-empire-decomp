// Function: je_render_00404980
// Address:  0x00404980 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:28:03.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404980
/*
 * Notes:
 * Role & Subsystem:
 * Path/segment selection method (`CCameraPath::SetActiveSegment`) in the Jade Empire: Special Edition Aurora renderer subsystem (`Aurora_Renderer_D3D9.cpp`, VA 0x00404980, 144 bytes). Activates a specified linear/spline path segment and precomputes its normalized direction vector and segment length for subsequent interpolation updates.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, saved in `esi`): `CCameraPath` instance containing:
 *   - `+0x000`: array of 48-byte (`0x30`) `CCameraPathSegment` entries, each holding `m_vStart` (`Vector3` at `+0x00`) and `m_vEnd` (`Vector3` at `+0x24`).
 *   - `+0x194`: `CPathVector3 m_vDirection` (12 bytes) — normalized segment direction vector.
 *   - `+0x1a0`: `int m_nNumSegments` — valid segment count upper bound.
 *   - `+0x1a4`: `int m_nCurrentSegment` — active segment index.
 *   - `+0x1a8`: `float m_fSegmentLength` — Euclidean length of the active segment.
 *   - `+0x1ac`: `float m_fElapsedDistance` — progress along the active segment (reset to `0.0f`).
 * - `nSegmentIndex` (`[esp+0x4]`, `int`): zero-based segment index to activate.
 * 
 * Algorithm & Side Effects:
 * 1. Bounds-checks `nSegmentIndex >= 0 && nSegmentIndex < m_nNumSegments`; returns immediately with no side effects if out of range.
 * 2. Stores `m_nCurrentSegment = nSegmentIndex` and resets `m_fElapsedDistance = 0.0f`.
 * 3. Computes the displacement vector `m_aSegments[nSegmentIndex].m_vEnd - m_aSegments[nSegmentIndex].m_vStart` into `m_vDirection`.
 * 4. Calls `__cdecl VectorMagnitude(m_vDirection)` (VA 0x005c09a0) and stores the result in `m_fSegmentLength`.
 * 5. Normalizes `m_vDirection` in place via `CPathVector3::operator/=(m_fSegmentLength)` (VA 0x005c0cc0, which guards against zero-length division internally).
 * 
 * Compiler Codegen Details:
 * Inlining the by-value `operator-` produces the exact 12-byte local frame (`sub esp, 0xc`) and interleaved x87 `fld`/`fsub`/`fstp` + 3-DWORD copy into `esi+0x194`. MSVC 7.1 `/O2` reuses the dead stack parameter slot (`[esp+0x1c]`) via `fst` to pass `m_fSegmentLength` to `operator/=` while `fstp [esi+0x1a8]` commits it to memory.
 */

#include "je_common.h"

struct CPathVector3 {
    float x;
    float y;
    float z;

    CPathVector3& operator/=(float fScale);
};

inline CPathVector3 operator-(const CPathVector3& a, const CPathVector3& b) {
    CPathVector3 vResult;
    vResult.x = a.x - b.x;
    vResult.y = a.y - b.y;
    vResult.z = a.z - b.z;
    return vResult;
}

extern float __cdecl VectorMagnitude(const CPathVector3& v);

struct CCameraPathSegment {
    CPathVector3 m_vStart;
    unsigned char m_pad0C[0x18];
    CPathVector3 m_vEnd;
};

class CCameraPath {
public:
    CCameraPathSegment m_aSegments[8];
    unsigned char m_pad180[0x14];
    CPathVector3 m_vDirection;
    int m_nNumSegments;
    int m_nCurrentSegment;
    float m_fSegmentLength;
    float m_fElapsedDistance;

    void SetActiveSegment(int nSegmentIndex);
};

void CCameraPath::SetActiveSegment(int nSegmentIndex) {
    if (nSegmentIndex >= 0 && nSegmentIndex < m_nNumSegments) {
        m_nCurrentSegment = nSegmentIndex;
        m_fElapsedDistance = 0.0f;
        m_vDirection = m_aSegments[nSegmentIndex].m_vEnd - m_aSegments[nSegmentIndex].m_vStart;
        m_fSegmentLength = VectorMagnitude(m_vDirection);
        m_vDirection /= m_fSegmentLength;
    }
}
