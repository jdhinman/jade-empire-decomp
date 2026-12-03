// Function: je_render_0059b790
// Address:  0x0059b790 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:03.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b790
/*
 * Notes:
 * Purpose: Inserts a render item pointer (RenderNode*) into a global sorted array (g_renderList) in Aurora_Renderer_D3D9.cpp ordered by ascending 16-bit unsigned sortKey, maintaining stable insertion order for duplicate keys by advancing past consecutive entries with the same sortKey before inserting via je_render_00617d90.
 * 
 * Struct offsets & layout:
 * - RenderNode+0xa2: uint16_t sortKey (loaded via movzx into 32-bit int32_t for signed comparisons).
 * - RenderNodeArray (g_renderList, Aurora CExoArrayList<RenderNode*> layout): +0x00 RenderNode** data, +0x04 int32_t count, +0x08 int32_t capacity.
 * 
 * ABI & codegen rationale:
 * - sub_0059b790 is a __cdecl free/static function (arg0 item at [esp+0x4], caller cleans stack). It invokes RenderNodeArray::Insert(RenderNode* const& item, int32_t index) (je_render_00617d90) via __thiscall (this=&g_renderList in ecx, callee cleans 8 bytes, passing &item with lea eax, [esp+0x10]).
 * - Widening sortKey into int32_t locals emits movzx edi/edx and signed jge rather than 16-bit di/dx with unsigned jae.
 * - Structuring the routine with a single post-loop Insert(item, low) call and breaking out after the duplicate-skip loop allows MSVC .NET 2003 (/O2 /G7) to shrink-wrap push/pop ebx around the high >= 0 search path, emit P4-tuned add esi, -1 and add ecx, 1, and duplicate the tail call/epilogue identically. Writing while (high >= low) matches cmp esi, ecx; jge exactly.
 * 
 * Edge cases:
 * - Empty list (count == 0): high = -1 triggers js directly to the tail Insert(item, 0) without touching data or saving ebx.
 * - Duplicate keys: once key == midKey is found, low advances while low <= high && data[low]->sortKey == key. Because high is only reduced when key < midKey, high safely bounds all remaining equal keys without out-of-bounds reads, preserving FIFO ordering among equal sort keys. Caller je_render_0059b930 relies on this sorted order for D3D9 draw/render batching.
 */

#include "je_common.h"

struct RenderNode {
    uint8_t pad_00[0xa2];
    uint16_t sortKey;
};

struct RenderNodeArray {
    RenderNode** data;
    int32_t count;
    int32_t capacity;

    void Insert(RenderNode* const& item, int32_t index);
};

extern RenderNodeArray g_renderList;

void __cdecl sub_0059b790(RenderNode* item) {
    int32_t low = 0;
    int32_t high = g_renderList.count - 1;
    int32_t key = item->sortKey;

    while (high >= low) {
        int32_t mid = (low + high) / 2;
        int32_t midKey = g_renderList.data[mid]->sortKey;
        if (key == midKey) {
            low = mid;
            while (low <= high && g_renderList.data[low]->sortKey == key) {
                low++;
            }
            break;
        }
        if (key < midKey) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    g_renderList.Insert(item, low);
}
