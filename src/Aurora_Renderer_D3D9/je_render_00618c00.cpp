// Function: je_render_00618c00
// Address:  0x00618c00 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:19.602Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00618c00
/*
 * Notes:
 * Purpose: Renderer pass/mode selector in Aurora_Renderer_D3D9.cpp (called from je_render_00628510) that maps a surface/material object (pSurface, [esp+4]) and a requested mode integer (nMode, [esp+8]) to an integer tier (0, 1, or 2). Struct & helper offsets/callees: invokes three __thiscall member predicates on pSurface with no stack arguments: je_render_0059d150 (32-bit return tested via test eax,eax), je_render_0059d0e0 (32-bit return tested via test eax,eax), and je_render_0059de60 (8-bit bool return tested via test al,al), plus an external 1-byte global flag (cmp BYTE PTR ds:<addr>, 0). ABI/codegen rationale: __cdecl preserves callee-saved esi/edi; MSVC /O2 hoists loading nMode into esi between test eax,eax and je after the first call. Edge cases: returns 2 only when HasModeA(), g_bRenderFlag, and nMode in {0,1} all hold; returns 1 when (HasModeB() && nMode==0) or (HasModeC() && nMode==2); otherwise returns 0 for null/disabled predicates or unsupported modes.
 */

#include "je_common.h"

struct CAuroraSurface {
    int HasModeA();
    int HasModeB();
    bool HasModeC();
};

extern bool g_bRenderFlag;

int __cdecl sub_00618c00(CAuroraSurface* pSurface, int nMode) {
    if (pSurface->HasModeA() && g_bRenderFlag && (nMode == 0 || nMode == 1)) {
        return 2;
    }
    if ((pSurface->HasModeB() && nMode == 0) || (pSurface->HasModeC() && nMode == 2)) {
        return 1;
    }
    return 0;
}
