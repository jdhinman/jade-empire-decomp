// Function: je_crt_00478430
// Address:  0x00478430 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:45:47.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478430
/*
 * Notes:
 * CObjectBounds::ResetBounds (0x00478430, 20 B) clears four consecutive 32-bit fields on an engine object and returns `1` to indicate success.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime object reset/initialization routines. Zeroes a 16-byte contiguous state block (`+0x28` through `+0x34`) on `this` and unconditionally returns `1`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to the owning object.
 * - `this + 0x28`..`this + 0x34` (`m_nField28`..`m_nField34`): four 32-bit fields reset to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `eax` (`xor eax, eax`) and writes `0` to `[ecx + 0x28]`, `[ecx + 0x2c]`, `[ecx + 0x30]`, and `[ecx + 0x34]`.
 * 2. Loads `1` into `eax` and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` reuses a zeroed `eax` across all four stores before setting `mov eax, 1; ret` (7 instructions, 20 bytes total, zero stack usage).
 */

class CObjectBounds {
public:
    unsigned char m_pad00[0x28];
    int m_nField28;
    int m_nField2c;
    int m_nField30;
    int m_nField34;

    int ResetBounds();
};

int CObjectBounds::ResetBounds() {
    m_nField28 = 0;
    m_nField2c = 0;
    m_nField30 = 0;
    m_nField34 = 0;
    return 1;
}
