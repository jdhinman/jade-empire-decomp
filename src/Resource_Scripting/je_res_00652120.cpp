// Function: je_res_00652120
// Address:  0x00652120 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:32:44.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652120
/*
 * Notes:
 * CResGFF::ReadFieldQUATERNION (VA 0x00652120, Resource_Scripting.cpp / resgff.cpp) reads a 16-byte GFF Orientation/Quaternion field (GFF field type 16) from a GFF structure by field label, falling back to a caller-supplied default quaternion when the field is absent, malformed, or mismatched in type.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResGFF archive instance.
 * - Hidden sret pointer ([esp+4]): destination Quaternion* returned in EAX (ret 0x14).
 * - pStructure ([esp+8]): CResStruct* container to search.
 * - szFieldID ([esp+12]): field label string.
 * - bSuccess ([esp+16]): int32_t& output set to 1 on success, 0 on failure.
 * - qDefault ([esp+20]): const Quaternion& fallback value returned on failure.
 * - CResGFFField +0x00: uint32_t m_nType (16 = GFF Orientation/Quaternion).
 * 
 * Algorithm & Side Effects:
 * 1. If pStructure or szFieldID is null, sets bSuccess = 0 and returns qDefault.
 * 2. Resolves the field index via GetFieldByLabel (0x00651610) and fetches the descriptor via GetField (0x006505a0).
 * 3. If found and m_nType == 16, calls GetDataField(pField, nSize) (0x00650630); if non-null and nSize >= 16, sets bSuccess = 1 and returns *(Quaternion*)pData, else sets bSuccess = 0 and returns qDefault.
 * 4. On type mismatch, logs an error via CExoDebug::WriteToErrorFile(0x8B5, ".\\resgff.cpp", 0) (0x005a3290), sets bSuccess = 0, and returns qDefault.
 * 
 * Compiler Codegen Notes:
 * The separate failure return inside the type-16 block causes MSVC 7.1 (/O2) to emit two distinct failure epilogues (at L51 and L67) and reuse the dead pStructure stack slot [esp+0x10] for the local uint32_t nSize reference.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int32_t nLine, const char* szFile, int32_t nFlag);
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

    Quaternion ReadFieldQUATERNION(CResStruct* pStructure, char* szFieldID, int32_t& bSuccess, const Quaternion& qDefault);
};

Quaternion CResGFF::ReadFieldQUATERNION(CResStruct* pStructure, char* szFieldID, int32_t& bSuccess, const Quaternion& qDefault) {
    if (!pStructure || !szFieldID) {
        bSuccess = 0;
        return qDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStructure, szFieldID);
    CResGFFField* pField = GetField(pStructure, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 16) {
            uint32_t nSize;
            void* pData = GetDataField(pField, nSize);
            if (pData && nSize >= 16) {
                bSuccess = 1;
                return *(Quaternion*)pData;
            }
            bSuccess = 0;
            return qDefault;
        }
        g_pExoBase->m_pDebug->WriteToErrorFile(0x8B5, ".\\resgff.cpp", 0);
    }

    bSuccess = 0;
    return qDefault;
}
