// Function: je_crt_00430850
// Address:  0x00430850 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:27:13.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430850
/*
 * Notes:
 * Subsystem & Role:
 * Polymorphic list/collection filter predicate in Engine_Runtime_CRT.cpp (CFilteredListBase::IsEntryMatchingFilter). Determines whether an indexed entry satisfies the object's active 4-bit flag filter mask via virtual dispatch.
 * 
 * Parameters & Struct Layout:
 * __thiscall member function taking one stack argument: int nIndex (at [esp+0x10] after saving ebx, esi, edi; callee cleanup ret 0x4). Invokes three virtual methods on this (preserved in ESI):
 * - vtable +0x1c (slot 7): int GetEntryCount()
 * - vtable +0x58 (slot 22): int GetActiveFilterMask()
 * - vtable +0x60 (slot 24): int GetEntryFlags(int nIndex)
 * 
 * Algorithm & Side Effects:
 * Read-only query (subject to virtual method behavior):
 * 1. Initializes bResult = 0.
 * 2. Validates that nIndex >= 0 and nIndex < GetEntryCount(); out-of-range indices return 0 without querying entry flags.
 * 3. Calls GetEntryFlags(nIndex), masks the low nibble (& 0xf), and bitwise-ANDs the result with GetActiveFilterMask().
 * 4. Returns 1 if any masked bit overlaps, otherwise returns 0.
 * 
 * Edge Cases & Codegen Notes:
 * Negative or out-of-bounds indices short-circuit cleanly. Initializing a local bResult = 0 before the bounds check causes MSVC 7.1 (/O2) to hoist xor ebx, ebx into the prologue and reuse mov eax, ebx for all false paths, matching all 29 instructions and 61 bytes identically.
 */

#include "je_common.h"

class CFilteredListBase {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual int GetEntryCount() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual int GetActiveFilterMask() = 0;
    virtual void Slot23() = 0;
    virtual int GetEntryFlags(int nIndex) = 0;

    int IsEntryMatchingFilter(int nIndex);
};

int CFilteredListBase::IsEntryMatchingFilter(int nIndex) {
    int bResult = 0;
    if (nIndex >= 0 && nIndex < GetEntryCount()) {
        int nFlags = GetEntryFlags(nIndex) & 0xf;
        if (nFlags & GetActiveFilterMask()) {
            bResult = 1;
        }
    }
    return bResult;
}
