// Function: je_anim_004fe7f0
// Address:  0x004fe7f0 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:31:56.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe7f0
/*
 * Notes:
 * Purpose: initializes/configures a skeleton's primary sub-object (m_first at offset 0) by copying a template block (one of gA/gB/gC) into its fields +0xac..+0xc4 via je_render_00617930, then finalizes with je_render_00617e00(f0,0,0,0). Inputs: this (Skeleton*), a0 (skip flag), a1 (template selector 0 = gA low-precision path), a2 (alternate template selector), a3 (final template selector). Output: void; mutates the object reachable through this->m_first. Invariants: if m_first is null the function is a no-op; arg0 nonzero skips the first helper entirely but still runs the finalizer; helper1 always receives f0 as destination and one of three global template arrays as source. Edge cases: a1==0 uses a distinct low-precision template (0.01f/0.4f, byte 0) instead of the 0.25f/0.4f templates; when a2==0 and a3==0 the gC template is used. Engine role: Animation_Skeleton.cpp; caller je_anim_004fb480. Modding: changing template arrays or thresholds affects skeleton initialization; ensure m_first allocation/lifetime before calling.
 */

struct Skeleton {
    int f0;
    void func(int, int, int, int);
};

extern "C" void je_render_00617930(int dest, int src, int p2, unsigned char p3, int p4, unsigned char p5);
extern "C" void je_render_00617e00(int a, int b, int c, int d);

static int gA[64];
static int gB[64];
static int gC[64];

void Skeleton::func(int a0, int a1, int a2, int a3) {
    if (f0 == 0) return;
    if (a0 != 0) goto skip;
    if (a1 == 0) {
        je_render_00617930(f0, (int)gA, 0x3c23d70a, 0, 0x3ecccccd, 1);
    } else {
        if (a2 != 0) {
            je_render_00617930(f0, (int)gA, 0x3e800000, 1, 0x3ecccccd, 1);
        } else if (a3 != 0) {
            je_render_00617930(f0, (int)gB, 0x3e800000, 1, 0x3ecccccd, 1);
        } else {
            je_render_00617930(f0, (int)gC, 0x3e800000, 1, 0x3ecccccd, 1);
        }
    }
skip:
    je_render_00617e00(f0, 0, 0, 0);
}
