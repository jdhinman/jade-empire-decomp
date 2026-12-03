// Function: je_res_0065b310
// Address:  0x0065b310 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:43.695Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b310
/*
 * Notes:
 * Purpose: ResourceScriptReader::sub_0065b310 (Resource_Scripting.cpp) is a convenience wrapper around je_res_0065a180 that updates a 1-byte boolean mode flag on the reader instance, populates a temporary 16-byte resource handle with the third parameter defaulted to 0, and returns that handle by value. Struct layout: ResourceScriptReader stores a 1-byte boolean field m_bFlag at offset +0x0c. The returned type ScriptResourceHandle is 0x10 (16) bytes wide with out-of-line default constructor (je_crt_00653480), copy constructor (je_crt_00653540), and destructor (je_render_005a1a50); it contains word-sized fields rather than a >=5-byte char array, avoiding a /GS stack security cookie. ABI and codegen: under MSVC .NET 2003 __thiscall, returning a non-POD struct by value inserts a hidden first stack pointer ([esp+0x28]) that is returned in eax, yielding four stack arguments (ret 0x10). Under /EHsc, the 0x14-byte local frame holds a 4-byte hidden return-constructed bitflag at [esp+0x04] (cleared to 0 before local construction, set to 1 after copy construction) and the 16-byte local at [esp+0x08]. SEH state starts at -1, transitions to 1 before je_res_0065a180, and drops to 0 via a byte write before destroying the local. Edge cases: m_bFlag at this+0x0c is mutated after default construction and remains modified even if je_res_0065a180 or copy construction throws; SEH unwinding destroys only the local on copy failure and destroys the constructed return slot if local destruction throws.
 */

#include "je_common.h"

struct ScriptResourceHandle {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;

    ScriptResourceHandle();
    ScriptResourceHandle(const ScriptResourceHandle& other);
    ~ScriptResourceHandle();
};

class ResourceScriptReader {
public:
    uint8_t m_pad00[0x0c];
    bool m_bFlag;

    void ReadResourceEntry(uint32_t key, ScriptResourceHandle* outHandle, uint32_t reserved, uint32_t param);
    ScriptResourceHandle sub_0065b310(uint32_t key, uint32_t param, bool flag);
};

ScriptResourceHandle ResourceScriptReader::sub_0065b310(uint32_t key, uint32_t param, bool flag) {
    ScriptResourceHandle result;
    m_bFlag = flag;
    ReadResourceEntry(key, &result, 0, param);
    return result;
}
