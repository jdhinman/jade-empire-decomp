// Function: je_render_005b6650
// Address:  0x005b6650 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:31:12.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6650
/*
 * Notes:
 * Function role and subsystem:
 * Free helper function `ParseAsciiVector3` in the Aurora D3D9 renderer subsystem (adjacent to ASCII model/material parsing routines handling `TRUE`/`FALSE`, `ROOT`, `RenderPathID`, and `Texture0`). It parses three whitespace-separated floating-point components from an ASCII text string into a `Vector3` output structure.
 * 
 * Parameters and calling convention:
 * Uses `__cdecl` with two pointer arguments on the stack (caller-cleaned `ret`):
 * - `szText` (`[esp+0x4]`): `const char*` input string containing three floats.
 * - `pOut` (`[esp+0x8]`): `Vector3*` destination struct (`x` at `+0x0`, `y` at `+0x4`, `z` at `+0x8`).
 * 
 * Algorithm and side effects:
 * 1. Loads `pOut` into `eax` and pushes `&pOut->z` (`eax+0x8`), `&pOut->y` (`eax+0x4`), and `&pOut->x` (`eax`).
 * 2. Loads `szText` from `[esp+0x10]` (adjusted for the three pushes), pushes the format literal `"%f %f %f"` (VA 0x006E1B8C), and pushes `szText`.
 * 3. Invokes CRT `sscanf` (at VA 0x006B29DB), cleans up 20 bytes of arguments (`add esp, 0x14`), and returns the number of parsed fields in `eax`.
 * 
 * Edge cases and compiler codegen:
 * If `szText` contains fewer than three floats, `sscanf` returns a count less than 3 and leaves unparsed components unchanged. Under MSVC 7.1 `/O2 /Oy`, the function is frameless and emits 12 instructions cleanly.
 */

extern "C" int sscanf(const char* szBuffer, const char* szFormat, ...);

struct Vector3 {
    float x;
    float y;
    float z;
};

int ParseAsciiVector3(const char* szText, Vector3* pOut) {
    return sscanf(szText, "%f %f %f", &pOut->x, &pOut->y, &pOut->z);
}
