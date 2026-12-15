// Function: je_render_0063d780
// Address:  0x0063d780 (588 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:40:24.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d780
/*
 * Notes:
 * Constructor `CAuroraResourcePool::CAuroraResourcePool()` in `Aurora_Renderer_D3D9.cpp` (588 B, `__thiscall`, 0 stack args, SEH-protected with 2 unwind states for the two `CExoArrayList`-style index list members). Called by `0x63dbd0` to initialize a 0x50-byte D3D9 renderer resource pool managing two parallel 50-slot handle tables.
 * 
 * Struct layout & initialization:
 * - Global setup: calls `g_AuroraSlotTable.Reserve(4)` (`0x63d590` on global `0x7ee1dc`) and resets `g_nActiveAuroraSlotCount = 0` (`0x7ee1e0`).
 * - Primary pool (`+0x00..+0x1F`): sets `m_nPrimaryCapacity = 50`, resizes `m_aPrimaryFreeIds` (`+0x04..+0x0F`) to 50 via out-of-line `Allocate(50)` (`0x59a2d0`), fills indices `0..49`, and allocates/zeroes three 50-pointer arrays (`+0x10`, `+0x18`, `+0x1C`).
 * - Secondary pool (`+0x20..+0x47`): sets `m_nSecondaryCapacity = 50`, resizes `m_aSecondaryFreeIds` (`+0x24..+0x2F`) to 50 via inlined `Allocate(50)`, fills indices `0..49`, and allocates/zeroes five 50-pointer arrays (`+0x30`, `+0x38`, `+0x3C`, `+0x40`, `+0x44`).
 * - Active counters: initializes `m_nActivePrimaryCount` (`+0x48`) and `m_nActiveSecondaryCount` (`+0x4C`) to 0.
 * 
 * Compiler codegen details:
 * - Implementing `Allocate(int nSize)` with the full `if (nSize) { ... if (m_pData != 0) { m_nAllocatedSize = nSize; } else { m_pData = pOld; return; } } else { ... }` structure causes MSVC 7.1 (`/G7`) to sink the allocation-failure restore block (`mov [esi+0x24], ebx; jmp 0x63d84d`) after `ret` (L221-L222) and assign `ebp = 0` and `ebx = 50/pOld`, matching all 223/223 instructions with `stack_delta = 0`.
 */

extern "C" void* __cdecl memset(void* pDst, int nVal, unsigned int nSize);

class CAuroraSlotTable {
public:
    void Reserve(int nCount);
};

extern CAuroraSlotTable g_AuroraSlotTable;
extern int g_nActiveAuroraSlotCount;

class CAuroraPrimaryIndexList {
public:
    unsigned int* m_pData;
    int m_nCount;
    int m_nAllocatedSize;

    CAuroraPrimaryIndexList() {
        m_nCount = 0;
        m_nAllocatedSize = 0;
        m_pData = 0;
    }

    ~CAuroraPrimaryIndexList();

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

class CAuroraSecondaryIndexList {
public:
    unsigned int* m_pData;
    int m_nCount;
    int m_nAllocatedSize;

    CAuroraSecondaryIndexList() {
        m_nCount = 0;
        m_nAllocatedSize = 0;
        m_pData = 0;
    }

    ~CAuroraSecondaryIndexList();

    __forceinline void Allocate(int nSize) {
        int nCopy = m_nCount;
        unsigned int* pOld = m_pData;
        if (nCopy > nSize) {
            nCopy = nSize;
        }
        if (nSize) {
            m_pData = new unsigned int[nSize];
            if (m_pData != 0) {
                m_nAllocatedSize = nSize;
            } else {
                m_pData = pOld;
                return;
            }
        } else {
            m_nAllocatedSize = 0;
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
    }

    __forceinline void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

class CAuroraResourcePool {
public:
    int m_nPrimaryCapacity;                     // +0x00
    CAuroraPrimaryIndexList m_aPrimaryFreeIds;  // +0x04..+0x0F
    void** m_apPrimaryResources;                // +0x10
    int m_nPrimaryPad;                          // +0x14
    void** m_apPrimaryDescriptors;              // +0x18
    void** m_apPrimaryStates;                   // +0x1C
    int m_nSecondaryCapacity;                   // +0x20
    CAuroraSecondaryIndexList m_aSecondaryFreeIds; // +0x24..+0x2F
    void** m_apSecondaryResources;              // +0x30
    int m_nSecondaryPad;                        // +0x34
    void** m_apSecondaryDescriptors;            // +0x38
    void** m_apSecondaryStates;                 // +0x3C
    void** m_apSecondaryBindings;               // +0x40
    void** m_apSecondaryHandles;                // +0x44
    int m_nActivePrimaryCount;                  // +0x48
    int m_nActiveSecondaryCount;                // +0x4C

    CAuroraResourcePool();
};

CAuroraResourcePool::CAuroraResourcePool() {
    g_AuroraSlotTable.Reserve(4);
    g_nActiveAuroraSlotCount = 0;

    m_nPrimaryCapacity = 50;
    m_aPrimaryFreeIds.SetSize(50);
    for (unsigned int i = 0; i < 50; ++i) {
        m_aPrimaryFreeIds.m_pData[i] = i;
    }

    m_nSecondaryCapacity = 50;
    m_aSecondaryFreeIds.SetSize(50);
    for (unsigned int j = 0; j < 50; ++j) {
        m_aSecondaryFreeIds.m_pData[j] = j;
    }

    m_nActivePrimaryCount = 0;
    m_nActiveSecondaryCount = 0;

    m_apPrimaryResources = new void*[m_nPrimaryCapacity];
    memset(m_apPrimaryResources, 0, m_nPrimaryCapacity * 4);

    m_apPrimaryDescriptors = new void*[m_nPrimaryCapacity];
    memset(m_apPrimaryDescriptors, 0, m_nPrimaryCapacity * 4);

    m_apPrimaryStates = new void*[m_nPrimaryCapacity];
    memset(m_apPrimaryStates, 0, m_nPrimaryCapacity * 4);

    m_apSecondaryResources = new void*[m_nSecondaryCapacity];
    memset(m_apSecondaryResources, 0, m_nSecondaryCapacity * 4);

    m_apSecondaryDescriptors = new void*[m_nSecondaryCapacity];
    memset(m_apSecondaryDescriptors, 0, m_nSecondaryCapacity * 4);

    m_apSecondaryStates = new void*[m_nSecondaryCapacity];
    memset(m_apSecondaryStates, 0, m_nSecondaryCapacity * 4);

    m_apSecondaryBindings = new void*[m_nSecondaryCapacity];
    memset(m_apSecondaryBindings, 0, m_nSecondaryCapacity * 4);

    m_apSecondaryHandles = new void*[m_nSecondaryCapacity];
    memset(m_apSecondaryHandles, 0, m_nSecondaryCapacity * 4);
}
