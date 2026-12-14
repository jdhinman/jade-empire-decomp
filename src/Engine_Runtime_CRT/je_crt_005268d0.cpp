// Function: je_crt_005268d0
// Address:  0x005268d0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:00:56.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005268d0
/*
 * Notes:
 * UpdatePulseAlpha (VA 0x005268d0, Engine_Runtime_CRT.cpp) is a __cdecl per-frame animation tick that drives a triangular-wave alpha/intensity pulse oscillating linearly between 0.4f and 1.0f with a 0.75-second half-period.
 * 
 * Parameters:
 * - fDeltaTime (esp+0x4): elapsed frame time in seconds.
 * 
 * Globals:
 * - g_fPulseTimer (0x0075b63c, float): countdown timer initialized to 0.75f.
 * - g_bPulseIncreasing (0x0076cb70, int): direction flag (1 = ramping 0.4f -> 1.0f, 0 = ramping 1.0f -> 0.4f).
 * - g_fPulseAlpha (0x0075b640, float): output interpolated pulse factor in [0.4f, 1.0f].
 * 
 * Algorithm & Side Effects:
 * 1. Subtracts fDeltaTime from g_fPulseTimer. When g_fPulseTimer <= 0.0f, resets g_fPulseTimer to 0.75f and flips g_bPulseIncreasing via (g_bPulseIncreasing == 0).
 * 2. Selects endpoints (fEnd=1.0f, fStart=0.4f) when increasing or (fEnd=0.4f, fStart=1.0f) when decreasing.
 * 3. Computes normalized progress fT = (0.75f - g_fPulseTimer) / 0.75f (constant-folded by MSVC to multiply by 1.3333334f) and writes g_fPulseAlpha = fStart + fT * (fEnd - fStart).
 * 
 * Codegen Notes:
 * Assigning fEnd before fStart in both branches and evaluating fStart + fT * (fEnd - fStart) reproduces the exact x87 stack layout (fxch st(2); fsub st,st(1); fmulp st(2),st; fxch st(1); fadd st,st(1)) across all 30 instructions with stack_delta=0.
 */

extern float g_fPulseTimer;
extern int g_bPulseIncreasing;
extern float g_fPulseAlpha;

void UpdatePulseAlpha(float fDeltaTime) {
    g_fPulseTimer -= fDeltaTime;
    if (g_fPulseTimer <= 0.0f) {
        g_fPulseTimer = 0.75f;
        g_bPulseIncreasing = (g_bPulseIncreasing == 0);
    }
    float fEnd;
    float fStart;
    if (g_bPulseIncreasing != 0) {
        fEnd = 1.0f;
        fStart = 0.4f;
    } else {
        fEnd = 0.4f;
        fStart = 1.0f;
    }
    float fT = (0.75f - g_fPulseTimer) / 0.75f;
    g_fPulseAlpha = fStart + fT * (fEnd - fStart);
}
