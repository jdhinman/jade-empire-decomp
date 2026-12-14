// Function: je_crt_004353e0
// Address:  0x004353e0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:24.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004353e0
/*
 * Notes:
 * CVector3Int::Clear (11 bytes) is a __thiscall leaf method that zeroes three consecutive 32-bit fields (`+0x00`, `+0x04`, `+0x08`) of a 12-byte vector or triad structure.
 * 
 * Parameters and struct layout:
 * - `this` (`CVector3Int*` in `ecx`):
 *   - `+0x00`: `x` (4 bytes)
 *   - `+0x04`: `y` (4 bytes)
 *   - `+0x08`: `z` (4 bytes)
 * 
 * Algorithm and side effects:
 * - Zeroes `eax` via `xor eax, eax` and stores `eax` into `[ecx]`, `[ecx+0x4]`, and `[ecx+0x8]`, leaving all three components set to `0` (also equivalent to IEEE-754 `+0.0f` bit pattern for 3-float vectors).
 * 
 * Edge cases and codegen details:
 * - MSVC 7.1 `/O2` optimizes three consecutive 32-bit zero stores into a single `xor eax, eax` followed by three register-to-memory `mov` instructions (saving code size compared to three immediate-zero stores) and a 1-byte `ret`.
 */

struct CVector3Int {
    int x;
    int y;
    int z;

    void Clear();
};

void CVector3Int::Clear() {
    x = 0;
    y = 0;
    z = 0;
}
