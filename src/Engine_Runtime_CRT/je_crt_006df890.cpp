// Function: je_crt_006df890
// Address:  0x006df890 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:29:07.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df890
/*
 * Notes:
 * Screen-metrics updater: halves two signed int globals with arithmetic shifts and writes the results to a second pair of globals. The two-local form is what produces the load-load-shift-shift-store-store order; the sar (not shr) marks the sources as signed. No frame, no cookie, no branches.
 */

#include "je_common.h"

extern int g_width;
extern int g_height;
extern int g_halfWidth;
extern int g_halfHeight;

void HalveScreen()
{
    int w = g_width >> 1;
    int h = g_height >> 1;
    g_halfWidth = w;
    g_halfHeight = h;
}
