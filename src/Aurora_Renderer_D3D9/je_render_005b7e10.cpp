// Function: je_render_005b7e10
// Address:  0x005b7e10 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:17:00.132Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7e10
/*
 * Notes:
 * FindRenderEntry(const char* pszName) (Aurora_Renderer_D3D9.cpp, __cdecl, 25 bytes) is the top-level binary-search lookup wrapper for the global sorted render-entry table (`g_apRenderEntries` at 0x0076ed5c, count `g_nRenderEntryCount` at 0x0076ed60).
 * 
 * Parameters & Globals:
 * - `pszName` (`const char*`, `[esp+0x4]`): case-insensitive entry name to search for.
 * - `g_nRenderEntryCount` (`int`, at 0x0076ed60): total number of entries currently in the sorted table.
 * - Callee `FindRenderEntryRange(const char* pszName, int nLow, int nHigh)` (at 0x005b7db0): recursive/iterative binary search comparing `pszName` against entry names at `[entry+0x8]` via `_stricmp`.
 * 
 * Algorithm & Edge Cases:
 * Computes the inclusive upper index `nHigh = g_nRenderEntryCount - 1` and invokes `FindRenderEntryRange(pszName, 0, nHigh)`. When `g_nRenderEntryCount == 0`, `nHigh` is `-1` and `FindRenderEntryRange` exits immediately with NULL (`nHigh < nLow`).
 * 
 * Codegen Notes:
 * Declaring `int nHigh = g_nRenderEntryCount - 1;` as a local before the call prevents MSVC 7.1 `/O2 /G7` from hoisting `pszName` into `ecx`, instead reusing `eax` after `push eax` (`mov eax, [esp+0x8]; push 0; push eax`) with `add eax, -1`.
 */

extern int g_nRenderEntryCount;

void* FindRenderEntryRange(const char* pszName, int nLow, int nHigh);

void* FindRenderEntry(const char* pszName) {
    int nHigh = g_nRenderEntryCount - 1;
    return FindRenderEntryRange(pszName, 0, nHigh);
}
