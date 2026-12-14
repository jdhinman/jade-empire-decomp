// Function: je_crt_004ebbd0
// Address:  0x004ebbd0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:57:46.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ebbd0
/*
 * Notes:
 * Looks up an entry by integer key in a BioWare engine table/registry container (CTableLookup::GetEntryValue) and returns the stored pointer at offset +0x58 if found, or nullptr otherwise.
 * 
 * Parameters and struct layout:
 * - this (ECX): pointer to the lookup container forwarded directly to FindEntry(int).
 * - nKey ([esp+0x4]): 32-bit integer lookup key.
 * - CTableEntry offset +0x58 (m_pValue): 32-bit pointer payload returned when the entry exists.
 * 
 * Algorithm and codegen:
 * - Loads nKey into EAX, saves ESI, pushes nKey, zeroes ESI (xor esi, esi) as a null-return scratch register, and calls FindEntry(nKey).
 * - Tests EAX (test eax, eax; je); if non-null, loads [eax+0x58] into EAX, restores ESI, and returns via ret 0x4.
 * - If null, moves ESI (0) into EAX, pops ESI, and returns via ret 0x4. Null-safe against missing keys.
 */

struct CTableEntry {
    unsigned char m_pad00[0x58];
    void* m_pValue;
};

class CTableLookup {
public:
    CTableEntry* FindEntry(int nKey);
    void* GetEntryValue(int nKey);
};

void* CTableLookup::GetEntryValue(int nKey)
{
    void* pResult = 0;
    CTableEntry* pEntry = FindEntry(nKey);
    if (pEntry != 0)
    {
        pResult = pEntry->m_pValue;
    }
    return pResult;
}
