// Function: je_res_00655f10
// Address:  0x00655f10 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:14:56.802Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655f10
/*
 * Notes:
 * Subsystem: Aurora Engine Resource Manager (`CExoResMan::RequestResource`).
 * 
 * Role:
 * Increments the demand/reference count for a `CRes` handle managed by `CExoResMan`. When the resource transitions from zero to one active demand, resolves its owning `CExoKeyTable`, acquires a reference on the backing packed file (BIF/ERF/MOD archive) via virtual `AddRef`, and registers the resource in the manager's demand list.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EDI`, `CExoResMan*`):
 *   - `+0x4c`: `CResDemandList m_aDemandList` — active demand tracking list.
 * - `CRes* pRes` (`[esp+0x8]` saved in `ESI`):
 *   - `+0x06`: `unsigned short m_nDemands` — active demand count.
 *   - `+0x08`: `unsigned long m_nResId` — packed resource identifier: bits `30..31` hold source type (`0` = indexed BIF, `1..2` = single-file archive), bits `20..29` hold the 10-bit BIF index.
 *   - `+0x0c`: `unsigned char m_nFlags` — bit `0x04` marks an invalid/locked resource that cannot be requested.
 * - `CExoKeyTable` returned by `GetKeyTable(pRes)`:
 *   - `+0x4c`: `CExoPackedFile** m_pPackedFiles` — array of packed-file interfaces (vtable `+0x04` = `AddRef`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` if `pRes` is null or `(pRes->m_nFlags & 4)` is set.
 * 2. Fast-paths already-demanded resources (`m_nDemands > 0`): increments `m_nDemands` and returns `1`.
 * 3. Resolves `pKeyTable = GetKeyTable(pRes)`; returns `0` if missing.
 * 4. Inspects `nSourceType = pRes->m_nResId >> 30`: if `0`, calls `AddRef()` on `m_pPackedFiles[(nResId >> 20) & 0x3ff]`; if `1` or `2`, calls `AddRef()` on `m_pPackedFiles[0]`.
 * 5. If `m_nDemands <= 0`, resets `m_nDemands = 0` and adds `pRes` to `m_aDemandList`; then increments `m_nDemands` and returns `1`.
 * 
 * Edge Cases & Codegen:
 * - Splitting the null/flag guards and structuring `if (nSourceType != 0) { if (nSourceType > 0 && nSourceType <= 2) ... } else ...` matches MSVC 7.1's exact inline `return 0` placement and shared virtual `AddRef()` tail block.
 */

class CExoPackedFile {
public:
    virtual void Pad00();
    virtual void AddRef();
};

struct CExoKeyTable {
    unsigned char m_pad00[0x4c];
    CExoPackedFile** m_pPackedFiles;
};

struct CRes {
    unsigned char m_pad00[0x06];
    unsigned short m_nDemands;
    unsigned long m_nResId;
    unsigned char m_nFlags;
};

class CResDemandList {
public:
    void AddResource(CRes* pRes);
};

class CExoResMan {
public:
    unsigned char m_pad00[0x4c];
    CResDemandList m_aDemandList;

    CExoKeyTable* GetKeyTable(CRes* pRes);
    int RequestResource(CRes* pRes);
};

int CExoResMan::RequestResource(CRes* pRes) {
    if (!pRes) {
        return 0;
    }
    if (pRes->m_nFlags & 4) {
        return 0;
    }

    if (pRes->m_nDemands > 0) {
        pRes->m_nDemands++;
        return 1;
    }

    CExoKeyTable* pKeyTable = this->GetKeyTable(pRes);
    if (!pKeyTable) {
        return 0;
    }

    unsigned long nResId = pRes->m_nResId;
    unsigned long nSourceType = nResId >> 30;
    if (nSourceType != 0) {
        if (nSourceType > 0 && nSourceType <= 2) {
            pKeyTable->m_pPackedFiles[0]->AddRef();
        }
    } else {
        pKeyTable->m_pPackedFiles[(nResId >> 20) & 0x3ff]->AddRef();
    }

    if (pRes->m_nDemands <= 0) {
        pRes->m_nDemands = 0;
        this->m_aDemandList.AddResource(pRes);
    }
    pRes->m_nDemands++;
    return 1;
}
