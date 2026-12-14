// Function: je_crt_004ebba0
// Address:  0x004ebba0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:55:15.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ebba0
/*
 * Notes:
 * CPlayerCreature::IsEntryInRange (0x004EBBA0) is a read-only __thiscall predicate on CPlayerCreature that looks up a player entry by ID and tests whether the player's signed integer state value at offset +0x4E8 lies within the entry's inclusive [min, max] bounds.
 * 
 * Layout & Parameters:
 * - ECX: CPlayerCreature* this. Offset +0x4E8 holds the signed integer m_nCurrentValue tested against the entry bounds, while offset +0xA10 holds the CExoArrayList of entry pointers searched by FindEntryById (0x004EB850, matching entry->m_nId at +0x08).
 * - [esp+0x4]: int nEntryId (callee-cleaned via ret 0x4).
 * - SPlayerEntry* returned by FindEntryById: +0x50 m_nMinValue (int), +0x54 m_nMaxValue (int).
 * - Return: int in EAX (1 if entry exists and m_nMinValue <= m_nCurrentValue <= m_nMaxValue, else 0).
 * 
 * Behavior & Edge Cases:
 * - Returns 0 safely if FindEntryById returns NULL (entry ID not present in the player's list).
 * - Both bounds comparisons are signed inclusive (>= min and <= max).
 * - Pure query with no side effects, invoked by UI code at 0x00535241.
 * 
 * Codegen Notes:
 * - Initializing local int bResult = 0 before the lookup causes MSVC 7.1 /O2 to zero EDI across the call (xor edi, edi), reuse ESI for m_nCurrentValue after the lookup, and set eax = 1 before the final jle branch, falling through to mov eax, edi on failure.
 */

struct SPlayerEntry {
    uint8_t m_pad00[0x50];
    int m_nMinValue;
    int m_nMaxValue;
};

class CPlayerCreature {
public:
    uint8_t m_pad000[0x4E8];
    int m_nCurrentValue;

    SPlayerEntry* FindEntryById(int nEntryId);
    int IsEntryInRange(int nEntryId);
};

int CPlayerCreature::IsEntryInRange(int nEntryId) {
    int bResult = 0;
    SPlayerEntry* pEntry = FindEntryById(nEntryId);
    if (pEntry) {
        if (m_nCurrentValue >= pEntry->m_nMinValue && m_nCurrentValue <= pEntry->m_nMaxValue) {
            bResult = 1;
        }
    }
    return bResult;
}
