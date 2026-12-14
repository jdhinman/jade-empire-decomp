// Function: je_crt_004308d0
// Address:  0x004308d0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:26:13.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004308d0
/*
 * Notes:
 * Role & Subsystem:
 * Bounds-checked indexed accessor (CExoIndexedTable::GetEntryAt) in Engine_Runtime_CRT.cpp. Validates a signed element index against the object's virtual entry count and returns the corresponding 32-bit table entry or -1 on out-of-range access.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4, returns int32_t in EAX).
 * - nIndex (int32_t, [esp+0x4]): zero-based signed element index.
 * - Class layout: vtable pointer at +0x00 with virtual int32_t GetEntryCount() at vtable offset +0x1C (slot 7); int32_t* m_pEntries pointer at offset +0x70.
 * 
 * Algorithm & Edge Cases:
 * First checks if nIndex < 0; if negative, short-circuits and returns -1 without invoking the virtual GetEntryCount() method. Otherwise dispatches GetEntryCount() on this, compares nIndex against the returned count, and returns m_pEntries[nIndex] when nIndex < count, or -1 otherwise. Assumes m_pEntries is non-null whenever GetEntryCount() > 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) preserves ESI (this) and EDI (nIndex) across the virtual call to `[eax+0x1C]`, emits separate epilogues for the in-range return (`mov eax, [ecx+edi*4]; pop edi; pop esi; ret 4`) and the out-of-range sentinel return (`pop edi; or eax, -1; pop esi; ret 4`).
 */

#include "je_common.h"

class CExoIndexedTable {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual void VSlot3() = 0;
    virtual void VSlot4() = 0;
    virtual void VSlot5() = 0;
    virtual void VSlot6() = 0;
    virtual int32_t GetEntryCount() = 0;

    uint8_t m_pad04[0x6C];
    int32_t* m_pEntries;

    int32_t GetEntryAt(int32_t nIndex);
};

int32_t CExoIndexedTable::GetEntryAt(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < this->GetEntryCount()) {
        return this->m_pEntries[nIndex];
    }
    return -1;
}
