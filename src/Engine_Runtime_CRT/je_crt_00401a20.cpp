// Function: je_crt_00401a20
// Address:  0x00401a20 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:12:41.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401a20
/*
 * Notes:
 * Role & Subsystem:
 * CObjectIdArray::AddUnique (VA 0x00401a20, 51 bytes, __thiscall) is a deduplicating append method on a 32-bit dynamic array container in Engine_Runtime_CRT.cpp (called by 0x00451e40). It scans all existing elements to count matches against the supplied value and appends the element via Add() only if no duplicate is already present.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CObjectIdArray pointer, preserved in ECX across the scan so it passes directly into Add().
 *   - +0x00 (int32_t m_nNum): current number of active elements in the array.
 *   - +0x04 (int32_t m_nArraySize): allocated capacity.
 *   - +0x08 (uint32_t* m_pElements): contiguous array of 32-bit values.
 * - rValue ([esp+0x4] -> EBX, const uint32_t&): reference to the 32-bit value to insert if not already present. Callee cleans 4 bytes (`ret 0x4`).
 * - Callee CObjectIdArray::Add (VA 0x004016e0, __thiscall): appends rValue to the array, growing storage if necessary.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes match counter `nCount = 0` in EDI and tests `m_nNum <= 0`. If empty (or negative), jumps directly to `Add(rValue)`.
 * 2. Otherwise loads `m_pElements` into EDX and `*(&rValue)` into ESI, looping `m_nNum` times and incrementing `nCount` for every matching entry without early-out.
 * 3. After the scan, invokes `Add(rValue)` only if `nCount == 0`.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 + `/G7` (Pentium 4 tuning: `add edi, 1` and `sub eax, 1` instead of `inc`/`dec`). MSVC shrink-wraps `push esi`/`pop esi` inside the `m_nNum > 0` branch and uses a countdown induction variable in EAX with pointer-stride increments (`add edx, 4`), matching all 24/24 instructions identically.
 */

#include "je_common.h"

class CObjectIdArray {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    uint32_t* m_pElements;

    void Add(const uint32_t& rValue);
    void AddUnique(const uint32_t& rValue);
};

void CObjectIdArray::AddUnique(const uint32_t& rValue) {
    int32_t nCount = 0;
    for (int32_t i = 0; i < m_nNum; ++i) {
        if (m_pElements[i] == rValue) {
            ++nCount;
        }
    }
    if (nCount == 0) {
        Add(rValue);
    }
}
