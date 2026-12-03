// Function: je_res_00663880
// Address:  0x00663880 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:43.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663880
/*
 * Notes:
 * Purpose: Prunes trailing inactive entries (where the 32-bit field at +0x4 is zero) from an object's 12-byte script entry buffer, then checks two virtual state queries and registers the object with its manager if both are positive.
 * 
 * Struct Offsets:
 * - +0x0000: vtable pointer (`VFunc1` at slot 1 / +0x04, `VFunc2` at slot 2 / +0x08).
 * - +0x0234: `CScriptManager* m_pManager` (target of `__thiscall` `je_res_00658d60(this)`).
 * - +0x4970: `ScriptEntry* m_pEntries` (array of 12-byte / `0xC` structs containing three 32-bit fields).
 * - +0x4974: `int32_t m_nEntryCount` (active entry count).
 * 
 * ABI & Codegen Rationale: Non-static `__thiscall` member function (`this` in `ECX`, 0 stack arguments, plain `ret`). Under MSVC .NET 2003 `/O2`, `while (m_nEntryCount > 0 && m_pEntries[m_nEntryCount - 1].field_4 == 0)` lowers to an initial `cmp/jle` guard, hoists `m_pEntries` into `ECX`, indexes `(count - 1) * 12 + 4` as `lea edx, [eax+eax*2]` + `[ecx+edx*4-0x8]`, and interleaves decrement/test/store/branch. Assigning `VFunc2()` and `VFunc1()` to local `int32_t` variables before `if (a > 0 && b > 0)` ensures both virtual calls execute unconditionally before the `jle` checks.
 * 
 * Edge Cases: When `m_nEntryCount <= 0`, the trim loop is bypassed completely, avoiding negative-index reads. When all entries have `field_4 == 0`, `m_nEntryCount` reaches `0` cleanly. Even if `VFunc2()` returns `<= 0`, `VFunc1()` is still invoked for any side effects before skipping `je_res_00658d60`.
 */

#include "je_common.h"

struct ScriptEntry {
    int32_t field_0;
    int32_t field_4;
    int32_t field_8;
};

class CResourceScriptingTarget;

class CScriptManager {
public:
    void RegisterObject(CResourceScriptingTarget* pTarget);
};

class CResourceScriptingTarget {
public:
    virtual int32_t VFunc0();
    virtual int32_t VFunc1();
    virtual int32_t VFunc2();

    uint8_t pad_4[0x234 - 4];
    CScriptManager* m_pManager;
    uint8_t pad_238[0x4970 - 0x238];
    ScriptEntry* m_pEntries;
    int32_t m_nEntryCount;

    void sub_00663880();
};

void CResourceScriptingTarget::sub_00663880() {
    while (m_nEntryCount > 0 && m_pEntries[m_nEntryCount - 1].field_4 == 0) {
        m_nEntryCount--;
    }

    int32_t a = VFunc2();
    int32_t b = VFunc1();
    if (a > 0 && b > 0) {
        m_pManager->RegisterObject(this);
    }
}
