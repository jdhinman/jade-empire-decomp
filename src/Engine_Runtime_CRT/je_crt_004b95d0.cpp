// Function: je_crt_004b95d0
// Address:  0x004b95d0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:54.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b95d0
/*
 * Notes:
 * ClearCreatureStatusBit is a 3-argument __cdecl combat/animation callback that clears bit 3 (mask 0x08) in a creature's status bitfield.
 * 
 * Parameters and key fields:
 * - nEventId ([esp+0x04]): event or state callback identifier (unused).
 * - nParam ([esp+0x08]): auxiliary callback parameter (unused).
 * - pCreature ([esp+0x0c]): pointer to the target CCreatureObject instance.
 * - pCreature+0x530 (m_nStatusFlags): 32-bit bitmask storing active creature state flags.
 * 
 * Algorithm and side effects:
 * Loads pCreature from [esp+0x0c] and performs an in-place bitwise AND with ~0x8 (0xfffffff7) on m_nStatusFlags (+0x530), clearing bit 3 while preserving all other flags. Paired with SetCreatureStatusBit (0x004b95c0), which sets the same bit. No null check is performed.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy to three instructions (mov eax,[esp+0xc]; and DWORD PTR [eax+0x530],0xfffffff7; ret) using the sign-extended 8-bit immediate form of AND, totaling 12 bytes.
 */

struct CCreatureObject {
    unsigned char m_pad00[0x530];
    unsigned int m_nStatusFlags;
};

extern "C" void __cdecl ClearCreatureStatusBit(int nEventId, int nParam, CCreatureObject* pCreature) {
    pCreature->m_nStatusFlags &= ~0x8u;
}
