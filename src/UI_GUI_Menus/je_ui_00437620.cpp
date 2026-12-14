// Function: je_ui_00437620
// Address:  0x00437620 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:08:07.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437620
/*
 * Notes:
 * Function Role & Subsystem:
 * CMenuRandomHelper::RollProbability (UI_GUI_Menus.cpp) evaluates a Bernoulli probability check by sampling the CRT pseudorandom number generator (`rand()`) normalized to [0.0, 1.0] and testing whether the sample is less than or equal to a caller-supplied threshold.
 * 
 * Calling Convention & Layout:
 * Callee-cleaned 1-argument function (`ret 0x4`, __thiscall member function with unused `this` or __stdcall helper) taking `float fThreshold` at `[esp+0x8]` (after a 4-byte scratch slot pushed via `push ecx`) and returning `int` (`1` on success, `0` on failure) in EAX.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. Calls CRT `rand()` (advancing the thread/process RNG state) returning an integer in `[0, 32767]`.
 * 2. Converts the integer result to floating point and multiplies by `1.0f / 32767.0f` (`3.051851e-05f`).
 * 3. Compares the normalized roll against `fThreshold`: returns `1` if `roll <= fThreshold`, otherwise returns `0`.
 * Edge cases: `fThreshold >= 1.0f` always succeeds (`1`); `fThreshold < 0.0f` or `NaN` always fails (`0`); `fThreshold == 0.0f` succeeds only when `rand() == 0`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) reserves a 4-byte stack spill slot with `push ecx` to transfer EAX to x87 via `fild DWORD PTR [esp]`, multiplies by the single-precision reciprocal constant, compares with `fcomp DWORD PTR [esp+0x8]`, and tests `fnstsw ax; test ah, 0x41; jp` to branch to the `xor eax, eax` tail epilogue.
 */

extern "C" int __cdecl rand(void);

class CMenuRandomHelper {
public:
    int RollProbability(float fThreshold);
};

int CMenuRandomHelper::RollProbability(float fThreshold) {
    if ((float)rand() * (1.0f / 32767.0f) <= fThreshold) {
        return 1;
    }
    return 0;
}
