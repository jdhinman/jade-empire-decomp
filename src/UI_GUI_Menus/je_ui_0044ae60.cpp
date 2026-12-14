// Function: je_ui_0044ae60
// Address:  0x0044ae60 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:48.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044ae60
/*
 * Notes:
 * CGuiTimerControl::ResetTimer resets the timing and state fields of a UI timer control back to their initial defaults. Using the __thiscall convention with zero stack parameters (ret), it clears m_nElapsed (+0x04), m_nState (+0x0C), m_nActive (+0x00), and m_nLastTick (+0x78) to 0, while setting m_nIntervalMs (+0x08) to 200 (0xC8).
 * 
 * The fields between +0x10 and +0x77 are left untouched, and no callbacks or events are triggered by the reset.
 * 
 * Under MSVC 7.1 /O2, writing the five fields in the order m_nElapsed, m_nIntervalMs = 200, m_nState, m_nActive, m_nLastTick loads 0 into eax once via xor eax, eax and emits the exact 7-instruction sequence matching all 21 bytes.
 */

class CGuiTimerControl {
public:
    int m_nActive;
    int m_nElapsed;
    int m_nIntervalMs;
    int m_nState;
    unsigned char m_pad10[0x68];
    int m_nLastTick;

    void ResetTimer();
};

void CGuiTimerControl::ResetTimer() {
    m_nElapsed = 0;
    m_nIntervalMs = 200;
    m_nState = 0;
    m_nActive = 0;
    m_nLastTick = 0;
}
