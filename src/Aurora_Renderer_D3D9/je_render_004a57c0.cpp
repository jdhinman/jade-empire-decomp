// Function: je_render_004a57c0
// Address:  0x004a57c0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:59.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a57c0
/*
 * Notes:
 * Purpose: Converts a four-part time value (hours, minutes, seconds, milliseconds) into total 32-bit milliseconds using the object's configurable minutes-per-hour scale factor. Struct layout: offset 0x34 holds a 1-byte unsigned field (m_nMinutesPerHour, zero-extended via movzx) that scales the hours argument before multiplying by 60,000 ms/min. ABI and codegen: Compiled as an MSVC .NET 2003 __thiscall member function taking four uint32_t stack parameters and cleaning 16 bytes on return (ret 0x10). Unsigned comparisons emit ja branches for hours <= 10000 (0x2710), minutes <= 59 (0x3b), and seconds <= 59 (0x3b). The ternary initialization produces the exact jmp/xor eax,eax split, and /O2 strength-reduces seconds * 1000 into ((x << 6) - x) * 2 - x scaled by 8 in lea while tail-duplicating the final addition of ms across both paths. Edge cases: Out-of-range hours (> 10000), minutes (> 59), or seconds (> 59) silently contribute 0 instead of clamping, whereas ms is added unconditionally and 32-bit arithmetic wraps on overflow.
 */

#include "je_common.h"

class CExoTime {
public:
    uint8_t pad[0x34];
    uint8_t m_nMinutesPerHour;

    uint32_t sub_004a57c0(uint32_t hours, uint32_t minutes, uint32_t seconds, uint32_t ms);
};

uint32_t CExoTime::sub_004a57c0(uint32_t hours, uint32_t minutes, uint32_t seconds, uint32_t ms) {
    uint32_t total = (hours <= 10000) ? (uint32_t)m_nMinutesPerHour * hours * 60000 : 0;
    if (minutes <= 59) {
        total += minutes * 60000;
    }
    if (seconds <= 59) {
        total += seconds * 1000;
    }
    return total + ms;
}
