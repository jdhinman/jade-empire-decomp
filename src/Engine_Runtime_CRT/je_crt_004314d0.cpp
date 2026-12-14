// Function: je_crt_004314d0
// Address:  0x004314d0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:51.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004314d0
/*
 * Notes:
 * Subsystem & Role:
 * Null-safe multi-level pointer-chain getter CEntityChain::GetDeepTarget. Traverses three nullable indirections (+0x4C -> +0x48 -> +0x04) before returning the final pointer field at +0x40, or NULL if any intermediate pointer is NULL.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CEntityChain* with CChainLevel1* m_pLevel1 at +0x4C.
 * - Chain offsets: Level1 +0x48 -> Level2 +0x04 -> Level3 +0x40.
 * 
 * Algorithm & Side Effects:
 * 1. Loads and null-checks [ecx+0x4C], [eax+0x48], and [eax+0x04] sequentially.
 * 2. If all three are non-null, returns [eax+0x40]; otherwise returns NULL (xor eax, eax; ret).
 * 
 * Compiler Codegen Notes:
 * Matches all 13 instructions of the MSVC 7.1 /O2 null-checked pointer chain identically.
 */

struct CChainLevel3 {
    unsigned char m_pad00[0x40];
    void* m_pTarget;
};

struct CChainLevel2 {
    unsigned char m_pad00[0x4];
    CChainLevel3* m_pLevel3;
};

struct CChainLevel1 {
    unsigned char m_pad00[0x48];
    CChainLevel2* m_pLevel2;
};

class CEntityChain {
public:
    unsigned char m_pad00[0x4c];
    CChainLevel1* m_pLevel1;

    void* GetDeepTarget() const;
};

void* CEntityChain::GetDeepTarget() const {
    if (m_pLevel1 != 0 && m_pLevel1->m_pLevel2 != 0 && m_pLevel1->m_pLevel2->m_pLevel3 != 0) {
        return m_pLevel1->m_pLevel2->m_pLevel3->m_pTarget;
    }
    return 0;
}
