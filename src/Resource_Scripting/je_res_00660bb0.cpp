// Function: je_res_00660bb0
// Address:  0x00660bb0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:12.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660bb0
/*
 * Notes:
 * Subsystem: Aurora Resource Lookup Table (`CResIdLookupTable::GetEntryValue`).
 * 
 * Role:
 * Direct-mapped 16,384-slot (`0x4000`) lookup table accessor that masks an integer handle/key with `0x3fff` and returns the 32-bit value stored at offset `+0x04` of the corresponding 8-byte bucket entry.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CResIdLookupTable*`):
 *   - `+0x38`: `CResIdBucket* m_pBuckets` — pointer to contiguous array of 16,384 8-byte buckets (`{ m_nKey, m_nValue }`).
 * - `unsigned int nKey` (`[esp+0x4]`): raw resource/object handle masked with `0x3fff`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nKey` into `EAX` and `m_pBuckets` into `ECX`.
 * 2. Applies `and eax, 0x3fff` to wrap the index into `[0, 16383]`.
 * 3. Reads and returns `m_pBuckets[index].m_nValue` via scaled index addressing `[ecx + eax*8 + 0x4]`. Pure read-only leaf method.
 * 
 * Edge Cases & Codegen:
 * - Caller guarantees `m_pBuckets` is allocated with 16,384 entries; bitmasking avoids any out-of-bounds index.
 * - Compiles to 5 instructions (19 bytes) with `__thiscall` `ret 4` cleanup.
 */

struct CResIdBucket {
    unsigned int m_nKey;
    unsigned int m_nValue;
};

class CResIdLookupTable {
public:
    unsigned char m_pad00[0x38];
    CResIdBucket* m_pBuckets;

    unsigned int GetEntryValue(unsigned int nKey);
};

unsigned int CResIdLookupTable::GetEntryValue(unsigned int nKey) {
    return this->m_pBuckets[nKey & 0x3fff].m_nValue;
}
