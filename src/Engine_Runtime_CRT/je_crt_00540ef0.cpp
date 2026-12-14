// Function: je_crt_00540ef0
// Address:  0x00540ef0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:36:00.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540ef0
/*
 * Notes:
 * Per-platform or per-quality scalar selector, most likely a shader/precision level parked at offset +0x1734 of a very large renderer object. The tell is that the default constant is loaded before the jump table: the source initialises the local to the default and lets each case overwrite it, so the index is only a refinement and out-of-range values keep the default. The four case constants can be patched independently to change per-level behaviour, and the global enable is a single switch that freezes the value without touching the table. Note the early return leaves +0x1734 untouched, unlike the case bodies which always write.
 */

extern int g_on;
extern float g_def, g0, g1, g2, g3;
struct S { char pad[0x1734]; float v; void Set(int i); };
void S::Set(int i) {
    if (!g_on) return;
    float v = g_def;
    switch (i) { case 0: v = g0; break; case 1: v = g1; break; case 2: v = g2; break; case 3: v = g3; break; }
    this->v = v;
}
