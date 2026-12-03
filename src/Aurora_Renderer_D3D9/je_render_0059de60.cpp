// Function: je_render_0059de60
// Address:  0x0059de60 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:18.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de60
/*
 * Notes:
 * Reads bit 0 of the renderer object flag byte at +0x74 as a 0/1 byte (feature toggle: present-pending/fullscreen style). VC7.1 codegen note for contributors: declare the byte as 1-bit bitfield (uint8_t b0:1; uint8_t rest:7;) at offset 0x74 — raw[0x74]&1, volatile variants, and bool casts all cap at 66.7% with a 32-bit AND. Hook to observe the toggle without consuming the write path.
 */

#include "je_common.h"

struct FlagByte { uint8_t b0 : 1; uint8_t rest : 7; };
struct RenderFlagsObj {
    uint8_t raw[0x74];
    FlagByte flags;
    uint8_t sub_0059de60();
};

uint8_t RenderFlagsObj::sub_0059de60()
{
    return flags.b0;
}
