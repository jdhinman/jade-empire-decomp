// Function: je_render_004a5880
// Address:  0x004a5880 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:56:23.071Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5880
/*
 * Notes:
 * CWorldTimer::Convert scales a 64-bit performance-counter delta by 1000, divides by the timer period at +0x38, and splits the result into a whole-unit counter and a remainder. The quotient is added to the base counter at +0x2c and stored through the first output pointer; the remainder is added to the base remainder at +0x30 and stored through the second. If the 32-bit remainder sum is greater than 0xffffffff minus the period, the routine subtracts one from the high counter, adds the period back onto the remainder, and if the remainder is still at least one period it carries one unit back and subtracts the period. GetWorldTime, CacheWorldTime, and the seconds/millis/units queries all call this conversion when the cached flag is clear, so editing the period or the base pair changes every world-time readout that depends on this timer.
 */

class CWorldTimer {
public:
    char pad0[0x2c];
    unsigned m_nBaseLo;
    unsigned m_nBaseHi;
    char pad1[4];
    unsigned m_nPeriod;
    void Convert(__int64 nTicks, unsigned* pHi, unsigned* pLo);
};
void CWorldTimer::Convert(__int64 nTicks, unsigned* pHi, unsigned* pLo) {
    unsigned __int64 nScaled = (unsigned __int64)nTicks * 1000;
    unsigned __int64 nDiv = nScaled / m_nPeriod;
    unsigned nRem = (unsigned)(nScaled % m_nPeriod);
    *pHi = m_nBaseLo + (unsigned)nDiv;
    *pLo = m_nBaseHi + nRem;
    if (*pLo > (0xffffffffu - m_nPeriod)) {
        *pHi -= 1;
        *pLo += m_nPeriod;
        if (*pLo >= m_nPeriod) {
            *pHi += 1;
            *pLo -= m_nPeriod;
        }
    }
}
