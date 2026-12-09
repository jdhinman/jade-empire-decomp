// Function: je_game_004e65c0
// Address:  0x004e65c0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:25.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e65c0
/*
 * Notes:
 * CGameLogic::je_game_004e65c0 (VA 0x004e65c0, 114 bytes) is a frameless stat-delta applier. Calling convention is __thiscall: the object pointer arrives in ECX, nKind in [esp+4], nAmount in [esp+8]; there is no prologue, no stack allocation and no epilogue beyond the shared tail jump. nKind is first narrowed by subtracting 4, 1, 1, so the three handled values are the contiguous range 4..6. Each case adds nAmount to a different int32 counter inside the object: 4 -> this+0x93c, 5 -> this+0x940, 6 -> this+0x944, and each also picks a small result code (0, 2 and 1 respectively, deliberately not in case order). All three case bodies jump into one shared MSVC 2003 float-to-int conversion sequence: fild of the nAmount stack slot, fnstcw/fldcw round trip through a scratch word slot with "or ah,0xc" forcing truncation, fmul against the single-precision constant 10.0f stored at 0x6e2514, then fistp back into the same [esp+8] slot. The default arm assigns the code straight from nKind and jumps past the scaling, so forwarding is unscaled while handled kinds are scaled by ten. Every path converges on one merged tail-call tail: "mov [esp+4],edx ; jmp 0x4ce5c0" rewrites the first stack argument with the code and jumps to the sibling helper DispatchDelta(code, amount), which reuses ECX unchanged, so the helper is a method of the same object. Because both the case bodies and the default arm end in a tail jump with identical stack shape, the compiler shares a single call site instead of emitting three duplicated calls; the default arm still executes the redundant argument store because it lands there too. Practical modding notes: the three counters are adjacent 32-bit fields near the end of a large object, so patching one accumulator value also affects whatever reads 0x93c/0x940/0x944 directly; the 10.0f constant is a global in .rdata, so changing the scale factor means patching that dword rather than the code. The x87 truncation idiom means negative amounts truncate toward zero, not toward negative infinity. Ground-truth bytes match only with the /G7 (Pentium 4 tuning) pass: the default pass lays the switch blocks out differently and scores 23.33%, so do not judge a candidate here by a default-only build.
 */

#include "je_common.h"

class CGameLogic {
public:
    uint8_t pad_000[0x93c];
    int32_t m_nField93c;
    int32_t m_nField940;
    int32_t m_nField944;

    int32_t DispatchDelta(int32_t nCode, int32_t nAmount);
    int32_t je_game_004e65c0(int32_t nKind, int32_t nAmount);
};

int32_t CGameLogic::je_game_004e65c0(int32_t nKind, int32_t nAmount)
{
    int32_t nCode;

    switch (nKind) {
    case 4:
        m_nField93c += nAmount;
        nCode = 0;
        break;
    case 5:
        m_nField940 += nAmount;
        nCode = 2;
        break;
    case 6:
        m_nField944 += nAmount;
        nCode = 1;
        break;
    default:
        nCode = nKind;
        goto done;
    }
    nAmount = (int32_t)(nAmount * 10.0f);
done:
    return DispatchDelta(nCode, nAmount);
}
