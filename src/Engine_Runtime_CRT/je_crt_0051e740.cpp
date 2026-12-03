// Function: je_crt_0051e740
// Address:  0x0051e740 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:23.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e740
/*
 * Notes:
 * Purpose: Compiler-generated MSVC .NET 2003 non-virtual vector deleting destructor (`vector deleting destructor'(unsigned int)) for a 0x2c4-byte (708-byte) object at Engine_Runtime_CRT.cpp (0x0051e740, 87 bytes). Struct layout & offsets: Total element stride is 0x2c4 bytes (pushed as element size to `eh vector destructor iterator', je_crt_006b2816); for heap array allocations, MSVC stores the 4-byte element count cookie immediately before element 0 at [this - 0x4]. ABI & codegen rationale: Uses __thiscall (instance pointer in ECX, 4-byte flags argument on stack, callee cleans 0x4 bytes via ret 0x4). Bit 1 of flags (test bl, 0x2) selects array destruction via `eh vector destructor iterator'(this, 0x2c4, count, &~T) versus single-instance destruction via ~T() (je_crt_00517f60). Bit 0 (test bl, 0x1) conditionally frees the base pointer ([this - 0x4] for arrays, `this` for scalars) via operator delete (je_crt_006b2306) and returns the freed/base pointer in EAX. Edge cases: Non-virtual destructor declaration plus a `delete[]` call site causes cl.exe 13.10.3077 (/O2 /EHsc) to emit this exact 35-instruction helper without any vftable entry.
 */

#include "je_common.h"

struct sub_0051e740 {
    uint8_t m_data[0x2c4];
    ~sub_0051e740();
};

void trigger_dtor(sub_0051e740* p) {
    delete[] p;
}
