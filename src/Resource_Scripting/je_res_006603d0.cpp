// Function: je_res_006603d0
// Address:  0x006603d0 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:30:36.472Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006603d0
/*
 * Notes:
 * CKeyTable::UnloadTable tears down an Aurora resource key table (BIF/ERF/override archive table), closing its underlying archive stream if active and migrating or detaching every live `CResObject` bound to entries in the table.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CKeyTable*`, `ecx`):
 *   - `+0x04`: `int32_t m_nTableType` (`1` indicates an archive-backed table with `CArchiveHandle** m_ppArchive` at `+0x4c`, whose `CArchiveHandle` exposes `Release()` at `vtable+0x08` and `GetStream()` at `vtable+0x10`).
 *   - `+0x10`: `int32_t m_bUnloading` (set to `1` before iterating entries).
 *   - `+0x18`: `uint32_t m_nEntryCount`, `+0x1c`: `CKeyTableEntry* m_pEntries` (28-byte stride `0x1c`, with `CResObject* m_pRes` at `+0x10`, `uint32_t m_nResId` at `+0x14`, `uint16_t m_nResType` at `+0x1a`).
 * - `CResObject`: `+0x04` `uint16_t m_nRefCount`, `+0x08` `uint32_t m_nResId`, `+0x0c` `uint32_t` bitfield (`m_bReload` at bit 8 / `+0x0d` mask `0x01`, `m_bOrphaned` at bit 9 / `+0x0d` mask `0x02`), `+0x14` `CKeyTableEntry* m_pKeyEntry`, and `ReleaseData(int32_t)` at `0x657d10`.
 * - Global `g_pExoResMan` (`0x76ad7c`): `FindAlternateKey` at `0x655910`.
 * 
 * Algorithm and codegen notes:
 * - Closes and releases `*m_ppArchive` when `m_nTableType == 1` and `GetStream()` is non-null.
 * - For each entry with a live `m_pRes`, queries `g_pExoResMan->FindAlternateKey` unless `(m_nResId & 0xc0000000) == 0x40000000`.
 * - If no replacement exists: marks `m_bOrphaned = 1` when `m_nRefCount > 0`, else releases data and clears `m_pKeyEntry = NULL` / `m_nResId = -1`.
 * - If a replacement exists: rebinds `m_pRes` and `m_nResId` to `pReplacement`, clears `m_pEntries[i].m_pRes`, and either marks `m_bReload = 1` or releases data. Modeling the `CResObject` status flags as `uint32_t` bitfields reproduces both `mov eax, ecx; or BYTE PTR [eax+0xd], ...` and the `ebx`/`ebp` allocation cleanly.
 */

#include "je_common.h"

class CArchiveStream {
public:
    void Close(int32_t bFlag);
};

class CArchiveHandle {
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void Release() {}
    virtual void V03() {}
    virtual CArchiveStream* GetStream() { return 0; }
};

struct CKeyTableEntry;

class CResObject {
public:
    uint32_t m_nField00;
    uint16_t m_nRefCount;
    uint16_t m_nField06;
    uint32_t m_nResId;
    uint32_t m_nFlags0C_lo : 8;
    uint32_t m_bReload : 1;
    uint32_t m_bOrphaned : 1;
    uint32_t m_nFlags0C_hi : 22;
    uint32_t m_nField10;
    CKeyTableEntry* m_pKeyEntry;

    void ReleaseData(int32_t bFlag);
};

struct CKeyTableEntry {
    uint8_t m_pad00[0x10];
    CResObject* m_pRes;
    uint32_t m_nResId;
    uint16_t m_nField18;
    uint16_t m_nResType;
};

class CExoResMan {
public:
    void FindAlternateKey(CKeyTableEntry* pEntry, uint16_t nResType, void** ppOutTable, CKeyTableEntry** ppOutKey);
};

extern CExoResMan* g_pExoResMan;

class CKeyTable {
public:
    uint32_t m_nField00;
    int32_t m_nTableType;
    uint8_t m_pad08[0x08];
    int32_t m_bUnloading;
    uint32_t m_nField14;
    uint32_t m_nEntryCount;
    CKeyTableEntry* m_pEntries;
    uint8_t m_pad20[0x2c];
    CArchiveHandle** m_ppArchive;

    void UnloadTable();
};

void CKeyTable::UnloadTable() {
    void* pOutTable = 0;
    CKeyTableEntry* pReplacement = 0;

    if (m_nTableType == 1) {
        if ((*m_ppArchive)->GetStream()) {
            (*m_ppArchive)->GetStream()->Close(1);
            (*m_ppArchive)->Release();
        }
    }

    m_bUnloading = 1;

    for (uint32_t i = 0; i < m_nEntryCount; i++) {
        CKeyTableEntry* pEntry = &m_pEntries[i];
        if (!pEntry->m_pRes) {
            continue;
        }

        if ((pEntry->m_nResId & 0xc0000000) != 0x40000000) {
            g_pExoResMan->FindAlternateKey(pEntry, pEntry->m_nResType, &pOutTable, &pReplacement);
        } else {
            pReplacement = 0;
            pOutTable = 0;
        }

        if (!pReplacement) {
            if (m_pEntries[i].m_pRes->m_nRefCount > 0) {
                m_pEntries[i].m_pRes->m_bOrphaned = 1;
            } else {
                m_pEntries[i].m_pRes->ReleaseData(0);
                m_pEntries[i].m_pRes->m_pKeyEntry = 0;
                m_pEntries[i].m_pRes->m_nResId = (uint32_t)-1;
            }
        } else {
            pReplacement->m_pRes = m_pEntries[i].m_pRes;
            pReplacement->m_pRes->m_nResId = pReplacement->m_nResId;
            m_pEntries[i].m_pRes->m_pKeyEntry = pReplacement;
            m_pEntries[i].m_pRes = 0;
            if (pReplacement->m_pRes->m_nRefCount > 0) {
                pReplacement->m_pRes->m_bReload = 1;
            } else {
                pReplacement->m_pRes->ReleaseData(0);
            }
        }
    }
}
