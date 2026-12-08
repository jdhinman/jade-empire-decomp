// Function: je_game_0045fcb0
// Address:  0x0045fcb0 (645 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:16:26.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045fcb0
/*
 * Notes:
 * CResourcePoolManager::ResetAllPools (0x0045fcb0) resets all 11 pooled resource arrays managed by the subsystem: 9 stage-level pools iterated across m_nPassCount passes followed by 2 global pools (m_GlobalPoolB then m_GlobalPoolA).
 * 
 * Object layout (CResourcePoolManager, 0x10c bytes):
 * - +0x00 (0x18 B): m_GlobalPoolA
 * - +0x18 (0x18 B): m_GlobalPoolB
 * - +0x30 (0x04 B): m_nPassCount (outer reset loop bound)
 * - +0x34 (0xd8 B): m_StagePools[9] (nine contiguous 0x18-byte CResourcePool descriptors at +0x34, +0x4c, +0x64, +0x7c, +0x94, +0xac, +0xc4, +0xdc, +0xf4)
 * 
 * Per-pool layout (CResourcePool, 0x18 bytes):
 * - +0x00: CResourcePoolEntry** m_ppEntries — array of polymorphic pool object pointers.
 * - +0x04: unsigned int m_nPrimaryCount — primary active slot count.
 * - +0x08: unsigned int m_nSecondaryCount — secondary/overflow slot count; each pool loops for i in [0, m_nPrimaryCount + m_nSecondaryCount).
 * - +0x0c: unsigned int* m_pUsageFlags — parallel per-slot occupancy/owner array cleared to 0 after each virtual Reset() call (vtable slot +0x04).
 * 
 * Behavior & modding notes:
 * - Because each pool invokes CResourcePool::Reset() inline, every element's vtable[1] Reset() is called before its usage flag is zeroed, and both counts are re-evaluated on every iteration (safe if Reset() alters pool counts).
 * - Notably, m_nPassCount re-invokes the same 9 stage pools without indexing by nPass; modders extending pool counts should ensure m_ppEntries and m_pUsageFlags are allocated for at least (m_nPrimaryCount + m_nSecondaryCount) entries.
 */

class CResourcePoolEntry {
public:
    virtual ~CResourcePoolEntry() {}
    virtual void Reset() = 0;
};

struct CResourcePool {
    CResourcePoolEntry** m_ppEntries;
    unsigned int m_nPrimaryCount;
    unsigned int m_nSecondaryCount;
    unsigned int* m_pUsageFlags;
    unsigned int m_nCapacity;
    unsigned int m_nReserved;

    void Reset() {
        for (unsigned int i = 0; i < m_nPrimaryCount + m_nSecondaryCount; i++) {
            m_ppEntries[i]->Reset();
            m_pUsageFlags[i] = 0;
        }
    }
};

class CResourcePoolManager {
public:
    CResourcePool m_GlobalPoolA;
    CResourcePool m_GlobalPoolB;
    unsigned int m_nPassCount;
    CResourcePool m_StagePools[9];

    void ResetAllPools();
};

void CResourcePoolManager::ResetAllPools() {
    for (unsigned int nPass = 0; nPass < m_nPassCount; nPass++) {
        m_StagePools[0].Reset();
        m_StagePools[1].Reset();
        m_StagePools[2].Reset();
        m_StagePools[3].Reset();
        m_StagePools[4].Reset();
        m_StagePools[5].Reset();
        m_StagePools[6].Reset();
        m_StagePools[7].Reset();
        m_StagePools[8].Reset();
    }
    m_GlobalPoolB.Reset();
    m_GlobalPoolA.Reset();
}
