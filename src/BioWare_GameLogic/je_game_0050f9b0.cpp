// Function: je_game_0050f9b0
// Address:  0x0050f9b0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:53.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f9b0
/*
 * Notes:
 * CGameObj::sub_0050f9b0 (VA 0x0050f9b0, 78 bytes, BioWare_GameLogic.cpp) is a __thiscall setter that stores a 32-bit value dereferenced from its second parameter (pVal) into a 4-element uint32_t array at offset 0xb0 (m_arr[4], bytes 0xb0..0xbf) of this. ABI: this arrives in ECX (saved to EDI), idx (int32_t) at [esp+0x4], and pVal (const uint32_t*) at [esp+0x8], with callee cleanup ret 0x8. Bounds check: if idx < 0 || idx >= 4, it reports an assertion via g_pGlobalState->m_pLog->Report(0x18e, "BioWare_GameLogic.cpp", 0), dereferencing the global pointer at +0x8 into ECX and calling je_res_006531f0 with line 0x18e (398), string literal, and 0. Under MSVC 2003 /O2, the compiler tail-duplicates the indexed write and epilogue across both control-flow paths. Edge case: if idx is out of bounds (< 0 or >= 4) and Report returns, execution still falls through and performs the indexed write past m_arr.
 */

#include "je_common.h"

struct CAssertLog {
    void Report(int32_t line, const char* msg, int32_t flags);
};

struct CGlobalState {
    uint8_t pad[8];
    CAssertLog* m_pLog;
};

extern CGlobalState* g_pGlobalState;

struct CGameObj {
    uint8_t pad_00[0xb0];
    uint32_t m_arr[4];

    void sub_0050f9b0(int32_t idx, const uint32_t* pVal);
};

void CGameObj::sub_0050f9b0(int32_t idx, const uint32_t* pVal) {
    if (idx < 0 || idx >= 4) {
        g_pGlobalState->m_pLog->Report(0x18e, "BioWare_GameLogic.cpp", 0);
    }
    m_arr[idx] = *pVal;
}
