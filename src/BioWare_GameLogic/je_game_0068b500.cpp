// Function: je_game_0068b500
// Address:  0x0068b500 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:35:00.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b500
/*
 * Notes:
 * Finds the spline/keyframe segment index for a given timestamp by scanning the sorted keyframe time array and clamping the final index to `m_nKeyCount - 2` so `nSegment + 1` remains valid for interpolation.
 * 
 * Subsystem & Role:
 * Part of the gameplay spline/camera/animation track subsystem (`CGameSplineTrack::FindSegmentIndex`). Maps a continuous time value `fTime` to the starting keyframe index of the enclosing segment `[m_pKeyTimes[i], m_pKeyTimes[i + 1]]`.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGameSplineTrack*` containing:
 *   - `+0x16c`: `int m_nKeyCount`
 *   - `+0x170`: `float* m_pKeyTimes` (array of keyframe timestamps)
 * - `fTime` (`float`): query timestamp.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nSegment = 0`.
 * 2. Loops `i` from `0` to `m_nKeyCount - 1`: whenever `fTime > m_pKeyTimes[i]`, updates `nSegment = i`.
 * 3. If `nSegment == m_nKeyCount - 1`, decrements `nSegment` by 1 so the caller can safely interpolate between `nSegment` and `nSegment + 1`.
 * 4. Returns `nSegment`. Pure read-only lookup with no side effects.
 * 
 * Edge Cases & Invariants:
 * - When `fTime <= m_pKeyTimes[0]`, returns `0` (or `-1` if `m_nKeyCount == 1`).
 * - When `fTime > m_pKeyTimes[m_nKeyCount - 1]`, clamps to `m_nKeyCount - 2`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` automatically unrolls the simple float-comparison loop 4x (with `esi` offset by `+8` so four elements are accessed at `[esi-8]`, `[esi-4]`, `[esi]`, `[esi+4]`) followed by a scalar remainder loop for the last `m_nKeyCount % 4` entries.
 */

class CGameSplineTrack {
public:
    unsigned char m_pad00[0x16c];
    int m_nKeyCount;
    float* m_pKeyTimes;

    int FindSegmentIndex(float fTime);
};

int CGameSplineTrack::FindSegmentIndex(float fTime) {
    int nSegment = 0;
    for (int i = 0; i < m_nKeyCount; ++i) {
        if (fTime > m_pKeyTimes[i]) {
            nSegment = i;
        }
    }
    if (nSegment == m_nKeyCount - 1) {
        nSegment--;
    }
    return nSegment;
}
