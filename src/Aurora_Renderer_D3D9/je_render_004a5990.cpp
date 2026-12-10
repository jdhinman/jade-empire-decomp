// Function: je_render_004a5990
// Address:  0x004a5990 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:05.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5990
/*
 * Notes:
 * CFrameTimer::Pause freezes an active high-resolution timer when its state flag m_bRunning (+0x20) equals 1, computing remaining time units and capturing the pause timestamp. It multiplies the 64-bit m_nElapsedTicks (+0x08) by 1000 via _allmul and divides/modulos the product by the zero-extended 32-bit frequency m_nFrequency (+0x38) using MSVC 7.1's combined 64-bit signed division/remainder helper _alldvrm. It subtracts the low 32-bit quotient from m_nTotalSeconds (+0x24) into m_nRemainSeconds (+0x2c) and the low 32-bit remainder from m_nTotalMillis (+0x28) into m_nRemainMillis (+0x30), records the current 64-bit clock value from g_pEngineGlobals->m_pClock->GetCounter() into m_nPausedAt (+0x10), and clears m_bRunning to 0.
 */

struct CHighResClock {
    __int64 GetCounter();
};

struct CEngineGlobals {
    unsigned int m_pad00;
    CHighResClock* m_pClock;
};

extern CEngineGlobals* g_pEngineGlobals;

struct CFrameTimer {
    unsigned int m_pad00[2];
    __int64 m_nElapsedTicks;
    __int64 m_nPausedAt;
    unsigned int m_pad18[2];
    int m_bRunning;
    int m_nTotalSeconds;
    int m_nTotalMillis;
    int m_nRemainSeconds;
    int m_nRemainMillis;
    unsigned int m_pad34;
    unsigned int m_nFrequency;

    void Pause();
};

void CFrameTimer::Pause() {
    if (m_bRunning == 1) {
        __int64 nScaled = m_nElapsedTicks * 1000;
        __int64 nFreq = m_nFrequency;
        int nQuot = (int)(nScaled / nFreq);
        int nRem = (int)(nScaled % nFreq);
        m_nRemainSeconds = m_nTotalSeconds - nQuot;
        m_nRemainMillis = m_nTotalMillis - nRem;
        m_nPausedAt = g_pEngineGlobals->m_pClock->GetCounter();
        m_bRunning = 0;
    }
}
