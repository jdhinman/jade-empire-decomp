// Function: je_render_00627890
// Address:  0x00627890 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:12:29.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627890
/*
 * Notes:
 * je_render_00627890 (Aurora_Renderer_D3D9.cpp) is a __stdcall helper with signature (RenderObj* obj, int a, int b) and ret 0xc. It first calls je_render_00628490(obj, a, b), then conditionally updates renderer accumulation state: if obj->m_flag at +0x1dc is nonzero, obj->m_count at +0x1d8 increases by a (the second argument); otherwise m_count is reset to 0. Register mapping after prologue: esi=obj (first stack arg, loaded after push esi), edi=a (second arg, [esp+0x10] after two pushes), eax=b (third arg, [esp+0xc] at entry) forwarded unchanged as the callee's third parameter. RenderObj is padded to 0x1d8 followed by two 32-bit fields (m_count, m_flag). Compiler quirk: the automatic /G7 (Pentium 4) second pass emits cmp DWORD PTR [esi+0x1dc],0 followed by je to the reset block rather than mov+test; placing the nonzero-add branch first reproduces the exact target branch layout and instruction order (mov eax; push esi/edi; call; cmp; je; add; pop; ret; else pop; mov 0; pop; ret).
 */

#include "je_common.h"

struct RenderObj {
    char _pad[0x1d8];
    int m_count;   // +0x1d8
    int m_flag;    // +0x1dc
};

extern void __stdcall je_render_00628490(RenderObj* obj, int a, int b);

void __stdcall je_render_00627890(RenderObj* obj, int a, int b) {
    je_render_00628490(obj, a, b);
    if (obj->m_flag != 0) {
        obj->m_count += a;
    } else {
        obj->m_count = 0;
    }
}
