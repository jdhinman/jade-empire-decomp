// Function: je_render_00594610
// Address:  0x00594610 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:58:23.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594610
/*
 * Notes:
 * Renderer helper: RenderLookup::Lookup(int col) searches a global table of 0x154-byte rows for an entry matching this object's key at +0x1d0 using ExtCmp (cdecl, 2 args). Loop keeps key pointer in EBX, row pointer in ESI, row index in EDI — all callee-saved, no stack frame (frameless, /Oy). Stride 0x154 = 85 ints (340 bytes): on match it returns G_MAT[index*85+col] (row-major matrix, codegen computes idx*17 then idx*85 via shl/add/lea for Pentium 4 /G7 tuning); on exhaust it returns G_DEF[col]. Single stack arg => __thiscall ret 0x4. Modding use: key at +0x1d0 is likely a material/texture identifier; tables control per-row parameter sets indexed by column. To retarget, replace G_TBL/G_MAT/G_DEF with your arrays keeping 0x154 stride and 85-column layout; helper can be strcmp-like.
 */

#include "je_common.h"
struct Row340 { char d[0x154]; };
extern Row340 G_TBL[8];
extern int G_DEF[];
extern int G_MAT[];
extern "C" int ExtCmp(const void* a, const void* b);
struct RenderLookup { char _p[0x1d0]; char key[32]; int Lookup(int col); };
int RenderLookup::Lookup(int col) {
    int i = 0;
    char* k = key;
    Row340* p = G_TBL;
    for (; (int)p < (int)(G_TBL + 8); ++p, ++i) {
        if (ExtCmp(k, p) == 0)
            return G_MAT[i * 85 + col];
    }
    return G_DEF[col];
}
