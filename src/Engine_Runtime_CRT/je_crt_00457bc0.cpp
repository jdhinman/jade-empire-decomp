// Function: je_crt_00457bc0
// Address:  0x00457bc0 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:56:01.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457bc0
/*
 * Notes:
 * ### Overview
 * `sub_00457bc0` (`CSettings::CSettings`) is the constructor for a game/UI settings object (instantiated from `sub_0040ac40`, `sub_00571fe0`, and `sub_00572c40`). It initializes its name string, resource reference, a 10-slot table of string pointers at `+0x68`, loads persisted configuration values, and validates a float multiplier at `+0xAC`.
 * 
 * ### Initialization Details
 * - `0x00..0x0B`: `m_s00` (`CString0C`, EH `trylevel 0`), assigned a default string literal via `sub_006537b0`.
 * - `0x0C..0x1B`: `m_res0C` (`CResRefEx`, constructed by `sub_00654d20`), assigned via by-value `operator=(const char*)` (`sub_00655210`).
 * - `0x1C`, `0x20`: `m_n1C = 1`, `m_n20 = 0`.
 * - `0x68..0x8F`: 10-element `const char*` array zero-initialized via `memset`, then slots `0..7` populated with constant string literals (slots `8..9` remain null).
 * - Calls two member load/sync routines (`sub_004578a0` and its companion), then validates `m_fAC` (`+0xAC`): if `m_fAC > 3.0f || m_fAC < 0.1f`, resets `m_fAC = 1.0f`.
 * 
 * ### Modding Notes
 * - The float setting at `+0xAC` (e.g., mouse sensitivity or camera speed) is strictly clamped to `[0.1f, 3.0f]` on startup; out-of-range INI values silently revert to `1.0f`.
 */

#include "je_common.h"
#include <string.h>

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
    CString0C& operator=(const char* s);
};

struct CResRefEx : public CResRef {
    CResRefEx();
    CResRefEx operator=(const char* s);
};

class CSettings {
public:
    CString0C m_s00;
    CResRefEx m_res0C;
    int32_t m_n1C;
    int32_t m_n20;
    uint8_t m_pad24[0x44];
    const char* m_sNames[10];
    uint8_t m_pad90[0x1c];
    float m_fAC;

    CSettings();
    void Load1();
    void Load2();
};

CSettings::CSettings() {
    memset(m_sNames, 0, sizeof(m_sNames));
    m_s00 = "default";
    m_n20 = 0;
    m_sNames[0] = "n0";
    m_sNames[1] = "n1";
    m_sNames[2] = "n2";
    m_sNames[3] = "n3";
    m_sNames[5] = "n5";
    m_sNames[4] = "n4";
    m_sNames[6] = "n6";
    m_sNames[7] = "n7";
    m_n1C = 1;
    m_res0C = "resref";
    Load1();
    Load2();
    if (m_fAC > 3.0f || m_fAC < 0.1f) {
        m_fAC = 1.0f;
    }
}
