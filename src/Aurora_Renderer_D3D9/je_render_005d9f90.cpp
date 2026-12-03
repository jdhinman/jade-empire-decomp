// Function: je_render_005d9f90
// Address:  0x005d9f90 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:05.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9f90
/*
 * Notes:
 * Purpose: Constructor (`__thiscall`, returning `this` in `eax`, cleaning 8 bytes of stack arguments via `ret 0x8`) for a D3D9 renderer object in `Aurora_Renderer_D3D9.cpp`. It initializes the object's fixed 16-byte name/ResRef buffer, resets state fields, assigns its registration index from a global dynamic pointer array (`CExoArrayList`-style container), and appends `this` to that global list.
 * 
 * Struct layout (`RenderObj`, size >= 0x24):
 * - `+0x00`: `int32_t index` - set to `g_renderObjList.count` prior to insertion, serving as the object's handle/slot index in the global registry.
 * - `+0x04`: `int32_t pad04` - untouched by this function.
 * - `+0x08..+0x17`: `char name[16]` - fixed 16-byte resource name/ResRef buffer.
 * - `+0x18`: `int32_t field18` - zero-initialized.
 * - `+0x1c`: `int32_t nameId` - stores the resource/name table ID (`-1` when unnamed).
 * - `+0x20`: `int32_t field20` - zero-initialized.
 * 
 * Global registry (`RenderObjList`):
 * - `+0x00`: `RenderObj** data` - heap-allocated array of registered object pointers.
 * - `+0x04`: `int32_t count` - current number of registered objects.
 * - `+0x08`: `int32_t capacity` - allocated capacity; grows to `8` when empty or doubles (`capacity * 2`) via `je_render_00648350` (`__thiscall`, 1 arg) when `count == capacity`.
 * 
 * ABI & Codegen Rationale:
 * - The second stack parameter is unused by the body yet cleaned by `ret 0x8`, typical of a constructor parameter unused in release builds (e.g., debug/allocator/type tag).
 * - Under MSVC .NET 2003 `/O2 /Oi`, `memset(name, 0, 16)` inlines to `xor eax, eax; lea ecx, [esi+0x8]` followed by four dword stores (`+0x0`..`+0xc`).
 * - When `id != -1`, `je_render_005d5000(name, g_nameTable.je_render_00647b30(id), 16)` pushes `0x10`, evaluates the `__thiscall` lookup `je_render_00647b30(id)` (which cleans its 1 stack arg), pushes the returned pointer and `&name`, calls the `__cdecl` copy helper `je_render_005d5000`, and cleans all 12 bytes with `add esp, 0xc`.
 * - Assigning `index = g_renderObjList.count` before the inlined `Add(this)` causes MSVC to reload `g_renderObjList` members afterwards due to conservative pointer-to-global aliasing, matching the exact memory loads and `add ds:<addr>, 1` increment.
 * 
 * Edge Cases:
 * - `id == -1` (`0xffffffff`) bypasses the global name table lookup and zero-fills all 16 bytes at `+0x08`.
 * - Initial insertion into an empty registry (`capacity == 0`) requests an initial capacity of 8 entries rather than 0, preventing a degenerate `0 * 2` allocation.
 * - Modders hooking object creation or expanding the registry should keep `index` synchronized with the global list slot and preserve the 16-byte fixed-width copy contract of `je_render_005d5000`.
 */

#include "je_common.h"
#include <string.h>

struct NameTable {
    const char* je_render_00647b30(int32_t id);
};
extern NameTable g_nameTable;

extern "C" void* __cdecl je_render_005d5000(void* dst, const void* src, uint32_t len);

struct RenderObj;

struct RenderObjList {
    RenderObj** data;
    int32_t count;
    int32_t capacity;
    void je_render_00648350(int32_t newCap);
    void Add(RenderObj* item) {
        if (count == capacity) {
            je_render_00648350(capacity ? capacity * 2 : 8);
        }
        data[count] = item;
        count++;
    }
};
extern RenderObjList g_renderObjList;

struct RenderObj {
    int32_t index;
    int32_t pad04;
    char name[16];
    int32_t field18;
    int32_t nameId;
    int32_t field20;

    RenderObj* sub_005d9f90(int32_t id, int32_t unused);
};

RenderObj* RenderObj::sub_005d9f90(int32_t id, int32_t unused) {
    (void)unused;
    if (id == -1) {
        nameId = -1;
        memset(name, 0, 16);
    } else {
        nameId = id;
        je_render_005d5000(name, g_nameTable.je_render_00647b30(id), 16);
    }
    field20 = 0;
    field18 = 0;
    index = g_renderObjList.count;
    g_renderObjList.Add(this);
    return this;
}
