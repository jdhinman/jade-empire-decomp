// Function: je_render_005eb2c0
// Address:  0x005eb2c0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:11:54.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb2c0
/*
 * Notes:
 * Aurora renderer helper sub_005eb2c0 (cdecl, 1 stack arg OutEB*, uses x87): resolves a Mid object via cached global g_A else Helper(aaa) else Helper(bbb) (cdecl, 1 arg, likely asset/name lookup returning Mid*). On success reads Inner at Mid+0x444, copies Inner+0x844 to Out.x (mov, float bits), Inner+0x848 to Out.y (fld/fstp), Out.z=0.0. On total miss writes -1.0f to all three Out fields. Callers in ai/anim/game paths. Modding: cache g_A to skip lookups; names aaa/bbb stand in for original string globals (push <addr> wildcard); Inner layout 0x844/0x848 and Mid+0x444 are the patch points; Out is 3 floats. Compiler quirks: explicit float temps force the mixed mov/fld use block; goto-into-if shares the use block while preserving if(m) fall-through use with je def ordering.
 */

#include "je_common.h"
struct InnerEB { char _p[0x844]; float fx; float fy; };
struct MidEB { char _m[0x444]; InnerEB* p; };
struct OutEB { float x; float y; float z; };
extern MidEB* g_A_eb2c0;
extern MidEB* HelperEB(const char* n);
extern "C" void sub_005eb2c0(OutEB* out) {
 MidEB* m = g_A_eb2c0;
 if (m) goto use_label;
 m = HelperEB("aaa");
 if (m) goto use_label;
 m = HelperEB("bbb");
 if (m) {
use_label:
  InnerEB* q = m->p; float fx = q->fx; float fy = q->fy; out->x = fx; out->y = fy; out->z = 0.0f; return;
 } else {
  out->x = -1.0f; out->y = -1.0f; out->z = -1.0f; return;
 }
}
