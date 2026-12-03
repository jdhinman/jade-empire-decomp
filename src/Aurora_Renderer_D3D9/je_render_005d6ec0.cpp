// Function: je_render_005d6ec0
// Address:  0x005d6ec0 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:34.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6ec0
/*
 * Notes:
 * Purpose: `sub_005d6ec0` (`Aurora_Renderer_D3D9.cpp`) is a `__cdecl` helper that constructs a prefixed resource or shader lookup path from a C-string parameter (`name`) and passes the resulting string by const reference to a global renderer/resource manager singleton, returning the 32-bit lookup result (`int32_t` handle or pointer) in `eax`.
 * 
 * Struct & Stack Layout (`local_frame = 0x24`): The renderer string type (`RendererString`, 12 bytes / `0x0c` bytes: `char* data` at `+0x0`, `uint32_t length` at `+0x4`, `uint32_t capacity` at `+0x8`) occupies three 12-byte stack slots inside the `0x24`-byte frame (after `push esi`): `[esp+0x04]` holds the named local `path`, `[esp+0x10]` holds the implicit `RendererString(const char*)` temporary built from `name`, and `[esp+0x1c]` holds the hidden return-value buffer for `RendererString::operator+(const RendererString&) const`. The `/EHsc` SEH record sits at `[esp+0x28..0x30]` (`prev_fs0` at `+0x28`, handler at `+0x2c`, unwind state at `+0x30`), followed by the return address (`+0x34`) and `name` (`+0x38`).
 * 
 * ABI, SEH & Codegen Rationale: Standard MSVC .NET 2003 `/EHsc` unwinding tracks three live string states (`0` after `path` default-ctor, `1` after the implicit `name` temporary ctor, `2` after `operator+` constructs the return value, unwinding `2 -> 1 -> 0` at the semicolon and `0 -> -1` after saving the manager lookup result into `esi`). Crucially, writing `path = path + name;` (relying on the implicit `RendererString(const char*)` conversion) rather than an explicit `RendererString(name)` cast causes `cl.exe 13.10.3077` to allocate the argument temporary at `[esp+0x10]` ahead of the `operator+` return buffer at `[esp+0x1c]` and emit `lea ecx, [esp+0x10]; push ecx` instead of reusing `eax` from the constructor, yielding an exact 48/48 instruction match.
 * 
 * Edge Cases: `g_pResourceManager` is dereferenced unconditionally without a null check, and `name` is forwarded directly to the string converting constructor (`je_crt_006534b0`); callers must supply a valid C-string and initialized global manager singleton. Because `path` is destroyed after the lookup call, the return value must not alias `path`'s internal buffer.
 */

#include "je_common.h"

struct RendererString {
    char* data;
    uint32_t length;
    uint32_t capacity;

    RendererString();
    RendererString(const char* text);
    ~RendererString();
    RendererString& operator=(const char* text);
    RendererString& operator=(const RendererString& other);
    RendererString operator+(const RendererString& other) const;
};

struct ResourceManager {
    int32_t FindResource(const RendererString& path);
};

extern ResourceManager* g_pResourceManager;

int32_t __cdecl sub_005d6ec0(const char* name) {
    RendererString path;
    path = "prefix";
    path = path + name;
    return g_pResourceManager->FindResource(path);
}
