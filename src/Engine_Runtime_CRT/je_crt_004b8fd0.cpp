// Function: je_crt_004b8fd0
// Address:  0x004b8fd0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:52:48.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b8fd0
/*
 * Notes:
 * Subsystem: Creature spatial movement detection (Engine_Runtime_CRT / CCreaturePositionTracker).
 * Role: CCreaturePositionTracker::HasPositionChanged() tests whether the creature's current 3D world position differs meaningfully from its previously recorded position by comparing their delta vector against the zero vector using an epsilon-tolerant comparison.
 * Parameters and struct layout:
 * - this (ecx): CCreaturePositionTracker (creature) with m_vCurrentPos (+0x44..+0x4F, Vector3) and m_vPreviousPos (+0x4B8..+0x4C3, Vector3).
 * - External helper: VectorsNearlyEqual(const Vector3*, const Vector3*) checks whether two 3D vectors are equal within floating-point tolerance.
 * Algorithm and edge cases:
 * Initializes a local zero vector vZero = (0, 0, 0) and computes vDelta = m_vCurrentPos - m_vPreviousPos component-wise on the x87 FPU. Calls VectorsNearlyEqual(&vDelta, &vZero); if non-zero (delta is effectively zero), returns 0, otherwise returns 1.
 * Modding hooks and codegen details:
 * Movement-trigger, stealth, or AI-perception mods can hook this check or inspect m_vPreviousPos (+0x4B8) vs m_vCurrentPos (+0x44). MSVC 7.1 allocates 0x18 bytes for the two Vector3 stack locals, interleaves the zero-vector stores with the x87 subtractions, and holds the return-1 constant in esi.
 */

#include "je_common.h"

extern "C" int __cdecl VectorsNearlyEqual(const Vector3* pA, const Vector3* pB);

class CCreaturePositionTracker {
public:
    unsigned char m_pad00[0x44];
    Vector3 m_vCurrentPos;
    unsigned char m_pad50[0x468];
    Vector3 m_vPreviousPos;

    int HasPositionChanged();
};

int CCreaturePositionTracker::HasPositionChanged() {
    int bChanged = 1;
    Vector3 vZero = { 0.0f, 0.0f, 0.0f };
    Vector3 vDelta;
    vDelta.x = m_vCurrentPos.x - m_vPreviousPos.x;
    vDelta.y = m_vCurrentPos.y - m_vPreviousPos.y;
    vDelta.z = m_vCurrentPos.z - m_vPreviousPos.z;
    if (VectorsNearlyEqual(&vDelta, &vZero)) {
        bChanged = 0;
    }
    return bChanged;
}
