// Function: je_audio_00677900
// Address:  0x00677900 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:26.743Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677900
/*
 * Notes:
 * CAudioHashTable::CAudioHashTable is the default constructor for an audio subsystem container/table object that zero-initializes its pointer and count fields and sets its default allocation/growth step to 10.
 * 
 * Subsystem & Parameters:
 * - Part of the audio subsystem (__thiscall constructor, takes no explicit arguments, returns this in eax).
 * 
 * Key Struct Layout & Offsets:
 * - +0x00: m_pBuckets (void*, initialized to 0).
 * - +0x04: m_nBucketCount (int, initialized to 0).
 * - +0x08: m_nEntryCount (int, initialized to 0).
 * - +0x0C: m_nFlags (int, initialized to 0).
 * - +0x10: m_nGrowthStep (int, initialized to 10 / 0x0A).
 * 
 * Algorithm & Side Effects:
 * - Copies this from ecx into eax for the constructor return value, clears ecx via xor ecx, ecx, zeroes offsets +0x0C, +0x04, +0x08, and +0x00 in sequence, stores 0x0A at +0x10, and returns this.
 * 
 * Compiler Codegen Notes:
 * - Writing the member assignments in the constructor body in order (+0x0C, +0x04, +0x08, +0x00, +0x10) causes MSVC 7.1 (/O2) to emit the exact 8-instruction sequence with xor ecx, ecx reused across all four zero stores.
 */

class CAudioHashTable {
public:
    void* m_pBuckets;
    int m_nBucketCount;
    int m_nEntryCount;
    int m_nFlags;
    int m_nGrowthStep;

    CAudioHashTable();
};

CAudioHashTable::CAudioHashTable()
{
    m_nFlags = 0;
    m_nBucketCount = 0;
    m_nEntryCount = 0;
    m_pBuckets = 0;
    m_nGrowthStep = 10;
}
