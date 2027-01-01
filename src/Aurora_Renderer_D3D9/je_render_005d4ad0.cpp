// Function: je_render_005d4ad0
// Address:  0x005d4ad0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:58.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4ad0
/*
 * Notes:
 * Maps a small integer mode in the range 3 through 7 onto the address of a format or descriptor global, and returns a default global address for every other value. The compiler lowers the dense switch to a jump table after biasing the input by -3 and rejecting values above 4. Each case is a two-instruction stub that loads a relocated global address into EAX and returns. Callers use the returned pointer as a format record rather than as an integer code. Because the default path always returns a valid global, out-of-range modes do not crash here; they silently select the fallback descriptor. Mods that add a new mode must extend both the switch and the table, or the new mode will alias the default. The globals themselves are not written by this function; it only publishes their addresses.
 */

#include "je_common.h"

extern int g_fmt0, g_fmt1, g_fmt2, g_fmt3, g_fmt4, g_fmtDefault;
void* sub_005d4ad0(int nMode) {
    switch (nMode) {
    case 3: return &g_fmt0;
    case 4: return &g_fmt1;
    case 5: return &g_fmt2;
    case 6: return &g_fmt3;
    case 7: return &g_fmt4;
    default: return &g_fmtDefault;
    }
}
