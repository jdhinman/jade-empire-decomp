// Function: je_render_004031e0
// Address:  0x004031e0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:29.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004031e0
/*
 * Notes:
 * Returns the render-state dword at +0x94 of the renderer object (one of a contiguous family of single-field getters at +0x90/+0x94/+0x98/+0x9c/+0xa8 covering the surface/presentation config block). Each getter maps one field; together they outline the layout. Values are cached engine state — read-only here; writers live in present/resize paths.
 */

#include "je_common.h"

struct RenderState_4031e0 {
    uint8_t pad00[0x94];
    uint32_t field;
    uint32_t sub_4031e0();
};

uint32_t RenderState_4031e0::sub_4031e0()
{
    return field;
}
