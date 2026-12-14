// Function: je_crt_0051e720
// Address:  0x0051e720 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:08:57.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e720
/*
 * Notes:
 * CExoTableModel::InsertRow (0x0051e720, 15 B) is a convenience overload forwarding a row index with a default zero flag to an internal 2-argument member routine.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime / UI table container utilities (paired with the sibling wrapper at 0x0051e730). Exposes a 1-parameter `__thiscall` entry point that supplies the default `0` second parameter to the underlying implementation at 0x00526a30.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): preserved untouched and passed directly to the callee.
 * - `nRowIndex` (`[esp+0x04]`): integer index or handle forwarded as the first stack argument.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nRowIndex` from `[esp+0x4]` into `eax`.
 * 2. Pushes `0` (second argument) and `eax` (first argument) onto the stack while preserving `ecx` as `this`.
 * 3. Invokes `InsertRowInternal(nRowIndex, 0)` via `__thiscall` (which cleans its 8-byte stack frame) and returns its result in `eax` via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a 5-instruction leaf-style `__thiscall` thunk with no local stack allocation, no callee-saved register pushes, and `ret 0x4` to clean the single 32-bit stack parameter.
 */

class CExoTableModel {
public:
    int InsertRowInternal(int nRowIndex, int bForce);
    int InsertRow(int nRowIndex);
};

int CExoTableModel::InsertRow(int nRowIndex) {
    return InsertRowInternal(nRowIndex, 0);
}
