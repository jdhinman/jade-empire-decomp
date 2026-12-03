// Function: je_game_004608c0
// Address:  0x004608c0 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:41.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004608c0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall member function (VA 0x004608C0, 88 bytes, ret 0x4) invoked from je_game_004ad6f0. It takes one unused 32-bit stack argument (requiring callee cleanup ret 0x4) and invokes je_anim_0045f240 (a zero-argument __thiscall method on a 24-byte/0x18 animation subobject) nine times: first on the subobject at offset +0x00 (this/esi), then across eight 0x18-byte entries at offsets +0x34, +0x4C, +0x64, +0x7C, +0x94, +0xAC, +0xC4, and +0xDC (spanning +0x34..+0xF3). ABI/codegen rationale: saving this in esi preserves ECX across calls, while explicit unrolled calls channels[0]..channels[7] avoid the loop counter (edi + dec/jne) emitted by MSVC .NET 2003 /O2 for a for-loop. Edge cases: no null checks or SEH frames are generated; this must point to a valid object of at least 0xF4 bytes.
 */

#include "je_common.h"

struct AnimChannel {
    uint32_t fields[6];
    void Reset();
};

struct GameLogicAnimSet {
    AnimChannel baseChannel;
    uint8_t pad_18[0x1c];
    AnimChannel channels[8];

    void sub_004608c0(int32_t unused);
};

void GameLogicAnimSet::sub_004608c0(int32_t unused) {
    baseChannel.Reset();
    channels[0].Reset();
    channels[1].Reset();
    channels[2].Reset();
    channels[3].Reset();
    channels[4].Reset();
    channels[5].Reset();
    channels[6].Reset();
    channels[7].Reset();
}
