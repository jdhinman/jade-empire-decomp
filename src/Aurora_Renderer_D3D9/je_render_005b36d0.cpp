// Function: je_render_005b36d0
// Address:  0x005b36d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:26.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b36d0
/*
 * Notes:
 * Null-guarded forwarding thunk used all over the renderer: it checks a cached sub-object pointer at +0x28 and, when present, jumps straight into the sub-object's method. Because it tail-jumps there is no frame and no cleanup; the callee returns directly to the original caller.
 */

struct M { void Method(); };
struct T { char pad[0x28]; M* m; };
void Run(T* p) { if (p->m) p->m->Method(); }
