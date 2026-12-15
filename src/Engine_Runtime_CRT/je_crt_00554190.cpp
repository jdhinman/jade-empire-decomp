// Function: je_crt_00554190
// Address:  0x00554190 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:14:49.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554190
/*
 * Notes:
 * Role & Subsystem:
 * CGuiFadePanel::FadeIn resets an embedded UI interpolator to zero and begins transitioning it toward the panel's configured visible target value over fDuration seconds (Engine_Runtime_CRT.cpp, called by HUD/UI panel controllers at VA 0x0040a760 and 0x00569940), optionally arming an auto-hide display timer.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CGuiFadePanel containing:
 *   - +0x74: float m_fDisplayTimer (display/auto-hide countdown timer)
 *   - +0xd4: CGuiIntInterpolator m_cValueInterpolator (embedded UI interpolator/tween component)
 *   - +0x16c: int m_nVisibleValue (cached target integer/color/alpha value for the visible state)
 * - fDuration (float, [esp+0x4]): Transition duration in seconds.
 * - bResetTimer (int, [esp+0x8]): Non-zero flag enabling the display timer update.
 * 
 * Algorithm & Side Effects:
 * Snapshots m_nVisibleValue (+0x16c) into a local integer, resets m_cValueInterpolator (+0xd4) via SetTargetValue(0, 0.0f) (VA 0x0051f920), and then schedules SetTargetValue(nTargetValue, fDuration). If bResetTimer is non-zero, stores fDuration + 1.0f into m_fDisplayTimer (+0x74).
 * 
 * Edge Cases & Codegen:
 * When bResetTimer is 0, m_fDisplayTimer is left unchanged. Compiled under MSVC 2003 (/O2) as __thiscall (ret 0x8) preserving ebx/esi/edi; holding nTargetValue as an int keeps it in EBX across the first call while fDuration + 1.0f uses x87 fld/fadd/fstp.
 */

class CGuiIntInterpolator {
public:
    void SetTargetValue(int nValue, float fDuration);
};

class CGuiFadePanel {
public:
    unsigned char m_pad00[0x74];
    float m_fDisplayTimer;
    unsigned char m_pad78[0x5c];
    CGuiIntInterpolator m_cValueInterpolator;
    unsigned char m_padD5[0x97];
    int m_nVisibleValue;

    void FadeIn(float fDuration, int bResetTimer);
};

void CGuiFadePanel::FadeIn(float fDuration, int bResetTimer) {
    int nTargetValue = m_nVisibleValue;
    m_cValueInterpolator.SetTargetValue(0, 0.0f);
    m_cValueInterpolator.SetTargetValue(nTargetValue, fDuration);
    if (bResetTimer) {
        m_fDisplayTimer = fDuration + 1.0f;
    }
}
