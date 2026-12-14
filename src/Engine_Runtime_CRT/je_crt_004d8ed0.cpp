// Function: je_crt_004d8ed0
// Address:  0x004d8ed0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:15:59.860Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8ed0
/*
 * Notes:
 * Role & Subsystem:
 * CCreature::DeductResource (VA 0x004d8ed0, 51 bytes, __thiscall) is a creature stat/resource deduction helper in Engine_Runtime_CRT.cpp (called by gameplay routine 0x004d9910) that retrieves the creature's stats component via virtual slot 31 (+0x7C) and performs a saturating subtraction against an unsigned 32-bit resource pool at offset +0x90.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CCreature pointer.
 *   - vtable +0x7C (slot 31): `virtual CCreatureStats* GetCreatureStats()`.
 * - CCreatureStats:
 *   - +0x90 (uint32_t m_nResourceAmount): unsigned 32-bit resource balance (currency/points) clamped at zero on deduction.
 * - nAmount ([esp+0x8] after `push esi`, int32_t): signed deduction amount; non-positive values (`<= 0`) are ignored. Callee cleans 4 bytes (`ret 0x4`).
 * 
 * Algorithm & Edge Cases:
 * 1. Calls `GetCreatureStats()` via vtable +0x7C; if null, exits immediately.
 * 2. Calls `GetCreatureStats()` a second time to obtain `pStats` in EAX, then loads `nAmount` into EDX and checks `nAmount > 0` (`test edx, edx; jle`).
 * 3. Loads `pStats->m_nResourceAmount` into ECX and compares unsigned (`cmp ecx, edx; jae`): if `m_nResourceAmount < (uint32_t)nAmount`, clamps `nAmount = m_nResourceAmount` so the subtraction saturates cleanly at 0 without unsigned underflow.
 * 4. Writes `m_nResourceAmount - nAmount` back to `[eax+0x90]`.
 * 
 * Compiler Codegen Notes:
 * With MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), evaluating `pStats = GetCreatureStats()` before referencing `nAmount` keeps `nAmount` dead across the virtual calls so only ESI is pushed, matching all 20/20 instructions identically.
 */

#include "je_common.h"

class CCreatureStats {
public:
    unsigned char m_pad00[0x90];
    uint32_t m_nResourceAmount;

    inline void SpendResource(int32_t nAmount) {
        if (nAmount > 0) {
            if (m_nResourceAmount < (uint32_t)nAmount) {
                nAmount = (int32_t)m_nResourceAmount;
            }
            m_nResourceAmount -= nAmount;
        }
    }
};

class CCreature {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CCreatureStats* GetCreatureStats();

    void DeductResource(int32_t nAmount);
};

void CCreature::DeductResource(int32_t nAmount) {
    if (GetCreatureStats() != 0) {
        CCreatureStats* pStats = GetCreatureStats();
        if (nAmount > 0) {
            if (pStats->m_nResourceAmount < (uint32_t)nAmount) {
                nAmount = (int32_t)pStats->m_nResourceAmount;
            }
            pStats->m_nResourceAmount -= nAmount;
        }
    }
}
