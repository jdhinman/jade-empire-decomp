// Function: je_game_004e2a30
// Address:  0x004e2a30 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:13:49.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2a30
/*
 * Notes:
 * CCombatMetricTracker::UpdatePeakValue updates a float maximum/high-water-mark field at offset +0x0C whenever the incoming float value is strictly greater than the currently stored value.
 * 
 * Subsystem & Parameters:
 * - Part of the gameplay / combat tracking subsystem (__thiscall, cleans 4 bytes via ret 0x4).
 * - Takes float fValue ([esp+0x4]); returns void.
 * 
 * Key Struct Layout & Offsets:
 * - +0x0C: m_fPeakValue (32-bit IEEE 754 float).
 * 
 * Algorithm & Side Effects:
 * - Compares m_fPeakValue against fValue on the x87 FPU stack. If m_fPeakValue < fValue, copies the raw 32-bit float from [esp+0x4] into [ecx+0x0C] using integer mov instructions; otherwise leaves m_fPeakValue unchanged (including NaN inputs, which fail the strict < test).
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), if (m_fPeakValue < fValue) emits fld [ecx+0xC]; fcomp [esp+0x4]; fnstsw ax; test ah, 0x5; jp <skip> followed by an integer mov transfer of the float parameter, matching all 8 instructions identically.
 */

class CCombatMetricTracker {
public:
    unsigned char m_pad00[0xC];
    float m_fPeakValue;

    void UpdatePeakValue(float fValue);
};

void CCombatMetricTracker::UpdatePeakValue(float fValue)
{
    if (m_fPeakValue < fValue)
    {
        m_fPeakValue = fValue;
    }
}
