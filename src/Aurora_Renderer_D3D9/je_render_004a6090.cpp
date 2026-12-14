// Function: je_render_004a6090
// Address:  0x004a6090 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:29:38.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a6090
/*
 * Notes:
 * Constructor of a small non-polymorphic cache object. The first action is a call on the partially constructed object, which is the classic base-initialisation or self-init step, and only afterwards are the two trailing dwords cleared. Because both fields are zeroed after the call, the helper must not rely on them. Modders who want to inject state into freshly created objects should hook after this constructor so the zeros do not overwrite their values.
 */

struct S { char pad[0x20]; int a; int b; void Helper(); S(); };
S::S() { Helper(); a = 0; b = 0; }
