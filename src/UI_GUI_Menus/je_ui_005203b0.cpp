// Function: je_ui_005203b0
// Address:  0x005203b0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:48:08.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005203b0
/*
 * Notes:
 * UI_GUI_Menus.cpp cdecl helper called by je_crt_0051e090 with one float delta and no callee-cleaned stack. It advances the global fade/timer state at 0x75b638, resets it to 0.75 when non-positive, and flips the byte flag at 0x76cb4c. The flag selects interpolation endpoints: 1.0 to 0.2 when set, 0.2 to 1.0 when clear; the result is written to 0x75b634. The x87 body computes end + (start-end)*(0.75-current)*1.333333 and pops all temporary FPU registers before ret, so callers see no residual x87 stack state. Float operands at 0x6e1848 (0), 0x6e1910 (1), 0x6e2f34 (0.2), 0x6e32e4 (0.75), and 0x6f71bc (1.333333) are represented by external float declarations, preserving the original m32fp instruction forms without hardcoded addresses.
 */

extern float g_output;
extern float g_current;
extern bool g_flag;
extern float g_zero;
extern float g_one;
extern float g_fifth;
extern float g_three_quarter;
extern float g_scale;

void je_ui_005203b0(float delta) {
    g_current = g_current - delta;
    if (g_current <= g_zero) {
        g_current = 0.75f;
        g_flag = (g_flag == 0);
    }

    float start;
    float end;
    if (g_flag) {
        start = g_one;
        end = g_fifth;
    } else {
        start = g_fifth;
        end = g_one;
    }
    g_output = end + (start - end) * ((g_three_quarter - g_current) * g_scale);
}
