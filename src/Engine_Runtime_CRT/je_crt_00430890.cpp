// Function: je_crt_00430890
// Address:  0x00430890 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:28:08.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430890
/*
 * Notes:
 * Subsystem & Role:
 * Polymorphic list/collection filter predicate in Engine_Runtime_CRT.cpp (CFilteredListBase::IsEntryMatchingSecondaryFilter), immediate sister method to IsEntryMatchingFilter. Tests whether an indexed entry's low-nibble flags overlap the object's secondary filter mask via virtual dispatch.
 * 
 * Parameters & Struct Layout:
 * __thiscall member function taking one stack argument: int nIndex (at [esp+0x10] after saving ebx, esi, edi; callee cleanup ret 0x4). Invokes three virtual methods on this (preserved in ESI):
 * - vtable +0x1c (slot 7): int GetEntryCount()
 * - vtable +0x4c (slot 19): int GetSecondaryFilterMask()
 * - vtable +0x60 (slot 24): int GetEntryFlags(int nIndex)
 * 
 * Algorithm & Side Effects:
 * Read-only query (subject to virtual method behavior):
 * 1. Initializes bResult = 0.
 * 2. Checks 0 <= nIndex < GetEntryCount(); out-of-range indices return 0 immediately.
 * 3. Calls GetEntryFlags(nIndex), masks with 0xf, and bitwise-ANDs the result with GetSecondaryFilterMask().
 * 4. Returns 1 if non-zero, otherwise 0.
 * 
 * Edge Cases & Codegen Notes:
 * Negative or out-of-bounds indices safely short-circuit to 0. Initializing local bResult = 0 before the bounds check causes MSVC 7.1 (/O2) to hoist xor ebx, ebx into the prologue and share mov eax, ebx for false paths, matching all 29 instructions and 61 bytes identically.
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
    virtual int GetSecondaryFilterMask() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual int GetEntryFlags(int nIndex) = 0;

    int IsEntryMatchingSecondaryFilter(int nIndex);
};

int CFilteredListBase::IsEntryMatchingSecondaryFilter(int nIndex) {
    int bResult = 0;
    if (nIndex >= 0 && nIndex < GetEntryCount()) {
        int nFlags = GetEntryFlags(nIndex) & 0xf;
        if (nFlags & GetSecondaryFilterMask()) {
            bResult = 1;
        }
    }
    return bResult;
}
