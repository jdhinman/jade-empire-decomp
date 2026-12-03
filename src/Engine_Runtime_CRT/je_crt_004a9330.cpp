// Function: je_crt_004a9330
// Address:  0x004a9330 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:47.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a9330
/*
 * Notes:
 * Purpose: Non-virtual C++ class destructor (~sub_004a9330) responsible for releasing four consecutive 12-byte dynamic array members (BioWare CExoArrayList<T> layout: pointer at +0x00, count at +0x04, capacity at +0x08). Struct Layout & Offsets: Opaque 0x18-byte leading header/fields followed by four 0x0C-byte ArrayList members at offsets +0x18 (list0), +0x24 (list1), +0x30 (list2), and +0x3C (list3), for a total minimum object size of 0x48 bytes. ABI & Codegen Rationale: Compiled as a __thiscall destructor (this in ECX, 0 stack args) under MSVC .NET 2003 (/O2 /Ob2 /Oy /EHsc). Because operator delete[] (je_crt_006b2306, __cdecl) is not marked throw() in MSVC 7.1, the compiler installs a standard fs:0x0 SEH frame, spills this to [esp+0x4] for EH unwind funclets, and steps the EH state slot [esp+0x10] from 2 -> 1 -> 0 -> -1 while tearing down list3 through list0 in reverse declaration order. MSVC optimizes states 1 and 0 to BYTE PTR stores after the initial DWORD 2 store clears the upper bytes, and reuses ESI when loading the final element pointer at [esi+0x18] since this is no longer live. Edge Cases: Each member destructor explicitly guards delete[] with a null-pointer check on the element buffer, safely handling empty or unallocated lists; callers modifying object layout or adding owning members after offset 0x18 must preserve reverse-order destruction and matching allocation/deallocation pairing.
 */

#include "je_common.h"

struct ArrayList {
    uint32_t* element;
    int32_t num;
    int32_t array_size;
    ~ArrayList() {
        if (element) {
            delete[] element;
        }
    }
};

struct sub_004a9330 {
    uint8_t header[0x18];
    ArrayList list0;
    ArrayList list1;
    ArrayList list2;
    ArrayList list3;
    ~sub_004a9330();
};

sub_004a9330::~sub_004a9330() {}
