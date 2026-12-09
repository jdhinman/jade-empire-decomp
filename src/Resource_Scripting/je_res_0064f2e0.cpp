// Function: je_res_0064f2e0
// Address:  0x0064f2e0 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:07:41.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064f2e0
/*
 * Notes:
 * CountUniqueKeys (0x0064f2e0, 153 B) constructs a temporary 0x88-byte resource-type cache (CResHashCache) on the stack and counts how many 16-bit resource keys in an input array are newly inserted/matched via CResHashCache::InsertKey (0x0064eaf0).
 * 
 * Parameters & Layout:
 * - __cdecl (2 stack args): nCount (uint32_t) and pKeys (uint16_t*).
 * - Local CResHashCache (0x88 bytes) + 4-byte /GS security cookie = 0x8C frame: m_nState00 (+0x00), uint16_t m_aKeys[18] (+0x04..+0x27, 36 bytes = 9 dwords), int m_aValues[18] (+0x28..+0x6F, 72 bytes), m_nCursor (+0x70), and 20 trailing bytes (+0x74..+0x87).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes CResHashCache by zeroing m_nCursor and m_nState00 and filling the 18-entry uint16_t key table m_aKeys with 0xFFFF via memset(m_aKeys, 0xFF, sizeof(m_aKeys)).
 * 2. Loops i = 0 .. nCount - 1 (unsigned jbe/jb), zero-extending each pKeys[i] to int and invoking sCache.InsertKey(1, pKeys[i]) (0x0064eaf0).
 * 3. Accumulates (result != 0) branchlessly via neg/sbb/neg/add into nFound and returns nFound after validating the /GS stack cookie (0x006b2a40).
 * 
 * Codegen Notes:
 * - Initializing m_nCursor and m_nState00 before memset(m_aKeys, 0xFF, 36) causes MSVC 7.1 to trigger /GS protection for the 36-byte array, expand memset into 9 dword stores interleaved with push ebx/esi/edi, and place the final +0x24 store after the two zero stores, matching all 48 instructions byte-for-byte.
 */

#include "je_common.h"
#include <string.h>

class CResHashCache {
public:
    int m_nState00;        // +0x00
    uint16_t m_aKeys[18];  // +0x04 .. +0x27
    int m_aValues[18];     // +0x28 .. +0x6F
    int m_nCursor;         // +0x70
    uint32_t m_aTail[5];   // +0x74 .. +0x87 (total 0x88)

    CResHashCache() {
        m_nCursor = 0;
        m_nState00 = 0;
        memset(m_aKeys, 0xFF, sizeof(m_aKeys));
    }

    int InsertKey(int nValue, int nKey);
};

int __cdecl CountUniqueKeys(uint32_t nCount, uint16_t* pKeys) {
    CResHashCache sCache;
    int nFound = 0;

    for (uint32_t i = 0; i < nCount; i++) {
        nFound += (sCache.InsertKey(1, pKeys[i]) != 0);
    }

    return nFound;
}
