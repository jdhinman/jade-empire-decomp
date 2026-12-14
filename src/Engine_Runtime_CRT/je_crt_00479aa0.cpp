// Function: je_crt_00479aa0
// Address:  0x00479aa0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:06:41.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479aa0
/*
 * Notes:
 * Subsystem & Role:
 * CExoTimerCounter::SubtractClamped() is a saturating decrement helper in Engine_Runtime_CRT.cpp. It subtracts a signed delta from a remaining count/timer field at offset +0x9c and clamps the result to zero if the subtraction would reach or drop below zero.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 1 stack argument int nDelta at [esp+0x4], callee cleans 4 bytes via ret 0x4, void return).
 * - CExoTimerCounter layout:
 *   - +0x9c: int m_nRemaining (signed 32-bit counter/timer value).
 * 
 * Algorithm & Side Effects:
 * Compares this->m_nRemaining (+0x9c) against nDelta using a signed greater-than test. If m_nRemaining > nDelta, stores m_nRemaining - nDelta back into [this+0x9c]; otherwise stores 0 into [this+0x9c]. No other fields are modified.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads m_nRemaining into EAX and nDelta into EDX, branches via cmp eax, edx; jle to the zero-store path, performs sub eax, edx; mov [ecx+0x9c], eax on the fallthrough path, and duplicates ret 0x4 at the end of both branches to avoid an unconditional jump.
 */

class CExoTimerCounter {
public:
    void SubtractClamped(int nDelta);

    unsigned char m_pad00[0x9c];
    int m_nRemaining;
};

void CExoTimerCounter::SubtractClamped(int nDelta) {
    if (m_nRemaining > nDelta) {
        m_nRemaining -= nDelta;
    } else {
        m_nRemaining = 0;
    }
}
