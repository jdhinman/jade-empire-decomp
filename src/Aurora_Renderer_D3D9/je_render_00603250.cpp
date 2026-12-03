// Function: je_render_00603250
// Address:  0x00603250 (541 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:10.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603250
/*
 * Notes:
 * Purpose: Performs a hierarchical, case-insensitive lookup of a named renderer entry (such as a shader or material technique) within a linked hierarchy of D3D9 Aurora renderer groups (`Aurora_Renderer_D3D9.cpp`). For a given `ShaderGroup*`, it first scans `items[0..count-1]` comparing each item's inline name string against `name` using `_stricmp` (`je_crt_006b56cc`). If no match is found, `group->parent` is non-null, and `searchParent` is true, it recurses upward into `group->parent` with `searchParent = true`. If neither the current group nor any ancestor yields a match, it falls back in post-order (unwinding back down the parent chain) to searching each visited group's `items` array for a fallback entry named `"default"` (initialized into a local 8-byte stack buffer), returning `NULL` if no entry or fallback exists.
 * 
 * Struct Offsets:
 * - `ShaderGroup+0x58`: `ShaderItem** items` (array of entry pointers)
 * - `ShaderGroup+0x5C`: `int count` (signed entry count; loops skip when `<= 0`)
 * - `ShaderGroup+0x64`: `ShaderGroup* parent` (optional parent group pointer in hierarchy)
 * - `ShaderItem+0x08`: `char name[]` (null-terminated inline entry name passed to `_stricmp`)
 * 
 * ABI & Codegen Rationale: Although the function uses plain `ret` with no callee stack cleanup, it is a 3-argument `__cdecl` function (`group` at `[ebp+0x8]`, `name` at `[ebp+0xC]`, `bool searchParent` at `[ebp+0x10]`), confirmed by its own recursive call at L71-L76 (`push 1; push name; push parent; call sub_00603250; add esp, 0xC`). In the original binary, the recursive call was expanded inline two levels deep before emitting the direct recursive call at depth 3; because MSVC .NET 2003 disables recursive self-inlining by default (`inline_recursion(off)`), a bounded `template <int Depth>` `__forceinline` helper (`Depth = 3 -> 2 -> 1 -> 0`) reproduces the identical 2-level inline expansion, redundant post-call null checks across unwind boundaries, three separate 8-byte stack buffers (`[esp+0x1C]`, `[esp+0x14]`, `[esp+0x0C]`), and `/GS` security cookie (`[esp+0x24]`, checked via `je_crt_006b2a40`) with automatic 8-byte stack realignment (`and esp, 0xFFFFFFF8; sub esp, 0x1C`).
 * 
 * Edge Cases: When `count <= 0`, both the primary and fallback loops are skipped immediately (`jle`). When `searchParent` is `false` or `group->parent` is `NULL`, parent traversal is bypassed and only the local fallback search runs. Note that because fallback happens on unwind, an ancestor's `"default"` entry takes precedence over a child group's `"default"` entry when `searchParent` is true; modders overriding renderer techniques should provide either the exact named entry on the child group or be aware of inherited parent fallback entries.
 */

#include "je_common.h"
#include <string.h>

struct ShaderItem {
    uint32_t pad0;
    uint32_t pad1;
    char name[1];
};

struct ShaderGroup {
    uint8_t pad0[0x58];
    ShaderItem** items;
    int count;
    uint32_t pad2;
    ShaderGroup* parent;
};

ShaderItem* __cdecl sub_00603250(ShaderGroup* group, const char* name, bool searchParent);

template <int Depth>
static __forceinline ShaderItem* FindShaderImpl(ShaderGroup* group, const char* name, bool searchParent) {
    for (int i = 0; i < group->count; ++i) {
        if (_stricmp(group->items[i]->name, name) == 0) {
            return group->items[i];
        }
    }
    if (group->parent != 0 && searchParent) {
        ShaderItem* found = FindShaderImpl<Depth - 1>(group->parent, name, true);
        if (found != 0) {
            return found;
        }
    }
    char defaultName[8] = "default";
    for (int i = 0; i < group->count; ++i) {
        if (_stricmp(group->items[i]->name, defaultName) == 0) {
            return group->items[i];
        }
    }
    return 0;
}

template <>
static __forceinline ShaderItem* FindShaderImpl<0>(ShaderGroup* group, const char* name, bool searchParent) {
    return sub_00603250(group, name, searchParent);
}

ShaderItem* __cdecl sub_00603250(ShaderGroup* group, const char* name, bool searchParent) {
    return FindShaderImpl<3>(group, name, searchParent);
}
