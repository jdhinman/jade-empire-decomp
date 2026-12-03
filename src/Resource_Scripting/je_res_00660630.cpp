// Function: je_res_00660630
// Address:  0x00660630 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:18.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660630
/*
 * Notes:
 * Getter member function in Resource_Scripting.cpp (VA 0x00660630, 4 bytes) using the 32-bit x86 MSVC .NET 2003 __thiscall calling convention (implicit this pointer in ECX, no stack parameters, plain ret). It reads and returns the 32-bit unsigned integer or pointer field located at offset 0x18 of the owning ResourceScriptObject instance into EAX. Called from multiple BioWare Aurora/Odyssey engine subsystems including resource scripting and game logic (e.g., je_game_004ad2d0, je_crt_005012e0, je_res_0065c070, je_game_0065f8f0, je_game_0065fa80, je_game_00693590). Under VC7.1 /O2 /Ob2 /Oy, an out-of-line const member accessor compiles directly to mov eax, DWORD PTR [ecx+0x18]; ret with zero prologue overhead.
 */

#include "je_common.h"

struct ResourceScriptObject {
    uint8_t pad00[0x18];
    uint32_t m_value;

    uint32_t sub_00660630() const;
};

uint32_t ResourceScriptObject::sub_00660630() const {
    return m_value;
}
