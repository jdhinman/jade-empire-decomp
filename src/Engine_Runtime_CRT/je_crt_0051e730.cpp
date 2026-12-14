// Function: je_crt_0051e730
// Address:  0x0051e730 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:08:58.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e730
/*
 * Notes:
 * CExoTableModel::RemoveRow (0x0051e730, 15 B) is a convenience overload forwarding a row index with a default zero flag to an internal 2-argument member routine.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime / UI table container utilities (direct twin of 0x0051e720). Exposes a 1-parameter `__thiscall` entry point that supplies the default `0` second parameter to the underlying implementation at 0x00526ad0.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): preserved untouched and passed directly to the callee.
 * - `nRowIndex` (`[esp+0x04]`): integer index or handle forwarded as the first stack argument.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nRowIndex` from `[esp+0x4]` into `eax`.
 * 2. Pushes `0` (second argument) and `eax` (first argument) onto the stack while keeping `ecx` intact as `this`.
 * 3. Calls `RemoveRowInternal(nRowIndex, 0)` via `__thiscall` (callee cleans 8 bytes) and returns the resulting status in `eax` via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` produces an exact 5-instruction `__thiscall` forwarding stub matching 0x0051e720 byte-for-byte except for the relative call target.
 */

class CExoTableModel {
public:
    int RemoveRowInternal(int nRowIndex, int bForce);
    int RemoveRow(int nRowIndex);
};

int CExoTableModel::RemoveRow(int nRowIndex) {
    return RemoveRowInternal(nRowIndex, 0);
}
