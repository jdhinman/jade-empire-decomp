// Function: je_game_0068b310
// Address:  0x0068b310 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:57:04.631Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b310
/*
 * Notes:
 * Subsystem: Minigame Spline Track Buffer Allocation (`CMGTrack::AllocateControlPoints`, BioWare_GameLogic.cpp).
 * Role: Allocates the cumulative arc-length time array (`m_pArcLengths`) and 3D control-point array (`m_pControlPoints`) for a Flyer minigame spline track, adding 2 phantom endpoint slots (`nPoints + 2`) required by cubic spline evaluation.
 * 
 * Parameters & Key Struct Offsets (`CMGTrack*` in `ecx`):
 * - `+0x16c`: `int m_nControlPoints` (set to `nPoints + 2`).
 * - `+0x170`: `float* m_pArcLengths` (allocated as `new float[m_nControlPoints]`, byte size `count * 4`).
 * - `+0x174`: `CVector3* m_pControlPoints` (allocated as `new CVector3[m_nControlPoints]`, byte size `count * 12`).
 * - `nPoints` (`int`, `[esp+0x4]`): logical number of track waypoints (`ret 0x4`).
 * 
 * Algorithm & Codegen Details:
 * Stores `nPoints + 2` in `m_nControlPoints`, allocates `m_pArcLengths` via `operator new[]` (`0x6b27aa`), and allocates `m_pControlPoints` via `operator new[]`. Because `CVector3` defines a trivial default constructor zeroing `x`, `y`, and `z` (and no destructor, so no array cookie is prepended), MSVC 7.1 emits a null-checked inline constructor loop zeroing all 3 dwords per element before storing the pointer into `m_pControlPoints` (or `0` on allocation failure). Companion to `CMGTrack::ComputeArcLengths` (`0x68ca40`). Modders injecting custom Flyer paths must account for the `+2` padded control-point count.
 */

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CMGTrack {
public:
    unsigned char m_pad00[0x16c];
    int m_nControlPoints;             // +0x16c
    float* m_pArcLengths;             // +0x170
    CVector3* m_pControlPoints;       // +0x174

    void AllocateControlPoints(int nPoints);
};

void CMGTrack::AllocateControlPoints(int nPoints) {
    m_nControlPoints = nPoints + 2;
    m_pArcLengths = new float[m_nControlPoints];
    m_pControlPoints = new CVector3[m_nControlPoints];
}
