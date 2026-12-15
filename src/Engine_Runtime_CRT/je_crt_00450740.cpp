// Function: je_crt_00450740
// Address:  0x00450740 (309 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:51:39.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00450740
/*
 * Notes:
 * CSpawnCrustController::SetSpawnCrustByRow (Engine_Runtime_CRT.cpp, __thiscall, 309 B) looks up a creature's "SpawnCrust" visual crust effect ID from 2DA table index 3 and transitions the owner's active crust effect when the ID changes.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`CSpawnCrustController*` in `ecx`/`esi`): `m_pOwner` (`+0x00`, `CCreatureOwner*` holding `CObjectId m_idObject` at `+0x54`) and `m_nCrustId` (`+0x2c`, `int32_t`).
 * - `nRow` (`int32_t`, stack arg `[esp+0x2c]`): 2DA row index for the creature appearance.
 * - Globals: `g_p2DAManager` (`m_pTables` at `+0x00`, bounds-checked at index 3 against `m_nCount` at `+0x04` with `../commoninclude\exobase.h` line `0x72b` assert) and `g_pExoBase` (`m_pDebug` at `+0x08`).
 * 
 * Algorithm & Edge Cases:
 * 1. Retrieves 2DA table 3; returns `0` if either the table or `m_pOwner` is null.
 * 2. Reads column `"SpawnCrust"` via a block-scoped 12-byte `CExoStringEx` (SEH state 0); returns `0` if the lookup fails.
 * 3. If `m_nCrustId != nCrustId`, stops the old crust (`StopCrustEffect`), updates `m_nCrustId = nCrustId`, and starts the new crust (`StartCrustEffect(..., 0, -2, 1, 1, 1)`), returning `0` on failure and `1` otherwise.
 * 
 * Compiler Codegen:
 * `CCreatureOwner::GetObjectId()` returning `CObjectId` by value (with self-assignment guard in the copy constructor) causes MSVC 7.1 `/O2` to RVO-construct directly into the call-argument stack slot with exact `eax`/`ecx`/`edx` coloring.
 */

#include "je_common.h"

struct CExoStringEx {
    char *m_sString;
    uint32_t m_nLen;
    uint32_t m_nAllocTag;
    CExoStringEx(const char *psz);
    ~CExoStringEx();
};

struct CObjectId {
    int32_t m_nId;
    CObjectId(const CObjectId &other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct C2DA {
    int32_t GetINTEntry(int32_t nRow, const CExoStringEx &sCol, int32_t *pOut);
};

struct CExoArrayList2DA {
    int32_t m_nAllocated;
    int32_t m_nCount;
    int32_t m_nPad08;
    C2DA **m_pElements;
};

struct C2DAManager {
    CExoArrayList2DA *m_pTables;
};

struct CExoDebug {
    void AssertFail(int32_t nLine, const char *pszFile, const char *pszMsg);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug *m_pDebug;
};

extern C2DAManager *g_p2DAManager;
extern CExoBase *g_pExoBase;

void StopCrustEffect(CObjectId idTarget, int32_t nCrustId, int32_t nFlag);
int32_t StartCrustEffect(int32_t nCrustId, CObjectId idTarget, int32_t nParam1, int32_t nParam2, int32_t nParam3, int32_t nParam4, int32_t nParam5);

struct CCreatureOwner {
    uint8_t m_pad00[0x54];
    CObjectId m_idObject;
    CObjectId GetObjectId() const { return m_idObject; }
};

struct CSpawnCrustController {
    CCreatureOwner *m_pOwner;
    uint8_t m_pad04[0x28];
    int32_t m_nCrustId;
    int32_t SetSpawnCrustByRow(int32_t nRow);
};

int32_t CSpawnCrustController::SetSpawnCrustByRow(int32_t nRow) {
    int32_t nCrustId = -1;
    CExoArrayList2DA *pTables = g_p2DAManager->m_pTables;
    if (pTables->m_nCount <= 3) {
        g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
    }
    C2DA *p2DA = pTables->m_pElements[3];
    if (!p2DA || !m_pOwner) {
        return 0;
    }
    bool bFail;
    {
        CExoStringEx sCol("SpawnCrust");
        bFail = !p2DA->GetINTEntry(nRow, sCol, &nCrustId);
    }
    if (bFail) {
        return 0;
    }
    if (m_nCrustId != nCrustId) {
        StopCrustEffect(m_pOwner->GetObjectId(), m_nCrustId, 0);
        m_nCrustId = nCrustId;
        if (!StartCrustEffect(m_nCrustId, m_pOwner->GetObjectId(), 0, -2, 1, 1, 1)) {
            return 0;
        }
    }
    return 1;
}
