// Function: je_res_006556d0
// Address:  0x006556d0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:20:44.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006556d0
/*
 * Notes:
 * Resource data-size accessor `CResourceCacheManager::GetResourceDataSize(const char* pResourceName)` in the Aurora resource & scripting subsystem (`Resource_Scripting.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the resource cache manager (`__thiscall`, 1 stack argument cleaned via `ret 0x4`).
 * - `pResourceName` (`[esp+0x4]`): resource identifier forwarded to `FindResourceEntry` (VA `0x00655510`).
 * - `CResourceCacheEntry` (returned in `EAX`, preserved in `ESI`):
 *   - Offset `+0x00`: `void* m_pLoadedData` — non-null when the entry is already loaded in memory.
 *   - Offset `+0x4C`: `CResourcePayloadSlot* m_pPayloadSlot` — indirection pointer whose `+0x00` field (`m_pHeader`) points to a `CResourcePayloadHeader` with the returned 32-bit size/value at offset `+0x14`.
 * 
 * Algorithm and edge cases:
 * 1. Looks up the cache entry via `FindResourceEntry(pResourceName)`. If `NULL`, returns `0`.
 * 2. Checks `pEntry->m_pLoadedData != NULL`; if null, invokes `pEntry->DemandLoad()` (VA `0x006603B0`) to lazily load the resource. If demand loading fails (`0`), returns `0`.
 * 3. Dereferences `pEntry->m_pPayloadSlot->m_pHeader->m_nDataSize` (`[esi+0x4c] -> [ecx] -> [edx+0x14]`) and returns it in `EAX`.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), `pEntry` is kept in `ESI` across the conditional `DemandLoad()` call, with a dedicated `xor eax, eax; pop esi; ret 4` failure epilogue reached from both the null-entry check and the failed demand-load check.
 */

struct CResourcePayloadHeader {
    unsigned char m_pad00[0x14];
    int m_nDataSize;
};

struct CResourcePayloadSlot {
    CResourcePayloadHeader* m_pHeader;
};

class CResourceCacheEntry {
public:
    void* m_pLoadedData;
    unsigned char m_pad04[0x48];
    CResourcePayloadSlot* m_pPayloadSlot;

    int DemandLoad();
};

class CResourceCacheManager {
public:
    CResourceCacheEntry* FindResourceEntry(const char* pResourceName);
    int GetResourceDataSize(const char* pResourceName);
};

int CResourceCacheManager::GetResourceDataSize(const char* pResourceName) {
    CResourceCacheEntry* pEntry = FindResourceEntry(pResourceName);
    if (pEntry != 0 && (pEntry->m_pLoadedData != 0 || pEntry->DemandLoad())) {
        return pEntry->m_pPayloadSlot->m_pHeader->m_nDataSize;
    }
    return 0;
}
