// Function: je_render_005b8ae0
// Address:  0x005b8ae0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:20:57.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8ae0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl removal helper (VA 0x005B8AE0, 131 bytes, 0 callee-popped args) operating on a global 12-byte BioWare CExoArrayList<void*>-style container (`element` pointer at +0x00, signed `num` count at +0x04, signed `array_size` capacity at +0x08). It takes one 32-bit pointer argument `item` (`[esp+0x8]` after shrink-wrapped `push esi`) and immediately returns via early `jle` when `num <= 0` without saving `esi`. Otherwise it scans `element[0..num-1]` linearly for the first entry equal to `item`. Because MSVC 2003 proves `idx == -1` on normal loop exhaustion, the miss path threads straight to `pop esi; ret`, while the hit path retains `test eax, eax; jl` for the loop induction variable. On a match, `num` is decremented and trailing entries `element[idx+1..num]` are shifted left by one slot; the loop reloads `num` and `element` each iteration because stores through `element` may alias static globals under MSVC 2003. When `num` drops to zero, both `num` and `array_size` are zeroed using the zeroed `ecx` register, `element` is freed through `delete[]` (`je_crt_006b2306`) if non-null, and `element` is unconditionally cleared to null. Edge cases: empty lists are a no-op, absent items leave state unchanged, duplicates only remove the first matching slot, and removing the last element releases backing storage.
 */

#include "je_common.h"

struct RendererArrayList {
    void **element;
    int32_t num;
    int32_t array_size;
};

extern RendererArrayList g_rendererList;

void sub_005b8ae0(void *item) {
    int32_t idx = -1;
    for (int32_t i = 0; i < g_rendererList.num; ++i) {
        if (g_rendererList.element[i] == item) {
            idx = i;
            break;
        }
    }
    if (idx >= 0) {
        g_rendererList.num--;
        for (int32_t i = idx; i < g_rendererList.num; ++i) {
            g_rendererList.element[i] = g_rendererList.element[i + 1];
        }
        if (g_rendererList.num == 0) {
            g_rendererList.num = 0;
            g_rendererList.array_size = 0;
            if (g_rendererList.element != 0) {
                delete[] g_rendererList.element;
            }
            g_rendererList.element = 0;
        }
    }
}
