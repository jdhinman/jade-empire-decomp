// Function: je_res_00651db0
// Address:  0x00651db0 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:35:21.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651db0
/*
 * Notes:
 * Implements `CResGFF::ReadFieldCResRef` in the Aurora GFF resource reader (`resgff.cpp`, assertion at line 2051 / `0x803`, `Resource_Scripting.cpp`, `__thiscall`, `ret 0x14`, called broadly across AI, game logic, and renderer loaders).
 * 
 * Parameters (`__thiscall`, returning 16-byte `CResRef` by value via hidden sret pointer):
 * - `pStruct` (`[esp+0x10]`): GFF struct node containing the requested field.
 * - `pszFieldID` (`[esp+0x14]`): NUL-terminated field label string (up to 16 chars in GFF).
 * - `bSuccess` (`[esp+0x18]`): Output `int&` set to `1` on valid read and `0` on missing/invalid/truncated field.
 * - `resDefault` (`[esp+0x1c]`): Fallback `const CResRef&` copied into the return slot whenever `bSuccess` is `0`.
 * 
 * Algorithm & side effects:
 * 1. Validates `pStruct` and `pszFieldID` are non-null; otherwise sets `bSuccess = 0` and returns `resDefault`.
 * 2. Resolves the field index via `GetFieldByLabel(pStruct, pszFieldID)` (`0x00651610`) and fetches `CResGFFField* pField = GetField(pStruct, nFieldIndex)` (`0x006505a0`).
 * 3. If `pField` exists and `pField->m_nType == 11` (`GFF_RESREF`):
 *    - Fetches the variable-length field buffer and byte size via `GetDataField(pField, &nRawSize)` (`0x00650630`).
 *    - Validates `pData != NULL`, `nSize >= 1`, and `nSize >= (uint32_t)pData[0] + 1` (1-byte length prefix followed by ASCII ResRef bytes).
 *    - Sets `bSuccess = 1` and constructs the returned `CResRef` directly in the caller's sret buffer via `CResRef::CResRef(const char*, uint8_t)` (`0x00654d40`).
 * 4. If `pField` exists with a different type, triggers `g_pExoBase->m_pDebug->Assert(0x803, ".\\resgff.cpp", 0)` (`0x005a3290`), sets `bSuccess = 0`, and returns `resDefault`.
 * 
 * Compiler codegen notes:
 * - Scoping the address-taken `nRawSize` around `GetDataField` allows MSVC 7.1 `/O2 /G7` to coalesce both `nRawSize` and the spilled `nLen` byte onto the dead `pStruct` parameter slot (`[esp+0x10]`), achieving a 0-frame 100% match across all 74 instructions.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResRefVal {
    char m_resRef[16];

    CResRefVal(const char* pData, uint8_t nLength);
};

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
};

struct CResGFF {
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* pszFieldID);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    uint8_t* GetDataField(CResGFFField* pField, uint32_t* pOutSize);

    CResRefVal ReadFieldCResRef(CResStruct* pStruct, const char* pszFieldID, int& bSuccess, const CResRefVal& resDefault);
};

CResRefVal CResGFF::ReadFieldCResRef(
    CResStruct* pStruct,
    const char* pszFieldID,
    int& bSuccess,
    const CResRefVal& resDefault)
{
    if (!pStruct || !pszFieldID) {
        bSuccess = 0;
        return resDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, pszFieldID);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 11) {
            uint32_t nSize;
            uint8_t* pData;
            {
                uint32_t nRawSize;
                pData = GetDataField(pField, &nRawSize);
                nSize = nRawSize;
            }
            if (!pData || nSize < 1) {
                bSuccess = 0;
                return resDefault;
            }
            uint8_t nLen = pData[0];
            if (nSize < (uint32_t)nLen + 1) {
                bSuccess = 0;
                return resDefault;
            }
            bSuccess = 1;
            return CResRefVal((const char*)(pData + 1), nLen);
        }
        g_pExoBase->m_pDebug->Assert(0x803, ".\\resgff.cpp", 0);
    }

    bSuccess = 0;
    return resDefault;
}
