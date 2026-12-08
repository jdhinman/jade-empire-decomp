// Function: je_game_004ae050
// Address:  0x004ae050 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:39.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae050
/*
 * Notes:
 * Purpose: publish a four-word snapshot out of a large BioWare_GameLogic object. It reads four contiguous 32-bit fields starting at this+0x19c (offsets +0x19c, +0x1a0, +0x1a4, +0x1a8) and writes them, in that order, through four caller-provided int pointers. It returns nothing, validates nothing, and makes no calls, so it is a pure read path — safe to call from script bindings, save serialization and UI readouts without side effects. Calling convention is __thiscall: the object lands in ecx, the four destinations are stack arguments at [esp+4]/[esp+8]/[esp+0xc]/[esp+0x10], and the callee cleans sixteen bytes (ret 0x10), so the caller does not adjust esp. Register mapping: eax carries each member value from the object, edx carries the destination during the first three stores, and ecx is recycled for the fourth destination only after the final member load; that recycling is the signature of the this pointer dying mid-body, and it is why the body is 51 bytes with zero spills. Fields are 32-bit ints, contiguous and naturally aligned, which lets the same two-register rotation repeat four times without touching memory twice. Edge cases: the original does not check the destination pointers for null, and it happily aliases them — if a caller passes the same pointer twice the last store wins. For modding this function is the canonical accessor for the +0x19c..+0x1a8 quad: patching its four stores changes every consumer of those fields at once, and hooking it is the cheapest way to observe or spoof the values that script or save code reads out of the object.
 */

#include "je_common.h"

// BioWare_GameLogic.cpp - sub_004ae050 (0x004ae050, 51 bytes).
// Four consecutive 32-bit members of a large game-logic object (+0x19c..+0x1a8)
// are handed out through four output pointers in one call. Nothing is read back,
// so the method is a bulk getter used by save/script bridges that want the four
// values without touching the object layout.

class CGameLogic {
public:
    char m_pad00[0x19c];
    int  m_nValue0;   // +0x19c
    int  m_nValue1;   // +0x1a0
    int  m_nValue2;   // +0x1a4
    int  m_nValue3;   // +0x1a8

    void GetValues(int* pValue0, int* pValue1, int* pValue2, int* pValue3);
};

void CGameLogic::GetValues(int* pValue0, int* pValue1, int* pValue2, int* pValue3) {
    *pValue0 = m_nValue0;
    *pValue1 = m_nValue1;
    *pValue2 = m_nValue2;
    *pValue3 = m_nValue3;
}
