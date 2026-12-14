// Function: je_game_005436a0
// Address:  0x005436a0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:12.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005436a0
/*
 * Notes:
 * Subsystem & Role:
 * UI tooltip/notification timer starter CPanelTooltip::StartDelayTimer in BioWare_GameLogic.cpp. Configures a 1500-millisecond (0x5DC) delay duration at offset +0x2D78 and records the current Win32 system tick count from KERNEL32.dll!GetTickCount() into offset +0x2D7C.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelTooltip* containing:
 *   - +0x2D78: uint32_t m_nDelayDurationMs set to 1500 (0x5DC).
 *   - +0x2D7C: uint32_t m_nStartTickMs set to GetTickCount().
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and stores 0x5DC (1500 ms) into m_nDelayDurationMs (+0x2D78).
 * 2. Calls KERNEL32.dll!GetTickCount() (0x006E11CC), stores the returned tick count into m_nStartTickMs (+0x2D7C), restores ESI, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 Win32 dllimport call sequence cleanly with zero stack delta.
 */

#include <windows.h>

class CPanelTooltip {
public:
    unsigned char m_pad00[0x2d78];
    uint32_t m_nDelayDurationMs;
    uint32_t m_nStartTickMs;

    void StartDelayTimer();
};

void CPanelTooltip::StartDelayTimer() {
    m_nDelayDurationMs = 1500;
    m_nStartTickMs = GetTickCount();
}
