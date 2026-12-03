// Function: je_render_005e5790
// Address:  0x005e5790 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:06.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5790
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005E5790, 78 bytes, ret 0x8) on the renderer object (passed in ECX, preserved in EBX). Takes two 32-bit stack arguments: an event/bucket index `idx` (`[esp+0x4]`) and an unused second parameter (`[esp+0x8]`, popped by `ret 0x8`). It binds a local reference `arr` to `g_aListeners[idx]` in a global array of 12-byte CExoArrayList-style structs (`data` pointer array at +0x00, signed `int32_t count` at +0x04, `capacity` at +0x08), computed via `lea edi,[eax+eax*2]; lea edi,[edi*4+<addr>]`. If the 1-byte global flag `g_bLogEnabled` is non-zero, it calls `__cdecl` logger `je_render_00596ce0(g_szFormat, idx, arr.count)` (`add esp, 0xc`). It then loops `i = 0` while `i < arr.count` (signed `jle`/`jl` check; empty or negative counts skip the loop) and invokes virtual method slot 4 (`[vtable+0x10]`) on each `arr.data[i]` pointer, passing `this` as the sole argument. Binding `ListenerArray &arr = g_aListeners[idx]` early forces MSVC 7.1 `/O2` to hoist the `idx * 12` address calculation into `edi` before the conditional log branch, matching all 30 target instructions identically.
 */

#include "je_common.h"

struct Listener {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void OnEvent(void *sender);
};

struct ListenerArray {
    Listener **data;
    int32_t count;
    int32_t capacity;
};

extern bool g_bLogEnabled;
extern const char g_szFormat[];
extern ListenerArray g_aListeners[];
extern void __cdecl je_render_00596ce0(const char *fmt, int32_t arg1, int32_t count);

struct AuroraRenderer {
    void sub_005e5790(int32_t idx, int32_t unused);
};

void AuroraRenderer::sub_005e5790(int32_t idx, int32_t unused) {
    ListenerArray &arr = g_aListeners[idx];
    if (g_bLogEnabled) {
        je_render_00596ce0(g_szFormat, idx, arr.count);
    }
    for (int32_t i = 0; i < arr.count; ++i) {
        arr.data[i]->OnEvent(this);
    }
}
