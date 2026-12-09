// Function: je_res_00652300
// Address:  0x00652300 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:03:35.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652300
/*
 * Notes:
 * Role / Subsystem:
 * `CResGFF::ReadFieldVOID` reads a binary blob (`GFF_VOID`, field type 13) from a BioWare GFF structure (`CResGFF` in `.\resgff.cpp`) into a caller-supplied destination buffer, clamping the copy to the caller's buffer capacity and reporting success via an output flag. Called from `0x004B2950`, `0x004B3F20`, `0x004D8540`, and `0x00694D20`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CResGFF`.
 * - Stack arguments (`ret 0x18`, 6 arguments):
 *   - `pStruct` (`+0x04`): GFF struct handle (`CResStruct*`).
 *   - `pOutBuf` (`+0x08`): destination buffer receiving the VOID bytes.
 *   - `nBufSize` (`+0x0C`): maximum byte capacity of `pOutBuf`.
 *   - `szFieldName` (`+0x10`): field label string.
 *   - `pbSuccess` (`+0x14`): pointer to `int32_t` receiving `1` on success or `0` on failure.
 *   - `pDefault` (`+0x18`): fallback pointer returned on failure.
 * - `CResGFFField + 0x00`: `uint32_t m_nType` (must be `13` for VOID; mismatches trigger `CExoDebug::Assert(0x91E, ".\\resgff.cpp", 0)` via `g_pExoBase` at `0x0076C588`).
 * - Callees: `GetFieldByLabel` (`0x00651610`), `GetField` (`0x006505A0`), `GetFieldDataPtr` (`0x00650630`).
 * 
 * Algorithm & Compiler Codegen:
 * Validates `pStruct`, `szFieldName`, and `pOutBuf`, looks up the field, checks `pField->m_nType == 13`, fetches the length-prefixed VOID payload (`uint32_t nVoidSize` followed by payload bytes), verifies `nAvailableSize >= 4` and `nAvailableSize >= nVoidSize + 4`, sets `*pbSuccess = 1`, copies `min(nVoidSize, nBufSize)` bytes with inlined `memcpy`, and returns `pOutBuf`. MSVC 7.1 `/O2` reuses the dead `pStruct` parameter slot (`[esp+0x10]`) for `&nAvailableSize` (zero-byte local frame) and nests the `pField` / `m_nType == 13` checks cleanly, matching all 83 instructions.
 */

#include "je_common.h"
#include <string.h>

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
};

struct CResGFF {
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldName);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    void* GetFieldDataPtr(CResGFFField* pField, uint32_t* pnDataSize);

    void* ReadFieldVOID(
        CResStruct* pStruct,
        void* pOutBuf,
        uint32_t nBufSize,
        const char* szFieldName,
        int32_t* pbSuccess,
        void* pDefault);
};

void* CResGFF::ReadFieldVOID(
    CResStruct* pStruct,
    void* pOutBuf,
    uint32_t nBufSize,
    const char* szFieldName,
    int32_t* pbSuccess,
    void* pDefault)
{
    if (!pStruct || !szFieldName || !pOutBuf) {
        *pbSuccess = 0;
        return pDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldName);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 13) {
            uint32_t nAvailableSize;
            uint32_t* pData = (uint32_t*)GetFieldDataPtr(pField, &nAvailableSize);
            if (!pData || nAvailableSize < 4) {
                *pbSuccess = 0;
                return pDefault;
            }

            uint32_t nVoidSize = *pData;
            if (nAvailableSize < nVoidSize + 4) {
                *pbSuccess = 0;
                return pDefault;
            }

            *pbSuccess = 1;
            uint32_t nCopySize = (nVoidSize < nBufSize) ? nVoidSize : nBufSize;
            memcpy(pOutBuf, pData + 1, nCopySize);
            return pOutBuf;
        }

        g_pExoBase->m_pDebug->Assert(0x91E, ".\\resgff.cpp", 0);
    }

    *pbSuccess = 0;
    return pDefault;
}
