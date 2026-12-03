// Function: je_render_005d7110
// Address:  0x005d7110 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:40.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7110
/*
 * Notes:
 * Purpose: Helper in Aurora_Renderer_D3D9.cpp that builds a prefixed resource path from a static string literal and an input C-string parameter (name), then queries the global resource manager singleton (je_res_006556d0) and returns the resulting pointer/handle.
 * 
 * Struct layout and stack frame: The engine string type (AuroraString) is 12 bytes (0x0c bytes: char* m_pData at +0x00, uint32_t m_nLength at +0x04, uint32_t m_nCapacity at +0x08). Three instances fill the 0x24-byte local frame: named local path at [esp+0x04] (-0x30), the implicit conversion temporary for name at [esp+0x10] (-0x24), and the operator+ return-value slot at [esp+0x1c] (-0x18).
 * 
 * ABI and callees: __cdecl free function (plain ret, 0 callee-popped bytes) taking 1 stack argument (const char* name at [esp+0x38]). Calls __thiscall methods: default ctor (je_crt_00653480), const char* assignment (je_crt_006537b0), converting ctor from const char* (je_crt_006534b0), value-returning operator+ with hidden sret pointer (je_crt_00653c70), copy assignment (je_crt_00653700), destructor (je_render_005a1a50, invoked on all three instances), and resource lookup on the global manager pointer (je_res_006556d0).
 * 
 * Codegen and SEH notes: Compiled under MSVC .NET 2003 /O2 /EHsc, exception unwinding tracks three active object states (0 for path, 1 for the implicit name temporary, 2 for the operator+ temporary), emitting dword stores for -1->0 and ->-1 and byte stores for 0/1/2 transitions. Writing the implicit conversion path = path + name (rather than an explicit functional cast) is required so MSVC allocates the conversion temporary before the sret temporary and reloads its address via lea ecx. The lookup result is preserved in esi across path's destructor before being returned in eax.
 * 
 * Edge cases: Null or empty name handling is delegated to the string converting constructor (je_crt_006534b0); if any allocation throws, /EHsc destroys already-constructed temporaries and path in strict reverse order. Modders hooking this function can inspect or redirect the prefixed asset path before the global resource lookup.
 */

#include "je_common.h"

class AuroraString {
public:
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    AuroraString();
    AuroraString(const char* text);
    ~AuroraString();
    void operator=(const char* text);
    void operator=(const AuroraString& other);
    AuroraString operator+(const AuroraString& other) const;
};

class ResourceManager {
public:
    void* FindResource(const AuroraString& path);
};

extern ResourceManager* g_pResourceManager;

void* __cdecl sub_005d7110(const char* name) {
    AuroraString path;
    path = "";
    path = path + name;
    return g_pResourceManager->FindResource(path);
}
