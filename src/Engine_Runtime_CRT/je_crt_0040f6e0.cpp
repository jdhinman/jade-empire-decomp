// Function: je_crt_0040f6e0
// Address:  0x0040f6e0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:18.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040f6e0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall constructor/initializer (VA 0x0040F6E0, 92 bytes, 31 instructions, plain ret) for a 108-byte (0x6C) runtime state structure. Layout: +0x00 uint32_t initialized to 0; +0x04 int32_t sentinel set to -1; +0x08..+0x4C an 18-dword (72-byte) block zeroed via a counted loop that MSVC 2003 /O2 /Ob2 unrolls using ECX=0 after aliasing this into EAX; +0x50 int32_t sentinel set to -1; +0x54 and +0x58 uint32_t fields cleared to 0; +0x5C float threshold initialized to FLT_MAX (0x7F7FFFFF, 3.402823466e+38f); +0x60 int32_t sentinel set to -1; +0x64 and +0x68 uint32_t fields cleared to 0. ABI/codegen notes: returning `this` forces `mov eax, ecx` before `xor ecx, ecx`, and writing +0x00 and +0x54 before the -1 stores lets the compiler emit `or edx, 0xffffffff` and reuse EDX across +0x04, +0x50, and +0x60 without register spills or stack frame overhead. Edge cases: assumes non-null `this` pointer in ECX with no virtual base or SEH frame.
 */

#include "je_common.h"

struct RuntimeObj {
    uint32_t m_n00;
    int32_t m_n04;
    uint32_t m_arr08[18];
    int32_t m_n50;
    uint32_t m_n54;
    uint32_t m_n58;
    float m_f5c;
    int32_t m_n60;
    uint32_t m_n64;
    uint32_t m_n68;

    RuntimeObj *sub_0040f6e0();
};

RuntimeObj *RuntimeObj::sub_0040f6e0() {
    for (int32_t i = 0; i < 18; ++i) {
        m_arr08[i] = 0;
    }
    m_n00 = 0;
    m_n54 = 0;
    m_n04 = -1;
    m_n50 = -1;
    m_n58 = 0;
    m_f5c = 3.402823466e+38f;
    m_n60 = -1;
    m_n64 = 0;
    m_n68 = 0;
    return this;
}
