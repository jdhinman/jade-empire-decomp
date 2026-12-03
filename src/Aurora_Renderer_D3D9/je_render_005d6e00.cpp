// Function: je_render_005d6e00
// Address:  0x005d6e00 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:51.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6e00
/*
 * Notes:
 * Purpose: Helper routine in Aurora_Renderer_D3D9.cpp that builds a prefixed asset path string from a caller-supplied C-string name and resolves the corresponding resource through the global resource manager singleton (je_res_006555b0).
 * 
 * Struct Layout & Stack Frame: Uses a 12-byte BioWare string class (three 32-bit fields: data pointer, length, and capacity) rather than the 8-byte CExoString header stub. The local frame is 0x24 bytes (36 bytes = three 12-byte string instances): after saving ESI, `path` resides at `[esp+0x04]`, block-scoped `suffix` at `[esp+0x10]`, and the hidden-return temporary from `operator+` at `[esp+0x1c]`. The SEH frame (`fs:0x0`) adds 0x0c bytes above the locals (`add esp, 0x30` in the epilogue), with the `__cdecl` `name` parameter at `[esp+0x38]`.
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 (`/O2 /Ob2 /Oy /EHsc`) C++ unwinding tracks three nested object lifetimes with EH states `0` (`path`), `1` (`suffix`), and `2` (`operator+` return temporary), stepping back down `1 -> 0 -> -1` across the three `je_render_005a1a50` destructor calls. Keeping `suffix` as a named local in an inner scope ensures it is allocated before the concatenation temporary, prevents reusing `EAX` from its constructor (`je_crt_006534b0`), and destroys both `operator+` temp and `suffix` prior to the `ResourceManager` lookup while preserving the lookup return value in `ESI` across `~path()`.
 * 
 * Edge Cases: Passing a null `name` pointer delegates null handling to `je_crt_006534b0`; if `g_pResourceManager` is uninitialized, the dereference before `je_res_006555b0` will fault. Modders redirecting shader or renderer asset paths can hook the prefix string literal or the resource manager lookup cleanly via this `__cdecl` entry point.
 */

#include "je_common.h"

class AuroraString {
public:
    char* m_data;
    uint32_t m_length;
    uint32_t m_capacity;

    AuroraString();
    AuroraString(const char* text);
    ~AuroraString();

    AuroraString& operator=(const char* text);
    AuroraString& operator=(const AuroraString& other);
    AuroraString operator+(const AuroraString& other) const;
};

class ResourceManager {
public:
    void* FindResource(const AuroraString& path);
};

extern ResourceManager* g_pResourceManager;

void* sub_005d6e00(const char* name) {
    AuroraString path;
    path = "shaders/";
    {
        AuroraString suffix(name);
        path = path + suffix;
    }
    return g_pResourceManager->FindResource(path);
}
