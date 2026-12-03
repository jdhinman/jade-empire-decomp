// Function: je_render_005d50d0
// Address:  0x005d50d0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:51.754Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d50d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper (VA 0x005D50D0, 78 bytes, 27 instructions, plain ret) taking one 32-bit argument (item/handle in [esp+0xc]). It first forwards the argument to __cdecl callee je_render_00599680 (with MSVC /O2 deferring add esp, 0x4 across the subsequent index arithmetic), then selects the active 12-byte dynamic array entry g_arrays[g_arrayIdx] (indexed by 3*idx*4 via lea esi,[eax+eax*2] and esi*4). Struct offsets: +0x00 data (uint32_t*), +0x04 size (int32_t), +0x08 capacity (int32_t). Edge cases: if size == capacity, it branches on capacity == 0 to choose an initial capacity of 8 or otherwise doubles capacity (capacity * 2) and calls __thiscall je_render_0059a2d0 (this in ecx) to grow storage, then writes item to data[size] and increments size by 1.
 */

#include "je_common.h"

extern "C" void helper_00599680(uint32_t item);

struct DynArray {
    uint32_t* data;
    int32_t size;
    int32_t capacity;

    void Grow(int32_t newCap);
};

extern int32_t g_arrayIdx;
extern DynArray g_arrays[];

void sub_005d50d0(uint32_t item) {
    helper_00599680(item);
    DynArray* arr = &g_arrays[g_arrayIdx];
    if (arr->size == arr->capacity) {
        int32_t newCap = arr->capacity ? (arr->capacity * 2) : 8;
        arr->Grow(newCap);
    }
    arr->data[arr->size++] = item;
}
