// Function: je_game_005914c0
// Address:  0x005914c0 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:31.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005914c0
/*
 * Notes:
 * Purpose: CGameLogicController::sub_005914c0 (BioWare_GameLogic.cpp, 158 bytes) constructs a 12-byte stack-allocated RAII parameter object (CUpdateParam, ctor je_crt_00653650, dtor je_render_005a1a50) from its int32_t argument and dispatches it to member channel objects via je_crt_00529280. Channels at +0x120c and +0x13fc are always updated, whereas channels at +0xe2c and +0x101c are only updated when value > m_threshold.
 * 
 * Struct offsets on this:
 * - +0x0e2c: m_channel0 (CUpdateChannel, 0x1f0-byte stride to next channel)
 * - +0x101c: m_channel1 (CUpdateChannel, +0x1f0 from m_channel0)
 * - +0x120c: m_channel2 (CUpdateChannel, +0x1f0 from m_channel1)
 * - +0x13fc: m_channel3 (CUpdateChannel, +0x1f0 from m_channel2; 0x88 bytes before m_threshold)
 * - +0x1484: m_threshold (int32_t signed comparison threshold)
 * 
 * ABI & Codegen: Standard MSVC .NET 2003 (cl 13.10.3077) __thiscall (ret 0x4) under /O2 /Ob2 /Oi /Oy /GS /EHsc. The 12-byte local CUpdateParam with an out-of-line destructor triggers automatic /EHsc fs:0x0 SEH frame setup, sub esp, 0xc allocation, EH state 0 after construction, and state -1 before destruction. Passing const CUpdateParam& emits identical lea/push sequences and register reuse across all four Apply calls.
 * 
 * Edge cases: The threshold check uses signed cmp/jle, so equality (value == m_threshold) and negative values below m_threshold skip m_channel0 and m_channel1. If any Apply call throws, the SEH unwind handler destroys CUpdateParam cleanly.
 */

#include "je_common.h"

struct CUpdateParam {
    uint32_t m_data[3];
    CUpdateParam(int32_t value);
    ~CUpdateParam();
};

struct CUpdateChannel {
    uint8_t m_state[0x88];
    void Apply(const CUpdateParam& param);
};

struct CGameLogicController {
    uint8_t m_pad0[0xe2c];
    CUpdateChannel m_channel0;
    uint8_t m_pad1[0x168];
    CUpdateChannel m_channel1;
    uint8_t m_pad2[0x168];
    CUpdateChannel m_channel2;
    uint8_t m_pad3[0x168];
    CUpdateChannel m_channel3;
    int32_t m_threshold;

    void sub_005914c0(int32_t value);
};

void CGameLogicController::sub_005914c0(int32_t value) {
    CUpdateParam param(value);
    m_channel2.Apply(param);
    m_channel3.Apply(param);
    if (value > m_threshold) {
        m_channel0.Apply(param);
        m_channel1.Apply(param);
    }
}
