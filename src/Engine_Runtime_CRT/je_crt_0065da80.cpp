// Function: je_crt_0065da80
// Address:  0x0065da80 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:52:20.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065da80
/*
 * Notes:
 * Subsystem / Role:
 * IEEE 802.3 CRC-32 lookup table initializer (`BuildCrc32Table`) in `Engine_Runtime_CRT.cpp`. Populates the 256-entry static CRC-32 table (`g_anCrc32Table` at `0x007ee7f8`) during engine startup (called from initialization code) so subsequent file, archive, or resource integrity checks can compute CRC-32 checksums via byte-wise table lookup.
 * 
 * Parameters & Key Data:
 * - Takes no arguments (`void`) and returns `void` (`ret`).
 * - Global `g_anCrc32Table[256]` (`0x007ee7f8`): 1024-byte array of `unsigned int` storing the precomputed reflected CRC-32 remainders for each byte value `0..255`.
 * - Reflected polynomial constant: `0xedb88320` (standard Ethernet/ZIP/PNG CRC-32 polynomial).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `255` (`ecx`), seeding `nCrc = i` (`eax`).
 * 2. Runs an 8-iteration bit loop (`edx = 8` down to `0`): if the lowest bit (`al & 1`) is set, shifts right by 1 and XORs with `0xedb88320`; otherwise shifts right by 1.
 * 3. Writes the resulting 32-bit remainder to `g_anCrc32Table[i]`.
 * 
 * Edge Cases & Codegen Notes:
 * - Idempotent; calling multiple times overwrites `g_anCrc32Table` with identical values.
 * - Using a `do { ... } while (--nBits);` inner loop prevents MSVC 7.1 `/O2 /G7` from unrolling the 8-bit loop, emitting the exact `mov edx, 0x8`, 16-byte loop alignment (`lea esp, [esp+0x0]`), and `sub edx, 0x1; jne` / `add ecx, 0x1; cmp ecx, 0x100; jb` sequence.
 */

unsigned int g_anCrc32Table[256];

void BuildCrc32Table() {
    for (unsigned int i = 0; i < 256; ++i) {
        unsigned int nCrc = i;
        int nBits = 8;
        do {
            if (nCrc & 1) {
                nCrc = (nCrc >> 1) ^ 0xedb88320u;
            } else {
                nCrc >>= 1;
            }
        } while (--nBits);
        g_anCrc32Table[i] = nCrc;
    }
}
