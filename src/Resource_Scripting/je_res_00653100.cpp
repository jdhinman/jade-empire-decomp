// Function: je_res_00653100
// Address:  0x00653100 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:23:26.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00653100
/*
 * Notes:
 * Constructor for BioWare's internal high-resolution timer (CExoTimersInternal, called from static initializer je_crt_0065db00 in Resource_Scripting.cpp). Struct layout (32 bytes): +0x00 BOOL m_bHasHighRes (result of KERNEL32!QueryPerformanceFrequency, checked explicitly against TRUE == 1), +0x04 BOOL m_bUseFloat (0 for integer divisor mode, 1 for double-precision scaling mode), +0x08 uint64_t m_nFrequency (raw QPC ticks/sec), +0x10 int64_t m_nTicksPerMicrosec (populated as freq.QuadPart / 1000000 when frequency >= 200 MHz), +0x18 double m_dTicksPerMicrosec (populated as (double)freq.QuadPart * 1e-6 when frequency < 200 MHz). ABI/codegen rationale: __thiscall returns this in EAX; QueryPerformanceFrequency is __stdcall via IAT; storing freq.QuadPart into unsigned uint64_t m_nFrequency causes MSVC 2003 to emit __aulldiv (je_crt_006b28e0) and unsigned 64-bit comparison against 200 (0xc8) for the threshold test, whereas reading signed LARGE_INTEGER::QuadPart directly in the branches produces signed fild QWORD PTR from the stack slot (no unsigned-to-double fixup) and a distinct signed __alldiv call (je_crt_006b4190) preventing CSE across branches. Edge cases: if QueryPerformanceFrequency returns anything other than 1 (e.g. 0 on unsupported hardware), fields +0x04..+0x1F are left untouched; frequencies below 200 MHz (such as 1.193 MHz PIT or 3.579 MHz ACPI PM timers) avoid integer truncation error by switching to double-precision scaling, while >= 200 MHz timers (e.g. RDTSC-backed QPC) stay in integer arithmetic.
 */

#include "je_common.h"
#include <windows.h>

class CExoTimersInternal {
public:
    BOOL m_bHasHighRes;
    BOOL m_bUseFloat;
    uint64_t m_nFrequency;
    int64_t m_nTicksPerMicrosec;
    double m_dTicksPerMicrosec;

    CExoTimersInternal* sub_00653100();
};

CExoTimersInternal* CExoTimersInternal::sub_00653100() {
    LARGE_INTEGER freq;
    m_bHasHighRes = QueryPerformanceFrequency(&freq);
    if (m_bHasHighRes == TRUE) {
        m_nFrequency = freq.QuadPart;
        m_bUseFloat = FALSE;
        if (m_nFrequency / 1000000 < 200) {
            m_bUseFloat = TRUE;
            m_dTicksPerMicrosec = (double)freq.QuadPart * 1e-6;
        } else {
            m_nTicksPerMicrosec = freq.QuadPart / 1000000;
        }
    }
    return this;
}
