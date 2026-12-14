// Function: je_crt_0042ca80
// Address:  0x0042ca80 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:14:50.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042ca80
/*
 * Notes:
 * Destructor (`CExoEntryArray::~CExoEntryArray`) in `Engine_Runtime_CRT.cpp` (VA 0x0042ca80, 39 bytes) responsible for destroying and freeing a dynamically allocated array of 60-byte (`0x3c`) `CExoEntryRecord` elements. It is referenced by compiler-generated exception-handling unwind thunks (including 0x006c2db5 and 0x006c2ef5) when stack-allocated container instances go out of scope or unwind.
 * 
 * Calling convention & layout: Standard `__thiscall` with `this` in `ECX` and zero stack arguments. The container stores two 32-bit metadata fields at offsets `+0x0` and `+0x4` (count and capacity) and the element array pointer `m_pEntries` at offset `+0x8`. Each `CExoEntryRecord` element is `0x3c` (60) bytes and has a non-trivial destructor (at 0x00423f10) that destroys two embedded `CExoString` members at offsets `+0x10` and `+0x1c` via `CExoString::~CExoString` (0x005a1a50).
 * 
 * Algorithm & side effects: Loads `m_pEntries` from `[ecx+0x8]` and returns immediately if NULL. Otherwise reads the 4-byte element-count cookie at `[eax-4]`, saves `esi` with the allocation base `eax - 4`, calls the CRT helper `__ehvec_dtor` (0x006b2816) with `(m_pEntries, 0x3c, count, ~CExoEntryRecord)` to run destructors across all elements, and then calls `operator delete[]` (0x006b2306) on `eax - 4` before restoring `esi` and returning.
 * 
 * Edge cases & invariants: Null-safe on `m_pEntries == NULL`. Non-null pointers must originate from array `new[]` with a valid 4-byte count cookie immediately preceding element 0. Member fields are not cleared after deallocation since the container lifetime has ended.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy /EHsc`), `delete[] m_pEntries;` directly lowers to the null check, cookie fetch, `__stdcall` `__ehvec_dtor` call (no caller stack cleanup), and `__cdecl` `operator delete[]` call with `add esp, 4`, omitting a local SEH frame because `__ehvec_dtor` manages per-element unwind state internally.
 */

#include "je_common.h"

struct CExoEntryRecord {
    uint8_t m_aHeader[0x10];
    CExoString m_sPrimary;
    uint32_t m_nReserved;
    CExoString m_sSecondary;
    uint8_t m_aTrailer[0x18];

    ~CExoEntryRecord();
};

class CExoEntryArray {
public:
    uint32_t m_nCount;
    uint32_t m_nAllocated;
    CExoEntryRecord* m_pEntries;

    ~CExoEntryArray();
};

CExoEntryArray::~CExoEntryArray() {
    delete[] m_pEntries;
}
