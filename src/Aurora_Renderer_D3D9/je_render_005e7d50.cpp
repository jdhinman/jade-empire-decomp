// Function: je_render_005e7d50
// Address:  0x005e7d50 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:12.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7d50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper function (VA 0x005e7d50, 78 bytes, 0 callee-popped args) that tests whether pszTarget ([esp+0x4], loaded at [esp+0xc] after push esi; push edi) is strictly longer than pszPrefix ([esp+0x8]) and has 'b' or 'B' at index strlen(pszPrefix). Called by je_render_005e7dd0 and je_render_00624b60, likely to check a trailing tag character after a base/prefix string. Codegen rationale: MSVC .NET 2003 (/O2 /Oi) inlines both strlen calls into byte-scanning loops; storing size_t len = strlen(pszPrefix) first evaluates pszPrefix before pszTarget and emits unsigned ja for the early-out check. pszTarget[len] is sign-extended via movsx before calling je_crt_006b4aff (tolower) and comparing to 0x62 ('b') via sete cl / mov al, cl. Edge cases: no null-pointer guards on either string argument, and signed char values >= 0x80 sign-extend before tolower.
 */

#include "je_common.h"
#include <string.h>
#include <ctype.h>

bool __cdecl sub_005e7d50(const char* pszTarget, const char* pszPrefix) {
    size_t len = strlen(pszPrefix);
    if (strlen(pszTarget) <= len) {
        return false;
    }
    return tolower(pszTarget[len]) == 'b';
}
