// Function: je_crt_0046ce60
// Address:  0x0046ce60 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:37.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046ce60
/*
 * Notes:
 * Purpose: Resets and tears down a UI container/panel object's dynamic array resources, returning 1 (success/TRUE) unconditionally. First invokes a non-virtual member helper (je_ui_0046c780) on this to clear dependent UI state before releasing owned storage.
 * 
 * Struct Layout & Offsets:
 * - +0x00..+0xcb: Preceding container fields (204 bytes, untouched here).
 * - +0xcc (int32_t m_countA): Reset to 0 prior to array deallocation.
 * - +0xd0 (int32_t m_countB): Reset to 0 prior to array deallocation.
 * - +0xd4 (CSlotItemA* m_itemsA): Heap-allocated array of polymorphic objects whose virtual destructor resides at vtable offset +0x4 (slot 1, preceded by one virtual method).
 * - +0xd8 (CSlotItemB* m_itemsB): Heap-allocated array of polymorphic objects whose virtual destructor resides at vtable offset +0x0 (slot 0).
 * 
 * ABI & Codegen Rationale:
 * Uses MSVC __thiscall (this in ECX, 0 stack arguments, callee saves ESI/EDI, returns int32_t 1 in EAX). Because both array element types declare virtual destructors, MSVC .NET 2003 compiles each delete[] expression into a null check, an array-cookie count check at [ptr - 4], a direct operator delete call on (ptr - 4) when the cookie is zero (je_crt_006b2306), or a virtual vector deleting destructor dispatch with flag 3 (destroy elements and free memory) otherwise. Scheduling zero-stores to +0xcc/+0xd0 into the compare-branch latency slot and tail-duplicating the final pointer nulling (+0xd4/+0xd8) and return sequence match compiler /O2 output identically.
 * 
 * Edge Cases & Modding Notes:
 * Safe to call repeatedly when either or both array pointers are NULL or point to zero-length new[] allocations (cookie == 0). If modding custom subclasses into m_itemsA or m_itemsB, ensure the allocation uses matching array new[] and preserves the vtable destructor slot indices (+0x4 for +0xd4, +0x0 for +0xd8) to avoid heap corruption or mismatched virtual dispatch during teardown.
 */

#include "je_common.h"

class CSlotItemA {
public:
    virtual void Reset();
    virtual ~CSlotItemA();
};

class CSlotItemB {
public:
    virtual ~CSlotItemB();
};

class CUIContainer {
public:
    uint8_t m_pad00[0xcc];
    int32_t m_countA;
    int32_t m_countB;
    CSlotItemA* m_itemsA;
    CSlotItemB* m_itemsB;

    void ClearState();
    int32_t sub_0046ce60();
};

int32_t CUIContainer::sub_0046ce60() {
    ClearState();
    m_countA = 0;
    m_countB = 0;
    delete[] m_itemsA;
    delete[] m_itemsB;
    m_itemsA = 0;
    m_itemsB = 0;
    return 1;
}
