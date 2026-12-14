// Function: je_render_00597dc0
// Address:  0x00597dc0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:38:33.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597dc0
/*
 * Notes:
 * Subsystem & Role:
 * `GetExecutableDirectory` is a `__cdecl` path utility in `Aurora_Renderer_D3D9.cpp` that extracts the directory prefix (including the trailing backslash) from the cached global executable path buffer `g_szExecutablePath` into a caller-supplied output buffer.
 * 
 * Parameters & Data Structures:
 * - `pszOutDir` (`[esp+0x4]`): destination null-terminated `char*` buffer large enough to hold the directory prefix plus its null terminator.
 * - `g_szExecutablePath` (global `char[260]`): static buffer holding the full path of the running executable (including at least one `'\\'` path separator).
 * 
 * Algorithm & Side Effects:
 * The function searches backward in `g_szExecutablePath` for the final backslash (`0x5C`) using `strrchr`. It computes the prefix length including that backslash as `(strrchr(g_szExecutablePath, '\\') - g_szExecutablePath) + 1`, copies that many bytes into `pszOutDir` via `strncpy`, and explicitly writes a terminating `'\0'` byte at `pszOutDir[nDirLen]`. Only `pszOutDir` is modified.
 * 
 * Edge Cases & Codegen:
 * The function assumes `g_szExecutablePath` contains at least one `'\\'` character; if `strrchr` returned `NULL`, the pointer subtraction would produce a negative/invalid length. Under MSVC 7.1 `/O2`, both `strrchr` and `strncpy` remain out-of-line CRT calls, the stack cleanup for both calls is coalesced into a single `add esp, 0x14`, and `(ptr - g_szExecutablePath) + 1` folds the constant base subtraction into `mov eax, 1; sub eax, offset g_szExecutablePath; add esi, eax`.
 */

#include "je_common.h"
#include <string.h>

extern char g_szExecutablePath[260];

void GetExecutableDirectory(char* pszOutDir) {
    int32_t nDirLen = (int32_t)(strrchr(g_szExecutablePath, '\\') - g_szExecutablePath) + 1;
    strncpy(pszOutDir, g_szExecutablePath, nDirLen);
    pszOutDir[nDirLen] = '\0';
}
