// Function: je_game_00423b40
// Address:  0x00423b40 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:39.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423b40
/*
 * Notes:
 * Function role and subsystem:
 * Convenience wrapper method `C2DA::GetIntEntryOrZero` in the BioWare game logic subsystem (located near `CArea` / `carea.h` helpers). It queries an integer cell from a 2DA table (`C2DA::GetIntEntry` at VA 0x00658500) and returns the cell value on success or `0` if the lookup fails.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`C2DA*`) in `ecx` and two 32-bit integer parameters `nRow` (`[esp+0x4]`) and `nCol` (`[esp+0x8]`), cleaned up by the callee (`ret 0x8`).
 * 
 * Algorithm and side effects:
 * 1. Reuses the stack slot of parameter `nCol` (`&nCol`) as the output pointer for `GetIntEntry(nRow, nCol, &nCol)` after loading the original `nCol` value into `edx`.
 * 2. Calls `C2DA::GetIntEntry` (VA 0x00658500), which writes the parsed integer into `&nCol` and returns a non-zero boolean status on success or `0` on failure.
 * 3. Converts the return value into an all-ones/all-zeros mask via branchless `neg eax; sbb eax, eax` and masks the output integer (`and eax, DWORD PTR [esp+0x8]`), returning `nCol` when non-zero and `0` when zero.
 * 
 * Edge cases and compiler codegen:
 * Passing `&nCol` avoids allocating a separate local variable frame on the stack, allowing MSVC 7.1 `/O2 /Oy` to emit a frameless 11-instruction function with branchless conditional zeroing (`neg; sbb; and`).
 */

class C2DA {
public:
    int GetIntEntry(int nRow, int nCol, int* pValue);
    int GetIntEntryOrZero(int nRow, int nCol);
};

int C2DA::GetIntEntryOrZero(int nRow, int nCol) {
    if (GetIntEntry(nRow, nCol, &nCol)) {
        return nCol;
    }
    return 0;
}
