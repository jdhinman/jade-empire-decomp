// Function: je_render_0060cbe0
// Address:  0x0060cbe0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:35:39.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060cbe0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp (__thiscall, 4 stack args, ret 0x10): iterates over a contiguous array of 16-byte RenderBatchItem elements on the owning render list object. Struct layout: offset +0x40 holds RenderBatchItem* items (stride 0x10 bytes) and offset +0x44 holds signed int32_t count. For each element, it invokes je_render_006090a0(ctx, this, alpha, param3, param4) with ecx = &items[i]. If the 32-bit global flag g_renderFlag is non-zero, it runs a secondary pass via je_render_0060c870(ctx, this, adjustedAlpha, param3), passing (1.0f - alpha) when alpha < 1.0f and alpha otherwise. Codegen rationale (MSVC 13.10.3077 /O2): esi=this, edi=i*16, ebx=param3, and ebp=ctx exhaust callee-saved registers, spilling loop index i to a 4-byte stack slot (push ecx) while shrink-wrapping push ebx/ebp inside the count > 0 guard. Writing two separate calls inside if/else is required so the compiler head-hoists push ebx into the x87 fcomp/fnstsw/test ah,0x5/jp sequence and tail-merges the shared call epilogue instead of spilling a ternary temporary, keeping the loop within short-jle range and preserving the 6-byte lea ebx,[ebx+0x0] loop alignment. Edge cases: count <= 0 returns early without touching ebx/ebp; NaN alpha takes the jp branch unchanged; items and count are reloaded every iteration to remain safe if callees mutate the container.
 */

#include "je_common.h"

struct RenderList;

struct RenderBatchItem {
    uint32_t data[4];
    void je_render_006090a0(void* ctx, RenderList* owner, float alpha, void* param3, void* param4);
    void je_render_0060c870(void* ctx, RenderList* owner, float alpha, void* param3);
};

extern int g_renderFlag;

struct RenderList {
    uint8_t pad_00[0x40];
    RenderBatchItem* items;
    int32_t count;

    void sub_0060cbe0(void* ctx, float alpha, void* param3, void* param4);
};

void RenderList::sub_0060cbe0(void* ctx, float alpha, void* param3, void* param4) {
    for (int32_t i = 0; i < count; ++i) {
        items[i].je_render_006090a0(ctx, this, alpha, param3, param4);
        if (g_renderFlag != 0) {
            if (alpha < 1.0f) {
                items[i].je_render_0060c870(ctx, this, 1.0f - alpha, param3);
            } else {
                items[i].je_render_0060c870(ctx, this, alpha, param3);
            }
        }
    }
}
