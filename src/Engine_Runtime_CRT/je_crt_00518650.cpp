// Function: je_crt_00518650
// Address:  0x00518650 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:40:24.086Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518650
/*
 * Notes:
 * CSpreadOffsetController::UpdateSpreadOffset (0x00518650, 116 B) in Engine_Runtime_CRT.cpp cycles a floating-point horizontal/angular spread offset across 5 discrete lanes (-20.0f, -10.0f, 0.0f, 10.0f, 20.0f) when spread is enabled, or resets it to 0.0f when disabled.
 * 
 * Parameters & Key State:
 * - this (ECX): CSpreadOffsetController* (+0x10 float m_fHorizontalOffset).
 * - bEnableSpread (int, [esp+4]): when 0, clears m_fHorizontalOffset to 0.0f and returns without advancing the global cycle counter; when non-zero, assigns the next spread offset.
 * - g_nOffsetCycleIndex (int, 0x0076caf8): shared cyclic counter ranging over 0..4.
 * 
 * Algorithm & Side Effects:
 * - If bEnableSpread == 0, stores 0.0f into +0x10 and returns immediately.
 * - Otherwise switches on g_nOffsetCycleIndex via a 5-entry direct jump table (0x005186b0): case 0 -> 0.0f, case 1 -> -10.0f, case 2 -> 10.0f, case 3 -> -20.0f, case 4 -> 20.0f (so successive invocations alternate outward from center: 0, -10, +10, -20, +20).
 * - Advances g_nOffsetCycleIndex = (g_nOffsetCycleIndex + 1) % 5 using signed 32-bit idiv by 5.
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing the switch cases in source order 3 (-20.0f), 1 (-10.0f), 0 (0.0f), 2 (10.0f), 4 (20.0f) emits the exact 5 case blocks and direct 5-entry jump table while reusing eax=0 for both the bEnableSpread==0 and case 0 stores across all 25 instructions.
 * - Modders tuning floating combat text or projectile spread spacing can patch the 4 float constants (-20, -10, +10, +20) or adjust the modulus 5 cycle length.
 */

extern int g_nOffsetCycleIndex;

class CSpreadOffsetController {
public:
    unsigned char m_pad00[0x10];
    float m_fHorizontalOffset;

    void UpdateSpreadOffset(int bEnableSpread);
};

void CSpreadOffsetController::UpdateSpreadOffset(int bEnableSpread) {
    if (bEnableSpread == 0) {
        m_fHorizontalOffset = 0.0f;
        return;
    }

    switch (g_nOffsetCycleIndex) {
    case 3:
        m_fHorizontalOffset = -20.0f;
        break;
    case 1:
        m_fHorizontalOffset = -10.0f;
        break;
    case 0:
        m_fHorizontalOffset = 0.0f;
        break;
    case 2:
        m_fHorizontalOffset = 10.0f;
        break;
    case 4:
        m_fHorizontalOffset = 20.0f;
        break;
    }

    g_nOffsetCycleIndex = (g_nOffsetCycleIndex + 1) % 5;
}
