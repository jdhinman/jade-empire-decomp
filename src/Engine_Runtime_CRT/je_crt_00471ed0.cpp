// Function: je_crt_00471ed0
// Address:  0x00471ed0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:31.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471ed0
/*
 * Notes:
 * Purpose: Performs a key lookup in a global entry table using the __thiscall binary-search helper je_crt_004714f0(key, 0, g_nCount - 1) and returns the matched entry's 32-bit value (or 0 if not found). Struct offsets & globals: Entry+0x4 holds the returned value field; AssertHolder+0x8 holds the Logger* instance used by je_res_006531f0; g_nCount stores the table length and g_pEntries points to an array of Entry* pointers. ABI & codegen: Compiled as a __thiscall method (ret 0x8 for two stack arguments: key at [esp+0x4] and outIndex at [esp+0x8]). Forwarding `this` in ecx directly to FindIndex keeps ecx live across the prologue, causing the compiler to load `key` into edx and reuse edi=0 across both helper calls and the default return path. Edge cases: If FindIndex returns idx < 0, entry dereferencing is skipped and 0 is returned, though *outIndex is still assigned idx when outIndex is non-null. If idx >= g_nCount, je_res_006531f0 is invoked with line 0x72b (1835) and flag 0 before still indexing g_pEntries[idx].
 */

#include "je_common.h"

struct Entry {
    int32_t field_0;
    int32_t value;
};

struct Logger {
    void Report(int32_t line, const char* file, int32_t arg3);
};

struct AssertHolder {
    int32_t pad0;
    int32_t pad4;
    Logger* m_pLogger;
};

extern int32_t g_nCount;
extern Entry** g_pEntries;
extern AssertHolder* g_pAssert;

struct LookupTable {
    int32_t FindIndex(const char* key, int32_t low, int32_t high);
    int32_t sub_00471ed0(const char* key, int32_t* outIndex);
};

int32_t LookupTable::sub_00471ed0(const char* key, int32_t* outIndex) {
    int32_t result = 0;
    int32_t idx = FindIndex(key, 0, g_nCount - 1);
    if (idx >= 0) {
        if (idx >= g_nCount) {
            g_pAssert->m_pLogger->Report(0x72b, "Engine_Runtime_CRT.cpp", 0);
        }
        result = g_pEntries[idx]->value;
    }
    if (outIndex != 0) {
        *outIndex = idx;
    }
    return result;
}
