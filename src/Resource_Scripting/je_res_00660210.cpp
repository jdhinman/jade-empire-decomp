// Function: je_res_00660210
// Address:  0x00660210 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:32.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660210
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall class constructor (VA 0x00660210, 186 bytes, returns `this` in EAX) for an 80-byte (`0x50`) scripting/resource management object. Layout: ten 32-bit scalar/pointer fields zeroed at offsets `+0x00`, `+0x04`, `+0x08`, `+0x0C`, `+0x10`, `+0x14`, `+0x18`, `+0x1C`, `+0x20`, and `+0x28`, plus a signed sentinel initialized to `-1` (`0xFFFFFFFF`) at `+0x24`; two 12-byte non-trivial member subobjects at `+0x2C` and `+0x38` default-constructed via `je_crt_00653480`; an untouched 4-byte slot at `+0x44`; and two trailing 32-bit fields zeroed at `+0x48` and `+0x4C` after assigning a default string/path to the `+0x2C` member via `je_crt_006537b0`. Under MSVC .NET 2003 `/EHsc`, the constructor installs an `fs:0x0` SEH frame, spills `this` to `[esp+0x0C]` for unwind funclets, and advances the EH state from `-1` to `0` after constructing `+0x2C` and to `1` (via a 1-byte store) after constructing `+0x38` so both members are destroyed if `je_crt_006537b0` throws. Finally, it populates a global 256-entry `uint32_t` IEEE 802.3 CRC-32 lookup table using reflected polynomial `0xEDB88320`. Writing the inner 8-iteration bit loop as `do { ... } while (--j)` prevents MSVC 2003 `/O2` from unrolling it, causing `ecx` to hold the inner counter and `edi` (already zeroed) to serve as the outer `0..0xFF` index. Edge cases: constructing multiple instances unconditionally recomputes the shared CRC-32 table (not thread-safe if constructed concurrently), and any exception inside `je_crt_006537b0` safely unwinds both `+0x38` and `+0x2C`.
 */

#include "je_common.h"

struct ScriptString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ScriptString();
    ~ScriptString();
    void Assign(const char *str);
};

extern const char g_szDefaultScriptDir[];
extern uint32_t g_crcTable[256];

struct sub_00660210 {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    int32_t m_nField24;
    uint32_t m_nField28;
    ScriptString m_strField2C;
    ScriptString m_strField38;
    uint32_t m_nField44;
    uint32_t m_nField48;
    uint32_t m_nField4C;

    sub_00660210();
};

sub_00660210::sub_00660210() {
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField00 = 0;
    m_nField14 = 0;
    m_nField04 = 0;
    m_nField10 = 0;
    m_nField18 = 0;
    m_nField1C = 0;
    m_nField20 = 0;
    m_nField24 = -1;
    m_nField28 = 0;
    m_strField2C.Assign(g_szDefaultScriptDir);
    m_nField48 = 0;
    m_nField4C = 0;
    for (uint32_t i = 0; i <= 0xff; ++i) {
        uint32_t crc = i;
        int j = 8;
        do {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xedb88320;
            } else {
                crc >>= 1;
            }
        } while (--j);
        g_crcTable[i] = crc;
    }
}
