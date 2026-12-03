// Function: je_game_004191a0
// Address:  0x004191a0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:23:18.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004191a0
/*
 * Notes:
 * What it does: takes one byte-sized tier index and returns one of six hard-coded float scale factors, saturated at both ends. Ladder: 0 -> 0.0, 1 -> 0.0, 2 -> 0.25, 3 -> 0.333, 4 -> 0.5, 5 -> 0.75, 6 -> 1.0, 7 -> 1.0, and every value above 7 also returns 0.25 (the same slot case 2 uses). ABI: __stdcall, exactly one stack argument, callee pops it (ret 0x4); the float comes back in x87 ST(0) via fld, so callers read it with fstp into a memory slot. It is a leaf with no frame pointer, no locals, no calls and no exception handling, so /GS never installs a cookie and /EHsc contributes nothing -- the body is nothing but a jump table and constant loads. Engine role: a small ordinal-to-multiplier trampoline. In this build it has a single known caller, a large BioWare_GameLogic routine (je_game_0041c4f0) that immediately computes 1.0f minus the returned value, so callers use the result and its complement together -- a blend/fraction table rather than a plain damage or quantity lookup. Modding notes: to retune the ladder, change the six float literals only; the switch shape decides the emitted code. Keep the case set dense over 0..7 or MSVC abandons the table and emits a comparison chain, which changes the byte count. The 0.333 rung must stay a decimal literal -- substituting 1.0f/3.0f changes the constant to 0.33333334 and breaks the match. Values above 7 are not guarded: they are silently mapped to 0.25, so a caller that lets the tier drift out of range gets the quarter-scale default rather than an error. The exact game-system name is unverified.
 */

// Maps a small ordinal tier (0..7) onto a fixed ladder of scale factors.
// 0 -> 0.0, 1 -> 0.0, 3 -> 0.333, 4 -> 0.5, 5 -> 0.75, 6/7 -> 1.0.
// Anything else, including every value above 7, falls to the 0.25 default.
float __stdcall GetTierScaleFactor(unsigned char nTier)
{
    switch (nTier)
    {
    case 0:
    case 1:
        return 0.0f;

    case 3:
        return 0.333f;

    case 4:
        return 0.5f;

    case 5:
        return 0.75f;

    case 6:
    case 7:
        return 1.0f;

    default:
        return 0.25f;
    }
}
