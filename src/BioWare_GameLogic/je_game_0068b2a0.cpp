// Function: je_game_0068b2a0
// Address:  0x0068b2a0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:29:08.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b2a0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Entity State & Pathing Buffer Management (BioWare_GameLogic.cpp).
 * Role: CGameStateResettable::Reset() resets an object's runtime state fields to defaults and releases its two heap-allocated working buffers.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameStateResettable* instance.
 * - +0xe8, +0xec: integer/pointer state fields cleared to 0.
 * - +0x150, +0x154, +0x158: tracking counters/flags cleared to 0 before buffer release.
 * - +0x15c, +0x160, +0x164: secondary state counters cleared to 0 after buffer release.
 * - +0x168: active index/handle field reset to -1 (0xffffffff).
 * - +0x16c: auxiliary flag/count cleared to 0.
 * - +0x170, +0x174: heap buffer pointers (m_pBufferA, m_pBufferB) freed via CRT free() and then nulled.
 * 
 * Algorithm & Side Effects:
 * 1. Clears state fields at +0x150..+0x158 and +0xe8..+0xec to 0, sets +0x168 to -1, and clears +0x16c to 0.
 * 2. Releases m_pBufferA (+0x170) and m_pBufferB (+0x174) via CRT free() (safe on NULL).
 * 3. Resets m_pBufferA, m_pBufferB, and the remaining tracking fields at +0x160, +0x164, and +0x15c to 0.
 * 
 * Edge Cases & Modding Notes:
 * - Safe to call repeatedly because both buffer pointers are nulled immediately after freeing and CRT free(NULL) is a no-op.
 * - Useful hook point for clearing custom per-entity allocations tied to lifecycle teardown or area transitions.
 * - Compiler codegen: MSVC 7.1 holds 0 in EDI and this in ESI across both __cdecl free() calls, batching both stack cleanups into a single add esp, 8 and pre-loading m_pBufferA before the initial field stores.
 */

extern "C" void __cdecl free(void* ptr);

class CGameStateResettable {
public:
    unsigned char m_pad00[0xe8];
    int m_nFieldE8;
    int m_nFieldEC;
    unsigned char m_padF0[0x60];
    int m_nField150;
    int m_nField154;
    int m_nField158;
    int m_nField15C;
    int m_nField160;
    int m_nField164;
    int m_nField168;
    int m_nField16C;
    void* m_pBufferA;
    void* m_pBufferB;

    void Reset();
};

void CGameStateResettable::Reset() {
    m_nField150 = 0;
    m_nField154 = 0;
    m_nField158 = 0;
    m_nFieldE8 = 0;
    m_nFieldEC = 0;
    m_nField168 = -1;
    m_nField16C = 0;
    free(m_pBufferA);
    free(m_pBufferB);
    m_pBufferA = 0;
    m_pBufferB = 0;
    m_nField160 = 0;
    m_nField164 = 0;
    m_nField15C = 0;
}
