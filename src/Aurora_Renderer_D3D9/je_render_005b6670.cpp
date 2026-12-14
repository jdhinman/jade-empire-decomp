// Function: je_render_005b6670
// Address:  0x005b6670 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:31:15.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6670
/*
 * Notes:
 * Function role and subsystem:
 * Free helper function `ParseAsciiToken` in the Aurora D3D9 renderer subsystem (immediately following `ParseAsciiVector3` at VA 0x005B6650 in the ASCII model/material parser). It extracts a single whitespace-delimited token string via `sscanf` and ensures the output buffer is empty if zero tokens are matched.
 * 
 * Parameters and calling convention:
 * Uses `__cdecl` with two pointer parameters on the stack (caller-cleaned `ret`):
 * - `szText` (`[esp+0x4]`): `const char*` input string.
 * - `szOut` (`[esp+0x8]`): `char*` destination buffer for the parsed token.
 * 
 * Algorithm and side effects:
 * 1. Loads `szText` into `eax`, saves `esi`, and loads `szOut` into `esi`.
 * 2. Calls CRT `sscanf(szText, "%s", szOut)` (format string `"%s"` at VA 0x006E3490, `sscanf` at VA 0x006B29DB) and cleans up 12 bytes of stack arguments (`add esp, 0xC`).
 * 3. Tests `eax` (`test eax, eax; jne`). If `sscanf` returned `0`, writes `al` (`0`) to `szOut[0]` (`mov BYTE PTR [esi], al`) to null-terminate an empty string.
 * 4. Restores `esi` and returns.
 * 
 * Edge cases and compiler codegen:
 * Note that `EOF` (`-1`) is non-zero, so only a `0` return value explicitly clears `szOut[0]`. Under MSVC 7.1 `/O2 /Oy`, reusing `al` (known to be `0` after `test eax, eax; jne`) produces the compact 13-instruction sequence.
 */

extern "C" int sscanf(const char* szBuffer, const char* szFormat, ...);

void ParseAsciiToken(const char* szText, char* szOut) {
    if (sscanf(szText, "%s", szOut) == 0) {
        szOut[0] = '\0';
    }
}
