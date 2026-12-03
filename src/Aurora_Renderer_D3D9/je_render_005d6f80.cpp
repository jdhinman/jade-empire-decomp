// Function: je_render_005d6f80
// Address:  0x005d6f80 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:44.746Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6f80
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl resource lookup wrapper (VA 0x005D6F80, 190 bytes, 0 callee-popped args, local frame 0x24 bytes with standard MSVC /EHsc SEH frame). Takes a single C-string filename argument at [esp+0x38] (after saved esi and 0x24-byte local frame + 0x0C SEH record), default-constructs a 12-byte managed string object (`BioString`, 3x32-bit fields: buffer pointer, length, capacity) at [esp+0x04] via je_crt_00653480, assigns a static path prefix literal via je_crt_006537b0, and concatenates the input filename via implicit `BioString(const char *)` construction at [esp+0x10] (je_crt_006534b0) followed by member `operator+` (je_crt_00653c70) returning by value into [esp+0x1C] and copy-assignment (je_crt_00653700). Both temporaries are destroyed in reverse order via je_render_005a1a50 while stepping SEH state 2 -> 1 -> 0. It then calls je_res_00656c80 on the global resource manager pointer passing `&fullPath`, preserves the returned handle/status in `esi`, destroys `fullPath` (SEH state -1), and returns `esi`. Modders overriding renderer assets or shader paths should note the hardcoded prefix literal pushed before concatenation and that passing a null filename relies on je_crt_006534b0 null handling.
 */

#include "je_common.h"

struct BioString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString();
    BioString(const char *str);
    ~BioString();

    void operator=(const char *str);
    void operator=(const BioString &other);
    BioString operator+(const BioString &other);
};

struct ResourceManager {
    int32_t LoadResource(const BioString &path);
};

extern ResourceManager *g_pResourceManager;

int32_t __cdecl sub_005d6f80(const char *filename) {
    BioString fullPath;
    fullPath = "shaders\\";
    fullPath = fullPath + filename;
    int32_t result = g_pResourceManager->LoadResource(fullPath);
    return result;
}
