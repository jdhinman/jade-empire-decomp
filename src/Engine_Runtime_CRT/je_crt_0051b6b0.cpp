// Function: je_crt_0051b6b0
// Address:  0x0051b6b0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:02:06.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b6b0
/*
 * Notes:
 * Subsystem: 2D GUI Rectangle Intersection Utility (`IntersectRects`, Engine_Runtime_CRT.cpp).
 * Role: Computes the axis-aligned bounding-box intersection of two `(x, y, w, h)` integer screen rectangles `a` and `b`, returning the clipped `CExoRect` by value (with potentially non-positive width or height if the inputs are disjoint).
 * 
 * Parameters & Struct Layout (`__cdecl`, hidden sret):
 * - Hidden sret pointer (`CExoRect*`, `[esp+0x4]`): destination 16-byte rectangle returned in `eax`.
 * - `a` (`const CExoRect&`, `[esp+0x8]`): first input rectangle (`+0x00` = `x`, `+0x04` = `y`, `+0x08` = `w`, `+0x0c` = `h`).
 * - `b` (`const CExoRect&`, `[esp+0xc]`): second input rectangle.
 * 
 * Algorithm & Codegen Details:
 * Computes `result.x = max(a.x, b.x)` and `result.y = max(a.y, b.y)`, storing both into a 16-byte local frame (`sub esp, 0x10`). Computes `right = min(a.x + a.w, b.x + b.w)` (shrink-wrapping `push ebp` around the width additions to hold `a.w` and `b.w`), derives `result.w = right - result.x`, computes `bottom = min(a.y + a.h, b.y + b.h)` and `result.h = bottom - result.y`, copies the four dwords to the caller's hidden return slot, and returns the sret pointer in `eax`. Modders implementing custom HUD scissor regions or widescreen UI clipping can reuse this exact `(x, y, w, h)` convention.
 */

struct CExoRect {
    int x;
    int y;
    int w;
    int h;
};

CExoRect __cdecl IntersectRects(const CExoRect& a, const CExoRect& b) {
    CExoRect result;
    result.x = (a.x > b.x) ? a.x : b.x;
    result.y = (a.y > b.y) ? a.y : b.y;
    result.w = ((a.x + a.w < b.x + b.w) ? (a.x + a.w) : (b.x + b.w)) - result.x;
    result.h = ((a.y + a.h < b.y + b.h) ? (a.y + a.h) : (b.y + b.h)) - result.y;
    return result;
}
