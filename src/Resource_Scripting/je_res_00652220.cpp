// Function: je_res_00652220
// Address:  0x00652220 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:53:00.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652220
/*
 * Notes:
 * Reads a 3D vector field (GFF field type `17` / `0x11`, `GFF_VECTOR`) from an Aurora GFF structure (`CResGFF::ReadFieldVECTOR`), returning the parsed `Vector3` by value or a caller-supplied default on failure.
 * 
 * Subsystem & Signature:
 * - Part of the BioWare Aurora GFF resource reader (`Resource_Scripting.cpp` / `.\resgff.cpp`, line `2282` / `0x8ea`), called across AI, animation, and game object loaders.
 * - `__thiscall Vector3 CResGFF::ReadFieldVECTOR(CResStruct* pStructure, char* szFieldID, int& bSuccess, const Vector3& vDefault)` (`ret 0x14`, with hidden `sret` pointer at `[esp+0xc]`).
 * - Calls `CResGFF::GetFieldByLabel` (`0x00651610`), `CResGFF::GetField` (`0x006505a0`), `CResGFF::GetDataField` (`0x00650630`), and `CExoDebug::WriteToErrorFile` (`0x005a3290`) via `g_pExoBase` (`0x0076c588`, `m_pDebug` at `+0x8`).
 * 
 * Algorithm & Edge Cases:
 * 1. Returns `vDefault` with `bSuccess = 0` immediately if `pStructure` or `szFieldID` is null.
 * 2. Looks up the field by label and verifies it exists; if `pField->m_nType == 17`, fetches its raw payload and byte length `nSize` via `GetDataField`.
 * 3. If `pData != NULL && nSize >= 12` (unsigned compare `jb`), sets `bSuccess = 1` and copies the 12-byte `Vector3` into the hidden return slot; otherwise sets `bSuccess = 0` and returns `vDefault`.
 * 4. If the field exists with an unexpected type, logs an error at `.\resgff.cpp:2282` before returning `vDefault` with `bSuccess = 0`.
 * 
 * Compiler Codegen Notes:
 * - Placing the explicit `bSuccess = 0; return vDefault;` inside the `pField->m_nType == 17` block prevents MSVC 7.1 from merging the two failure return epilogues and reproduces the exact scratch register phase and parameter slot reuse (`nSize` aliasing `pStructure` at `[esp+0x10]`).
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct {
    uint32_t m_nId;
};

struct CResGFFField {
    uint32_t m_nType;
};

struct CResGFF {
    uint32_t GetFieldByLabel(CResStruct* pStructure, char* szFieldID);
    CResGFFField* GetField(CResStruct* pStructure, uint32_t nFieldIndex);
    void* GetDataField(CResGFFField* pField, uint32_t& nSize);

    Vector3 ReadFieldVECTOR(CResStruct* pStructure, char* szFieldID, int& bSuccess, const Vector3& vDefault);
};

Vector3 CResGFF::ReadFieldVECTOR(CResStruct* pStructure, char* szFieldID, int& bSuccess, const Vector3& vDefault) {
    if (!pStructure || !szFieldID) {
        bSuccess = 0;
        return vDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStructure, szFieldID);
    CResGFFField* pField = GetField(pStructure, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 17) {
            uint32_t nSize;
            void* pData = GetDataField(pField, nSize);
            if (pData && nSize >= 12) {
                bSuccess = 1;
                return *(Vector3*)pData;
            }
            bSuccess = 0;
            return vDefault;
        }
        g_pExoBase->m_pDebug->WriteToErrorFile(2282, ".\\resgff.cpp", 0);
    }

    bSuccess = 0;
    return vDefault;
}
