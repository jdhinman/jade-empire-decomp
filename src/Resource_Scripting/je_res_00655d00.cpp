// Function: je_res_00655d00
// Address:  0x00655d00 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:16:29.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655d00
/*
 * Notes:
 * Subsystem: Resource & Scripting / Aurora Resource Manager Memory Cache Allocator (Resource_Scripting.cpp).
 * Role: CExoResMan::AllocateResourceMemory(CExoResource* pRes) evicts cached resources until enough free budget is available, deducts pRes->m_nSize from the free budget, allocates the payload buffer (applying optional 6-byte prefix or 10-byte padding based on resource flags), and rolls back the budget deduction if malloc fails.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CExoResMan*; offset +0x08 holds unsigned long m_nFreeMemory; FreeOldestResource() is at 0x655760.
 * - pRes (CExoResource*):
 *   - +0x10: void* m_pData (receives allocated buffer pointer).
 *   - +0x18: unsigned long m_nSize (resource payload byte size).
 *   - +0x20: int m_bHasHeader6 (if non-zero, allocates m_nSize + 6 bytes and stores ptr + 6 into m_pData).
 *   - +0x24: int m_bHasExtra10 (if non-zero and m_bHasHeader6 == 0, allocates m_nSize + 10 bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `while (pRes->m_nSize > m_nFreeMemory && FreeOldestResource() != 0) {}` to evict old cached resources.
 * 2. Subtracts pRes->m_nSize from m_nFreeMemory.
 * 3. Allocates via malloc (0x6b27aa): `m_nSize + 6` (offset by +6) if m_bHasHeader6 != 0, else `m_nSize + 10` if m_bHasExtra10 != 0, else `m_nSize`.
 * 4. Stores the pointer into pRes->m_pData; if NULL, restores `m_nFreeMemory += pRes->m_nSize` and returns 0, otherwise returns 1.
 * 
 * Edge Cases & Modding Notes:
 * - Note that when m_bHasHeader6 != 0 and malloc returns NULL, `NULL + 6 == 0x6`, which passes the non-NULL check — a subtle quirk in the original Aurora allocator; also matching the exact +6 prefix is essential if hooking resource deallocation.
 * - Compiler codegen: combining both loop checks in `while (pRes->m_nSize > m_nFreeMemory && FreeOldestResource() != 0)` eliminates redundant comparisons and preserves EAX==0 across the rollback path, matching all 44 instructions verbatim.
 */

extern "C" void* __cdecl malloc(unsigned int size);

struct CExoResource {
    unsigned char m_pad00[0x10];
    void* m_pData;
    unsigned char m_pad14[0x04];
    unsigned long m_nSize;
    unsigned char m_pad1c[0x04];
    int m_bHasHeader6;
    int m_bHasExtra10;
};

class CExoResMan {
public:
    unsigned char m_pad00[0x08];
    unsigned long m_nFreeMemory;

    int FreeOldestResource();
    int AllocateResourceMemory(CExoResource* pRes);
};

int CExoResMan::AllocateResourceMemory(CExoResource* pRes) {
    while (pRes->m_nSize > m_nFreeMemory && FreeOldestResource() != 0) {
    }

    m_nFreeMemory -= pRes->m_nSize;

    char* pBuf;
    if (pRes->m_bHasHeader6 != 0) {
        pBuf = (char*)malloc(pRes->m_nSize + 6) + 6;
    } else if (pRes->m_bHasExtra10 != 0) {
        pBuf = (char*)malloc(pRes->m_nSize + 10);
    } else {
        pBuf = (char*)malloc(pRes->m_nSize);
    }

    pRes->m_pData = pBuf;
    if (pBuf == 0) {
        m_nFreeMemory += pRes->m_nSize;
        return 0;
    }
    return 1;
}
