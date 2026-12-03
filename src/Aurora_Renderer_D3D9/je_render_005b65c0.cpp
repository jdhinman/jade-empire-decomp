// Function: je_render_005b65c0
// Address:  0x005b65c0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:33:53.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b65c0
/*
 * Notes:
 * Aurora renderer tiny Clear in Aurora_Renderer_D3D9.cpp: zeroes a 40-byte render entry (int m_a at +0, byte m_b at +4, int m_c at +0x24) and returns this for chaining. Layout: +0 m_a (dword, e.g. id/state), +4 m_b (byte flag, e.g. active/visible), 31 bytes pad to +36, +0x24 m_c (dword, e.g. ref or index). Behavior: m_a=0, m_c=0, m_b=0 in that order (compiler emits mov [eax],ecx then mov [eax+0x24],ecx then mov [eax+4],cl), returns this in eax (hence mov eax,ecx prologue to preserve this while ecx holds zero). No calls, no globals, frameless, 13 bytes. Edge: safe to call repeatedly (idempotent); chaining (p->Clear()->...) works since it returns this. Modding use: reset pooled renderer slots before reuse; zeroing +0/+0x24 clears ids while +4 clears flag, avoiding stale state leaks across frames.
 */

struct R { int m_a; unsigned char m_b; char _p[31]; int m_c; R* Clear(); };
R* R::Clear() { m_a = 0; m_c = 0; m_b = 0; return this; }
