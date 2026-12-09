// Function: je_render_005b6760
// Address:  0x005b6760 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:21:12.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6760
/*
 * Notes:
 * Subsystem: Renderer Configuration / Text Token Parsing (`ParseBoolToken`).
 * 
 * Role: `ParseBoolToken(const char* szInput, bool* pbOut)` (`__cdecl`, 2 stack parameters) extracts the first whitespace-delimited token from `szInput` via `sscanf` and sets `*pbOut` to `true` for `"true"` or `"1"` and `false` for `"false"` or `"0"` (case-insensitive via `_stricmp`), leaving `*pbOut` unchanged if unrecognized.
 * 
 * Parameters & Stack Layout:
 * - `szInput` (`[esp+0x10]` after `sub esp, 0xc`): Null-terminated input text buffer.
 * - `pbOut` (`[esp+0x2c]` after `push esi` and `sscanf`/`_stricmp` args, cached in `esi`): Output boolean pointer.
 * - Local frame (`sub esp, 0xc`): 8-byte `char szToken[8]` (`[esp+0x4]`) plus 4-byte `/GS` security cookie (`[esp+0x8]`, checked via `__security_check_cookie` at `0x6b2a40`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `szToken[0] = '\0'` and calls `sscanf(szInput, "%s", szToken)` (`0x6b29db`).
 * 2. Sequentially checks `_stricmp("true", szToken) == 0`, `_stricmp("false", szToken) == 0`, `_stricmp("1", szToken) == 0`, and `_stricmp("0", szToken) == 0` (`0x6b56cc`), writing `1` or `0` to `*pbOut` on each match.
 * 
 * Compiler Codegen Notes:
 * The 8-byte `char szToken[8]` array activates MSVC 7.1 `/GS` stack cookie protection, and the compiler combines stack cleanup for `sscanf` (`0xc`) and the first `_stricmp` (`0x8`) into a single `add esp, 0x14`.
 */

extern "C" int sscanf(const char* szBuffer, const char* szFormat, ...);
extern "C" int _stricmp(const char* szStr1, const char* szStr2);

void ParseBoolToken(const char* szInput, bool* pbOut) {
    char szToken[8];
    szToken[0] = '\0';
    sscanf(szInput, "%s", szToken);

    if (_stricmp("true", szToken) == 0) {
        *pbOut = true;
    }
    if (_stricmp("false", szToken) == 0) {
        *pbOut = false;
    }
    if (_stricmp("1", szToken) == 0) {
        *pbOut = true;
    }
    if (_stricmp("0", szToken) == 0) {
        *pbOut = false;
    }
}
