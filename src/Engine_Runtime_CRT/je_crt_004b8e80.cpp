// Function: je_crt_004b8e80
// Address:  0x004b8e80 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:21.285Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b8e80
/*
 * Notes:
 * CCreatureObject::GetActiveStyleId retrieves the currently selected combat style or stat identifier from a creature's sub-object.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the const CCreatureObject instance.
 * - this+0x620 (m_pCombatStats): pointer to the creature's CCreatureCombatStats sub-structure.
 * - m_pCombatStats+0x158 (m_nActiveStyleId): 32-bit integer field returned in eax.
 * 
 * Algorithm and side effects:
 * Performs a two-level pointer dereference: loads m_pCombatStats from [ecx+0x620] into eax and then loads the 32-bit integer at [eax+0x158] into eax before returning. Read-only with no side effects; assumes m_pCombatStats is non-null.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to three instructions (mov eax,[ecx+0x620]; mov eax,[eax+0x158]; ret), totaling 13 bytes.
 */

struct CCreatureCombatStats {
    unsigned char m_pad00[0x158];
    int m_nActiveStyleId;
};

struct CCreatureObject {
    unsigned char m_pad00[0x620];
    CCreatureCombatStats* m_pCombatStats;

    int GetActiveStyleId() const;
};

int CCreatureObject::GetActiveStyleId() const {
    return m_pCombatStats->m_nActiveStyleId;
}
