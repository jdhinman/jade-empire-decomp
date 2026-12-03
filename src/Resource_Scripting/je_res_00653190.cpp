// Function: je_res_00653190
// Address:  0x00653190 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:07.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00653190
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (VA 0x00653190, 91 bytes, 0 stack args, returns int64_t in EDX:EAX) that queries a high-resolution microsecond timestamp from a timer object. Struct layout on this (ECX -> ESI): +0x00 int32_t m_bUseQPC (1 enables QueryPerformanceCounter); +0x04 int32_t m_bUseDouble (1 enables floating-point division); +0x08..+0x0F unreferenced 8-byte padding/base; +0x10 int64_t m_nDivisor; +0x18 double m_dDivisor. ABI/codegen: reserves 8 bytes on stack for LARGE_INTEGER counter ([esp+0x4]). When m_bUseQPC == 1, calls KERNEL32.dll!QueryPerformanceCounter(&counter), then either converts counter.QuadPart via fild/fdiv [esi+0x18] and __ftol2 (je_crt_006b32a0) when m_bUseDouble == 1, or performs signed 64-bit division via _alldiv (je_crt_006b28e0) against m_nDivisor. When m_bUseQPC != 1, calls KERNEL32.dll!GetTickCount() and scales milliseconds to microseconds via UInt32x32To64(GetTickCount(), 1000), emitting mov edx, 0x3e8; mul edx. Edge cases: m_nDivisor == 0 traps in _alldiv when integer division is active, and GetTickCount wraps every 2^32 ms (~49.7 days).
 */

#include "je_common.h"
#include <windows.h>

struct Timer {
    int32_t m_bUseQPC;
    int32_t m_bUseDouble;
    int64_t m_nBase;
    int64_t m_nDivisor;
    double m_dDivisor;

    int64_t sub_00653190();
};

int64_t Timer::sub_00653190() {
    if (m_bUseQPC == 1) {
        LARGE_INTEGER counter;
        QueryPerformanceCounter(&counter);
        if (m_bUseDouble == 1) {
            return static_cast<int64_t>(counter.QuadPart / m_dDivisor);
        }
        return counter.QuadPart / m_nDivisor;
    }
    return static_cast<int64_t>(UInt32x32To64(GetTickCount(), 1000));
}
