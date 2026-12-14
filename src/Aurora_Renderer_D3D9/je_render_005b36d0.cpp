// Function: je_render_005b36d0
// Address:  0x005b36d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:27:26.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b36d0
/*
 * Notes:
 * Null-guarded forwarding thunk used throughout the renderer. It checks a cached sub-object pointer at +0x28 and, when present, jumps straight into the sub-object's method with the pointer already in ECX. Because it tail-jumps there is no frame and no cleanup: the callee returns directly to the original caller, and the trailing ret only serves the null case. This is the standard 'optional collaborator' pattern, so the pointer at +0x28 is the field to watch when a subsystem mysteriously stops being updated.
 */

struct M { void Method(); };
struct T { char pad[0x28]; M* m; };
void Run(T* p) { if (p->m) p->m->Method(); }
