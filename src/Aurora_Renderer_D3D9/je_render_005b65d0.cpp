// Function: je_render_005b65d0
// Address:  0x005b65d0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:34:07.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b65d0
/*
 * Notes:
 * SkipHorizontalWhitespace (Aurora_Renderer_D3D9.cpp, VA 0x005b65d0, 33 bytes) advances a C-string pointer past any leading ASCII space (`' '`, 0x20) and horizontal tab (`'\t'`, 0x09) characters, safely returning NULL if given a null pointer.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer text/script parsing utilities (`Aurora_Renderer_D3D9.cpp`, e.g., material, shader, or ASCII model/config file tokenization). Used before parsing tokens on a line while preserving newline/carriage-return terminators.
 * 
 * Parameters & Return Value:
 * - `pszText` (`[esp+0x4]`): nullable `const char*` pointer to the current read position in a NUL-terminated ASCII string.
 * - Returns `const char*` in EAX pointing to the first character that is neither `' '` nor `'\t'` (including `'\0'`, `'\r'`, or `'\n'`), or `NULL` if `pszText` was `NULL`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pszText` into EAX and checks `pszText != NULL`; if null, returns immediately with EAX == 0.
 * 2. Enters a 16-byte-aligned loop that loads `*pszText` into CL, compares against `0x20` (`' '`) and `0x09` (`'\t'`), and increments EAX while either matches.
 * 3. On the first non-horizontal-whitespace byte, branches back to the shared `ret` instruction with EAX holding the updated pointer. Pure read-only helper with no memory writes or global state changes.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Emits a 7-byte `lea esp, [esp+0]` alignment padding before the loop header at 0x005b65e0 and reuses the early-return `ret` at 0x005b65d8 as the loop exit target.
 */

const char* SkipHorizontalWhitespace(const char* pszText) {
    if (pszText == 0) {
        return 0;
    }
    while (*pszText == ' ' || *pszText == '\t') {
        pszText++;
    }
    return pszText;
}
