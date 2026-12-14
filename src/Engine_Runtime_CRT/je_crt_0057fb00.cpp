// Function: je_crt_0057fb00
// Address:  0x0057fb00 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:49:49.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fb00
/*
 * Notes:
 * CScriptEntryTable::RemoveEntryByKey (VA 0x0057fb00, 29 bytes) is a `__thiscall` lookup-and-remove wrapper in `Engine_Runtime_CRT.cpp` that searches for a 32-bit key via `FindEntryIndex(nKey)` (0x0057ec50) and, if a valid non-negative index is returned, deletes the corresponding entry via `RemoveEntryAt(nIndex)` (0x0057f940).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the table/container object, preserved in `esi` across the lookup call and restored into `ecx` before the removal call.
 * - `nKey` (`[esp+0x4]`, `int`): 32-bit key to locate and remove.
 * 
 * Algorithm and Side Effects:
 * 1. Saves `esi`, loads `nKey` into `eax`, pushes `eax`, and calls `FindEntryIndex(nKey)` (0x0057ec50).
 * 2. Tests the returned signed index `eax >= 0` (`test eax, eax; jl`).
 * 3. If non-negative, pushes `eax`, reloads `ecx = esi`, and invokes `RemoveEntryAt(nIndex)` (0x0057f940).
 * 4. Restores `esi` and returns via `ret 0x4`.
 * 
 * Edge Cases and Compiler Codegen:
 * Negative indices (e.g., `-1` not-found sentinel) are safely ignored with no side effects. Compiled under MSVC 7.1 `/O2 /Oy`, it produces 12 compact instructions with no local stack frame.
 */

class CScriptEntryTable {
public:
    int FindEntryIndex(int nKey);
    void RemoveEntryAt(int nIndex);
    void RemoveEntryByKey(int nKey);
};

void CScriptEntryTable::RemoveEntryByKey(int nKey) {
    int nIndex = FindEntryIndex(nKey);
    if (nIndex >= 0) {
        RemoveEntryAt(nIndex);
    }
}
