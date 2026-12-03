// Function: je_crt_00519830
// Address:  0x00519830 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:46.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519830
/*
 * Notes:
 * Purpose: Memberwise assignment operator (or copy-assignment method) for a 48-byte (0x30) runtime/CRT class in Engine_Runtime_CRT.cpp, invoked from je_crt_00519980. Struct layout and offsets: 0x00-0x1c hold eight contiguous 4-byte scalar fields (integers/floats/pointers); 0x20-0x2b hold a 12-byte (0x0c) embedded subobject whose assignment operator is je_crt_00653540; 0x2c-0x2f hold a trailing 4-byte scalar field. ABI and codegen rationale: Uses __thiscall (this in ECX moved to ESI, const reference rhs on stack at [esp+0xc] loaded into EDI, callee-cleanup ret 0x4, returning *this in EAX). MSVC 2003 /O2 rotates EAX/ECX/EDX across the first eight scalar DWORD copies, schedules lea edx,[edi+0x20] before storing [esi+0x1c], and passes &rhs.f20 on stack with &this->f20 in ECX to je_crt_00653540. No SEH fs:0x0 frame is emitted because assignment operates on already-constructed objects. Edge cases: Assumes valid non-null rhs reference; self-assignment safety for [0x20..0x2b] depends on je_crt_00653540.
 */

#include "je_common.h"

struct Nested {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Nested& operator=(const Nested& rhs);
};

class TargetClass {
public:
    uint32_t f00;
    uint32_t f04;
    uint32_t f08;
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    Nested f20;
    uint32_t f2c;

    TargetClass& sub_00519830(const TargetClass& rhs);
};

TargetClass& TargetClass::sub_00519830(const TargetClass& rhs) {
    f00 = rhs.f00;
    f04 = rhs.f04;
    f08 = rhs.f08;
    f0c = rhs.f0c;
    f10 = rhs.f10;
    f14 = rhs.f14;
    f18 = rhs.f18;
    f1c = rhs.f1c;
    f20 = rhs.f20;
    f2c = rhs.f2c;
    return *this;
}
