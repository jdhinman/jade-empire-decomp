// Function: je_crt_0065e600
// Address:  0x0065e600 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:24.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e600
/*
 * Notes:
 * Simple 32-bit getter method in Engine_Runtime_CRT.cpp (VA 0x0065e600, 4 bytes) using MSVC 2003 __thiscall calling convention (object pointer passed in ECX, zero stack arguments, plain ret). Reads and returns the 32-bit unsigned integer (or pointer-sized handle/status field) stored at offset +0x2C of the target object into EAX. Called across renderer and resource subsystems (je_render_00402dd0, je_res_00659a70, je_res_00697e60, je_res_0069b1d0, je_crt_006426f0, je_crt_00695600), indicating a shared base or resource handle accessor. Under cl.exe 13.10.3077 with /O2 /Oy, a const non-static member function returning a uint32_t at offset 0x2C compiles directly to mov eax, DWORD PTR [ecx+0x2c] followed by ret with no frame pointer setup.
 */

#include "je_common.h"

struct RuntimeResourceHandle {
    uint8_t pad00[0x2c];
    uint32_t m_value;

    uint32_t sub_0065e600() const;
};

uint32_t RuntimeResourceHandle::sub_0065e600() const {
    return m_value;
}
