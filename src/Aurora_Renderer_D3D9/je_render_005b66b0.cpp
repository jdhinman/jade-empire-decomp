// Function: je_render_005b66b0
// Address:  0x005b66b0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:10:43.744Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b66b0
/*
 * Notes:
 * ParseBoolOrInt (VA 0x005b66b0, Aurora_Renderer_D3D9.cpp) is a __cdecl text-config parser helper used by the Aurora ASCII model/material parser to read a boolean or integer field from a token string.
 * 
 * Parameters:
 * - szStr (esp+0x4): const char* input string to parse.
 * - pOut (esp+0x8): int* destination receiving the parsed integer/boolean value.
 * 
 * Algorithm & Side Effects:
 * 1. Calls sscanf(szStr, "%d", pOut) (VA 0x006b29db). If an integer was matched (return value != 0), leaves *pOut as parsed and returns.
 * 2. Otherwise initializes a 64-byte stack buffer szBuf[0] = 0, scans a token via sscanf(szStr, "%s", szBuf), and compares it case-insensitively with _stricmp (VA 0x006b56cc):
 *    - If _stricmp("TRUE", szBuf) == 0, sets *pOut = 1.
 *    - If _stricmp("FALSE", szBuf) == 0, sets *pOut = 0.
 *    - If neither matches, *pOut is left unmodified.
 * 
 * Codegen Notes:
 * The 64-byte local char array triggers MSVC 7.1's /GS stack security cookie (sub esp, 0x44; __security_check_cookie at VA 0x006b2a40), matching all 42 instructions (stack_delta=0) on the first pass.
 */

#include <stdio.h>
#include <string.h>

void ParseBoolOrInt(const char* szStr, int* pOut) {
    char szBuf[64];
    if (sscanf(szStr, "%d", pOut) == 0) {
        szBuf[0] = 0;
        sscanf(szStr, "%s", szBuf);
        if (_stricmp("TRUE", szBuf) == 0) {
            *pOut = 1;
        }
        if (_stricmp("FALSE", szBuf) == 0) {
            *pOut = 0;
        }
    }
}
