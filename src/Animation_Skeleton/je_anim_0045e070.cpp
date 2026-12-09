// Function: je_anim_0045e070
// Address:  0x0045e070 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:42:59.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045e070
/*
 * Notes:
 * Evaluates a skeleton/animation track's interpolated 3D position vector (`CSkeletonInterpolator::EvaluatePosition`, `Animation_Skeleton.cpp`, `__thiscall`, `ret 0x8`, returning `Vector3` by value via hidden sret pointer, called by `0x0045e300`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CSkeletonInterpolator` exposing `Vector3 LerpVector(const Vector3& vStart, const Vector3& vEnd, float fAlpha)` (`0x0045d480`).
 * - `pTrack`: `const CAnimTrack*` holding bitfield `uint8_t m_nFlags` at `+0x10` (bit 1 / `0x02` marks completion/snap-to-end), `float m_fInvDuration` at `+0x24`, `float m_fElapsed` at `+0x2c`, `Vector3 m_vStartPos` at `+0x6c`, and `Vector3 m_vEndPos` at `+0x78`.
 * 
 * Algorithm & side effects:
 * 1. If `(pTrack->m_nFlags & 2)` is set, skips interpolation and assigns `vResult = pTrack->GetEndPos()`.
 * 2. Otherwise compares `pTrack->GetStartPos() == pTrack->GetEndPos()` (`0x005c2930`). When endpoints are equal, assigns `vResult = pTrack->GetEndPos()` without invoking interpolation.
 * 3. Otherwise computes `fAlpha = pTrack->m_fElapsed * pTrack->m_fInvDuration` and assigns `vResult = LerpVector(pTrack->GetStartPos(), pTrack->GetEndPos(), fAlpha)`.
 * 4. Returns `vResult` via a single shared epilogue copying the three floats `(ECX, EDX, ESI)` into the caller's sret buffer.
 * 
 * Compiler codegen notes:
 * - By-value inline getters `GetStartPos()`/`GetEndPos()` materialize the stack `Vector3` copies passed to `operator==` and `LerpVector`, while assigning to a single `Vector3 vResult` inhibits NRVO on `LerpVector` to produce the exact 36-byte (`0x24`) three-vector temporary frame and dead-slot `fAlpha` spill (`[esp+0x3c]`).
 */

#include "je_common.h"

int operator==(const Vector3& a, const Vector3& b);

struct CAnimTrack {
    uint8_t m_aPad00[0x10];
    uint8_t m_nFlags;        // +0x10
    uint8_t m_aPad11[0x13];
    float m_fInvDuration;    // +0x24
    uint8_t m_aPad28[0x04];
    float m_fElapsed;        // +0x2c
    uint8_t m_aPad30[0x3c];
    Vector3 m_vStartPos;     // +0x6c
    Vector3 m_vEndPos;       // +0x78

    Vector3 GetStartPos() const { return m_vStartPos; }
    Vector3 GetEndPos() const { return m_vEndPos; }
};

struct CSkeletonInterpolator {
    Vector3 LerpVector(const Vector3& vStart, const Vector3& vEnd, float fAlpha);

    Vector3 EvaluatePosition(const CAnimTrack* pTrack);
};

Vector3 CSkeletonInterpolator::EvaluatePosition(const CAnimTrack* pTrack)
{
    Vector3 vResult;

    if (pTrack->m_nFlags & 2) {
        vResult = pTrack->GetEndPos();
    } else if (pTrack->GetStartPos() == pTrack->GetEndPos()) {
        vResult = pTrack->GetEndPos();
    } else {
        float fAlpha = pTrack->m_fElapsed * pTrack->m_fInvDuration;
        vResult = LerpVector(pTrack->GetStartPos(), pTrack->GetEndPos(), fAlpha);
    }

    return vResult;
}
