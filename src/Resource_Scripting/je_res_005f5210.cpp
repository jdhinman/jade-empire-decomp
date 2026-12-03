// Function: je_res_005f5210
// Address:  0x005f5210 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:51.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5210
/*
 * Notes:
 * Resource_Scripting.cpp default constructor (VA 0x005F5210, 184 bytes, __thiscall returning `this` in EAX) for a 0x124-byte derived resource/scripting object. Struct layout: +0x00..+0x5F holds a 0x60-byte base class subobject constructed via `je_render_005f40d0` with a non-trivial destructor; +0x60, +0x80, +0xA0, +0xC0, +0xE0, and +0x100 are six consecutive 32-byte (0x20) fixed-length string buffers initialized to empty strings via the C++ __cdecl helper `je_render_005d5000(dst, "", 0x20)`; +0x120 is a 32-bit signed sentinel/handle initialized to -1 (0xFFFFFFFF). ABI/codegen rationale: under MSVC .NET 2003 `/O2 /EHsc`, because `ResourceBase` has a non-trivial destructor and `CopyFixedString` has C++ linkage (potentially throwing), the compiler installs an `fs:0` SEH frame, spills `this` to `[esp+0x4]`, advances the EH state to 0 (`[esp+0x1c] = 0`) immediately before the first string-copy call so any exception unwinds the base subobject, and defers __cdecl stack cleanup across all six calls into a single `add esp, 0x48` before writing `[esi+0x120] = -1` and tearing down the SEH frame. Edge cases: none; no null checks are performed on `this`, and all six fixed buffers are unconditionally bounded to 0x20 bytes.
 */

#include "je_common.h"

void CopyFixedString(char *dst, const char *src, int32_t maxLen);

struct ResourceBase {
    uint8_t m_pad[0x60];
    ResourceBase();
    ~ResourceBase();
};

struct sub_005f5210 : ResourceBase {
    char m_szField60[0x20];
    char m_szField80[0x20];
    char m_szFieldA0[0x20];
    char m_szFieldC0[0x20];
    char m_szFieldE0[0x20];
    char m_szField100[0x20];
    int32_t m_nField120;

    sub_005f5210();
};

sub_005f5210::sub_005f5210() {
    CopyFixedString(m_szField60, "", 0x20);
    CopyFixedString(m_szField80, "", 0x20);
    CopyFixedString(m_szFieldA0, "", 0x20);
    CopyFixedString(m_szFieldC0, "", 0x20);
    CopyFixedString(m_szFieldE0, "", 0x20);
    CopyFixedString(m_szField100, "", 0x20);
    m_nField120 = -1;
}
