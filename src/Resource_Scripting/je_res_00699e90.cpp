// Function: je_res_00699e90
// Address:  0x00699e90 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:11.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00699e90
/*
 * Notes:
 * Purpose: Linear search helper in Resource_Scripting.cpp (VA 0x00699e90, 129 bytes) that scans parallel arrays of script resource entries to find the first active entry matching two 12-byte ScriptKey identifiers and a 32-bit integer value, returning its 0-based index or -1 if not found.
 * Struct layout: ScriptResourceTable stores m_count (int32_t) at +0x7c, m_flags (int32_t*) at +0x80, m_values (int32_t*) at +0x8c, m_primaryKeys (ScriptKey*, 0x0c-byte stride) at +0x90, and m_secondaryKeys (ScriptKey*, 0x0c-byte stride) at +0x94. Each entry is considered active when m_flags[i] == 0.
 * Calling convention: 32-bit x86 __thiscall with `this` in ECX and three 4-byte stack arguments (primaryKey, secondaryKey, value), callee cleans 0x0c bytes (`ret 0xc`), returning the matched index or -1 in EAX.
 * VC7.1 codegen idioms: MSVC .NET 2003 (/O2 /Oy) preserves ebx/ebp/esi/edi, uses strength reduction with a separate 0x0c-byte stride induction variable in EBX alongside the index in EDI, emits 16-byte loop alignment padding (`lea esp,[esp+0x0]; mov edi,edi`), reloads m_count from [esi+0x7c] each iteration because ScriptKey::Equals (je_crt_00653860) may alias memory, and encodes `return -1` as `or eax, 0xffffffff`.
 */

#include "je_common.h"

struct ScriptKey {
    uint8_t data[0x0c];
    int32_t Equals(const ScriptKey* other);
};

struct ScriptResourceTable {
    uint8_t pad00[0x7c];
    int32_t m_count;
    int32_t* m_flags;
    uint8_t pad84[0x08];
    int32_t* m_values;
    ScriptKey* m_primaryKeys;
    ScriptKey* m_secondaryKeys;

    int32_t sub_00699e90(const ScriptKey* primaryKey, const ScriptKey* secondaryKey, int32_t value);
};

int32_t ScriptResourceTable::sub_00699e90(const ScriptKey* primaryKey, const ScriptKey* secondaryKey, int32_t value) {
    for (int32_t i = 0; i < m_count; ++i) {
        if (m_flags[i] == 0 &&
            m_primaryKeys[i].Equals(primaryKey) &&
            m_secondaryKeys[i].Equals(secondaryKey) &&
            m_values[i] == value) {
            return i;
        }
    }
    return -1;
}
