// Function: je_crt_004388d0
// Address:  0x004388d0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:10.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004388d0
/*
 * Notes:
 * Purpose: Evaluates and optionally resets a runtime state machine linked to a sub-object. If the sub-object pointer at this+0x4 (m_pSub) is non-null and calling its __thiscall helper je_game_004b81f0(6) == 1 or je_game_004b81f0(7) == 1, the function clears both m_pSub+0x5c0 and this+0xc4 to 0. It then returns 1 if m_pSub+0x5c0 > 0 and this+0xc4 == 5, or 0 otherwise.
 * Struct Offsets: Outer class CRuntimeObj has m_pSub at +0x04 and uint32_t m_nState at +0xc4. Inner struct CSubObj has uint32_t m_nCount at +0x5c0.
 * ABI & Codegen Rationale: Declared as a non-static C++ member function so MSVC 2003 emits __thiscall (this in ECX, saved to ESI, 0 stack args, plain ret). Declaring CheckFlag(int) as a non-static member on CSubObj emits __thiscall calls with ECX=m_pSub and callee stack cleanup. Typing m_nCount as unsigned uint32_t produces cmp [ecx+0x5c0], 0 followed by unsigned jbe, and the explicit if (...) return 1; return 0; matches the mov eax, 1 / xor eax, eax epilogues.
 * Edge Cases: Short-circuit OR skips the CheckFlag(7) call when CheckFlag(6) returns 1. Notably, the trailing m_pSub->m_nCount > 0 check does not re-check m_pSub for NULL, matching the original binary behavior where a NULL m_pSub after skipping the first branch would dereference [0x5c0].
 */

#include "je_common.h"

struct CSubObj {
    uint8_t pad_000[0x5c0];
    uint32_t m_nCount;
    int CheckFlag(int nFlag);
};

class CRuntimeObj {
public:
    uint32_t m_nType;
    CSubObj* m_pSub;
    uint8_t pad_008[0xbc];
    uint32_t m_nState;

    int sub_004388d0();
};

int CRuntimeObj::sub_004388d0() {
    if (m_pSub != 0 && (m_pSub->CheckFlag(6) == 1 || m_pSub->CheckFlag(7) == 1)) {
        m_pSub->m_nCount = 0;
        m_nState = 0;
    }
    if (m_pSub->m_nCount > 0 && m_nState == 5) {
        return 1;
    }
    return 0;
}
