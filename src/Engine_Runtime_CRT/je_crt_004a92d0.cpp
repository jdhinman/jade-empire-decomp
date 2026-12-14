// Function: je_crt_004a92d0
// Address:  0x004a92d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:04:42.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a92d0
/*
 * Notes:
 * CCreatureStatsProxy::GetCachedStat (0x004a92d0, 17 B) safely reads the 32-bit integer field at offset +0x150 of the referenced CCreatureStats sub-object at offset +0x1c, returning 0 if the sub-object pointer is null.
 * 
 * Parameters & Layout:
 * - this (ecx): CCreatureStatsProxy instance storing CCreatureStats* m_pStats at offset +0x1c.
 * - CCreatureStats: stores int m_nCachedStat at offset +0x150.
 * - No stack parameters; returns int in eax.
 * 
 * Behavior & Invariants:
 * 1. Loads m_pStats from [ecx+0x1c] and tests for null.
 * 2. If non-null, returns m_pStats->m_nCachedStat ([eax+0x150]).
 * 3. If null, clears eax to 0 and returns safely without dereferencing.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction null-checked __thiscall getter (mov eax,[ecx+0x1c]; test eax,eax; je; mov eax,[eax+0x150]; ret; xor eax,eax; ret) in 17 bytes with zero stack frame.
 */

struct CCreatureStats {
    unsigned char m_pad000[0x150];
    int m_nCachedStat;
};

struct CCreatureStatsProxy {
    unsigned char m_pad00[0x1c];
    CCreatureStats* m_pStats;

    int GetCachedStat();
};

int CCreatureStatsProxy::GetCachedStat() {
    if (m_pStats != 0) {
        return m_pStats->m_nCachedStat;
    }
    return 0;
}
