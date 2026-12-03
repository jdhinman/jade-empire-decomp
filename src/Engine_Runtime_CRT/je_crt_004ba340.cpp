// Function: je_crt_004ba340
// Address:  0x004ba340 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:40:17.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba340
/*
 * Notes:
 * Purpose: EntityObject::sub_004ba340 (je_crt_004ba340) computes and returns a composite 32-bit status/capability bitmask for an entity by combining static/cached flags with live state predicates and floating-point threshold checks.
 * 
 * Struct Layout & Offsets:
 * - +0x000: vtable pointer; virtual slot index 10 (+0x28) is a zero-arg int predicate invoked as a fallback gate for bit 0x4.
 * - +0x524: pointer to an auxiliary flags structure (`InnerFlags*`) whose `uint32_t` field at +0x58 is ORed with the entity's own flags.
 * - +0x530: `uint32_t` base flag field on the entity itself.
 * - +0x538: `float` primary threshold field (`m_metricA`), compared via strict `<`.
 * - +0x53c: `float` secondary threshold field (`m_metricB`), compared twice via strict `>`.
 * - +0x678: embedded subobject (`FlagChecker`) whose 1-argument `__thiscall` method `je_crt_0058b910` is called with immediate argument `0x24` (36).
 * 
 * ABI & Codegen Rationale:
 * - Defined as a non-static member function (`__thiscall`, `this` in `ecx`, 0 stack arguments, `ret`). `this` is saved into `esi` and the accumulated bitmask lives in `edi`.
 * - `m_inner->m_flags | m_baseFlags` schedules `mov eax, [esi+0x524]` before `push edi`, then `mov edi, [eax+0x58]; or edi, [esi+0x530]`. Because `ecx` is untouched until line 12, calling `CheckConditionA()` (`je_crt_00404fb0`) as a member function reuses `ecx` directly without an extra `mov ecx, esi`.
 * - All three predicate calls (`je_crt_00404fb0`, `FlagChecker::HasFlag(0x24)`, and `vtable+0x28`) return 32-bit `int` rather than `bool` so MSVC emits `test eax, eax` instead of `test al, al`.
 * - Comparing `float` members against single-precision float literals produces x87 `fld dword ptr` + `fcomp dword ptr` + `fnstsw ax`: `<` emits `test ah, 0x5; jp` (skipping on `>=` or NaN), while `>` emits `test ah, 0x41; je` (branching on `>`) and `test ah, 0x41; jne` (skipping on `<=` or NaN).
 * 
 * Flags & Edge Cases:
 * - Sets `0x100` when `je_crt_00404fb0` returns nonzero, `0x800` when subobject `+0x678` reports flag `0x24`, and `0x4` when `m_metricA < C1` and either `m_metricB > C2` or (`m_metricB > C3` and `vtable+0x28` returns nonzero).
 * - Assumes `m_inner` at `+0x524` is non-null (dereferenced unconditionally before any checks). NaN in either float field evaluates false for all three comparisons due to x87 parity/C3|C0 masks, short-circuiting before the virtual call at `+0x28`.
 */

#include "je_common.h"

struct InnerFlags {
    uint8_t pad_00[0x58];
    uint32_t m_flags;
};

struct FlagChecker {
    int HasFlag(int flagId);
};

class EntityObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual int VFunc28();

    int CheckConditionA();
    uint32_t sub_004ba340();

    uint8_t pad_004[0x520];
    InnerFlags* m_inner;
    uint8_t pad_528[0x8];
    uint32_t m_baseFlags;
    uint8_t pad_534[0x4];
    float m_metricA;
    float m_metricB;
    uint8_t pad_540[0x138];
    FlagChecker m_checker;
};

uint32_t EntityObject::sub_004ba340() {
    uint32_t flags = m_inner->m_flags | m_baseFlags;
    if (CheckConditionA()) {
        flags |= 0x100;
    }
    if (m_checker.HasFlag(0x24)) {
        flags |= 0x800;
    }
    if (m_metricA < 1.0f && (m_metricB > 1.0f || (m_metricB > 0.0f && VFunc28()))) {
        flags |= 0x4;
    }
    return flags;
}
