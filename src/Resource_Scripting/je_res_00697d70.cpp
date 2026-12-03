// Function: je_res_00697d70
// Address:  0x00697d70 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:41:31.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697d70
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (sub_00697d70, VA 0x00697d70, 151 bytes) that scans parallel arrays inside a scripting manager object and toggles the state flag of every matching entry.
 * 
 * Struct offsets on this (ECX/ESI):
 * - +0x7c (int32_t m_nCount): signed number of active entries; reloaded each iteration after the string comparison call because the external callee could alias the object.
 * - +0x80 (int32_t* m_pTypes): per-entry 32-bit type/filter array; entries with non-zero type are skipped without calling string comparison.
 * - +0x88 (int32_t* m_pStates): per-entry 32-bit state/toggle array; matching entries are flipped via (m_pStates[i] == 1) ? 0 : 1, compiling branchlessly to lea/cmp 1/setne/mov.
 * - +0x98 (ScriptString* m_pNames): contiguous array of 12-byte (0xc) string objects striding via a separate byte-offset induction variable in EBX, compared against the argument via operator== (je_crt_00653860) returning a 32-bit int.
 * 
 * ABI and codegen notes:
 * - Although ret 0xc superficially resembles three 4-byte stack arguments, the stack parameter at [esp+0x1c] is a single 12-byte ScriptString passed by value.
 * - Under MSVC .NET 2003 /EHsc, a by-value parameter with a non-trivial destructor (je_render_005a1a50) is destroyed by the callee: the function installs an fs:0 EH frame with no extra local stack allocation, sets unwind state 0 on entry, resets unwind state to -1 after the loop, invokes ~ScriptString() on [esp+0x1c], restores fs:0, and returns with ret 0xc.
 * 
 * Edge cases:
 * - When m_nCount <= 0, the loop is skipped immediately (jle) while still cleanly invoking the parameter destructor on exit.
 * - There is no early break on match, so all matching type-0 entries with the same name are toggled.
 * - Any non-1 state value (including 0 or other integers) transitions to 1, while 1 transitions to 0.
 */

#include "je_common.h"

struct ScriptString {
    char* m_pText;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    ~ScriptString();
    int32_t operator==(const ScriptString& rhs) const;
};

struct ScriptManager {
    uint8_t m_pad00[0x7c];
    int32_t m_nCount;
    int32_t* m_pTypes;
    uint32_t m_pad84;
    int32_t* m_pStates;
    uint32_t m_pad8c[3];
    ScriptString* m_pNames;

    void sub_00697d70(ScriptString name);
};

void ScriptManager::sub_00697d70(ScriptString name) {
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (m_pTypes[i] == 0 && m_pNames[i] == name) {
            m_pStates[i] = (m_pStates[i] == 1) ? 0 : 1;
        }
    }
}
