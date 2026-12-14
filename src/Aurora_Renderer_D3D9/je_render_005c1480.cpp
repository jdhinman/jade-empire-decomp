// Function: je_render_005c1480
// Address:  0x005c1480 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:33:52.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1480
/*
 * Notes:
 * Branch-free polar-angle helper for a two-float vector. The negative sign on the first component flips the usual orientation, so the result is the angle measured in the opposite winding direction from a textbook atan2(y, x); that is deliberate and matches the renderer's screen-space convention where the vertical axis grows downward. Because the whole body is x87 work with no frame and no memory writes, it is safe to call per vertex or per light. The single global constant converts radians to whatever unit the caller expects, typically degrees, so patching that float rescales every consumer at once.
 */

#include <math.h>
extern float K;
struct V2 { float a, b; };
float Angle(const V2* v) { return atan2(-v->a, v->b) * K; }
