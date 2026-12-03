// Function: je_render_00594460
// Address:  0x00594460 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:29.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594460
/*
 * Notes:
 * Looks up a localized renderer string by table index (0..35) and copies the resolved NUL-terminated text into a caller-supplied output buffer. ABI and frame layout: __thiscall member method on the D3D9 renderer class taking (int32_t index, char* outBuf) with callee stack cleanup (ret 0x8); the implicit 'this' pointer in ECX is unused. Compiled with /EHsc and /Oy, the function establishes a standard MSVC FS:[0] exception handling frame with a 0x10-byte local stack slot for a 16-byte string object (constructed via je_crt_00653480, queried via je_crt_00653f10, and destroyed via je_render_005a1a50). Struct offsets and globals: dereferences a global resource/system pointer at offset +0x10 to obtain the talk-table/string-lookup manager (TlkTable*), reads a 32-bit string reference ID from a 12-byte-stride static descriptor table (indexed as index * 12 via lea edx, [esi+esi*2]; [edx*4+addr]), clears the byte flag at TlkTable+0x0C to 0, and invokes je_res_0065a180(strRef, &str, 1, 1) before copying str.CStr() into outBuf via intrinsic strcpy. Codegen rationale: loading TlkTable* and strRef into locals before clearing TlkTable+0x0C preserves the exact MSVC 7.1 register allocation (EAX/ECX/EDX) and instruction schedule around the SEH state transition (state 0 before je_res_0065a180, restored to -1 before destruction). Edge cases: indices >= 0x24 (36) skip construction and leave outBuf untouched; negative indices are not bounds-checked because only a signed < 0x24 check (jge) is performed, so callers or modders extending the 36-entry table must ensure index is non-negative and outBuf is large enough for the localized string.
 */

#include "je_common.h"
#include <string.h>

struct LocStr {
    uint32_t m_data[4];
    LocStr();
    ~LocStr();
    const char* CStr();
};

struct StrEntry {
    uint32_t m_strRef;
    uint32_t m_pad1;
    uint32_t m_pad2;
};

struct TlkTable {
    uint8_t m_pad[0xC];
    uint8_t m_bFlag;
    void GetString(uint32_t strRef, LocStr* out, int a, int b);
};

struct ResSystem {
    uint8_t m_pad[0x10];
    TlkTable* m_pTlkTable;
};

extern ResSystem* g_pResSys;
extern StrEntry g_strTable[];

class Renderer {
public:
    void sub_00594460(int32_t index, char* outBuf);
};

void Renderer::sub_00594460(int32_t index, char* outBuf) {
    if (index < 0x24) {
        LocStr str;
        TlkTable* tlk = g_pResSys->m_pTlkTable;
        uint32_t strRef = g_strTable[index].m_strRef;
        tlk->m_bFlag = 0;
        tlk->GetString(strRef, &str, 1, 1);
        strcpy(outBuf, str.CStr());
    }
}
