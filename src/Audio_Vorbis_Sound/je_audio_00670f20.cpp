// Function: je_audio_00670f20
// Address:  0x00670f20 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:10.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00670f20
/*
 * Notes:
 * SetAudioFlagBits (0x00670f20, 21 bytes) clears the global audio flag bitmask at 0x00888378 when passed 0, or bitwise-ORs non-zero flag bits into the mask.
 * 
 * Parameters & Key Globals:
 * - nFlags (unsigned int): Flag bitmask to apply (0 resets all flags; non-zero ORs bits in).
 * - g_nAudioFlagMask (0x00888378): Global 32-bit audio subsystem state/debug flag mask.
 * 
 * Algorithm & Side Effects:
 * 1. Tests nFlags against 0.
 * 2. If zero, writes 0 directly to g_nAudioFlagMask and returns.
 * 3. Otherwise performs g_nAudioFlagMask |= nFlags and returns.
 * 
 * Compiler & Codegen Notes:
 * - 7-instruction leaf __cdecl function with zero stack frame and two separate ret instructions.
 */

#include "je_common.h"

extern unsigned int g_nAudioFlagMask;

void __cdecl SetAudioFlagBits(unsigned int nFlags) {
    if (nFlags == 0) {
        g_nAudioFlagMask = 0;
    } else {
        g_nAudioFlagMask |= nFlags;
    }
}
