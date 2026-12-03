// Function: je_res_00651090
// Address:  0x00651090 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:28:08.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651090
/*
 * Notes:
 * Purpose: CResGFF::GetListElement (sub_00651090 in Resource_Scripting.cpp) resolves the nIndex-th element of a BioWare GFF v3.2 list (CResList) and writes the resulting GFF struct index into the output CResStruct, returning 1 on success or 0 on failure.
 * 
 * Struct Layout & Offsets:
 * - CResGFF (this in ecx): offset 0x40 holds CResGFFHeader* m_pFileHeader.
 * - CResGFFHeader: offset 0x0c holds uint32_t m_nStructCount (standard GFF v3.2 header field following FileType, FileVersion, and StructOffset).
 * - CResStruct (arg1): offset 0x00 holds uint32_t m_nStructIndex, initialized to 0xFFFFFFFF whenever pStruct is non-null.
 * - CResList (arg2): offset 0x00 holds m_nStructIndex and offset 0x04 holds uint32_t m_nFieldIndex, passed alongside pList to je_res_006505a0 (GetField).
 * - CResGFFField: offset 0x00 holds uint32_t m_nType, checked against 0xF (GFF_LIST).
 * - CResGFFListData (returned by je_res_00650670 / GetListData): offset 0x00 holds uint32_t m_nCount and offset 0x04+ holds the uint32_t m_anIndices[] array of struct indices.
 * - Error system global: dereferenced global pointer -> offset 0x08 holds logger object; Report(0x61B, file, 0) is called when the field type is not 0xF.
 * 
 * ABI & Codegen Rationale:
 * - Standard MSVC .NET 2003 __thiscall member function taking 3 stack arguments (ret 0xc) with ecx = this and int return value in eax (1/0).
 * - Because pStruct is immediately copied into edi and never reloaded from the stack, MSVC 7.1 (/O2 /Oy) coalesces the address-taken local uint32_t nDataSize into pStruct's dead stack argument slot [esp+0xc] with zero extra stack allocation.
 * - Structuring the type check as if (pField->m_nType == 0xF) places the error logger call at the bottom of the function so the jne branch jumps to the cold block and falls straight into the return-0 epilogue.
 * - Reading nStructIndex = pListData->m_anIndices[nIndex] after the byte-size check (nDataSize >= nIndex * 4 + 8) and before comparing nIndex < pListData->m_nCount emits the exact load scheduled between cmp edx, [eax] and jae.
 * 
 * Edge Cases:
 * - Returns 0 if pStruct is NULL (without dereferencing it).
 * - Sets pStruct->m_nStructIndex = 0xFFFFFFFF before validating pList, so all subsequent failure paths leave the output struct in an invalid sentinel state.
 * - Rejects out-of-bounds indices via three unsigned checks: raw list-indices buffer length (nDataSize < nIndex * 4 + 8), list element count (nIndex >= m_nCount), and global GFF header struct count (nStructIndex >= m_pFileHeader->m_nStructCount).
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResList {
    uint32_t m_nStructIndex;
    uint32_t m_nFieldIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResGFFHeader {
    char m_pFileType[4];
    char m_pFileVersion[4];
    uint32_t m_nStructOffset;
    uint32_t m_nStructCount;
};

struct CResGFFListData {
    uint32_t m_nCount;
    uint32_t m_anIndices[1];
};

struct CErrorLogger {
    void Report(int line, const char* file, int flag);
};

struct CErrorSystem {
    uint32_t pad0;
    uint32_t pad4;
    CErrorLogger* m_pLogger;
};

extern CErrorSystem* g_pErrorSystem;

class CResGFF {
public:
    uint8_t pad0[0x40];
    CResGFFHeader* m_pFileHeader;

    CResGFFField* GetField(CResList* pList, uint32_t nFieldIndex);
    CResGFFListData* GetListData(CResGFFField* pField, uint32_t* pOutSize);
    int sub_00651090(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
};

int CResGFF::sub_00651090(CResStruct* pStruct, CResList* pList, uint32_t nIndex) {
    if (!pStruct) {
        return 0;
    }
    pStruct->m_nStructIndex = 0xFFFFFFFF;
    if (!pList) {
        return 0;
    }
    CResGFFField* pField = GetField(pList, pList->m_nFieldIndex);
    if (!pField) {
        return 0;
    }
    if (pField->m_nType == 0xF) {
        uint32_t nDataSize;
        CResGFFListData* pListData = GetListData(pField, &nDataSize);
        if (pListData) {
            if (nDataSize >= nIndex * 4 + 8) {
                uint32_t nStructIndex = pListData->m_anIndices[nIndex];
                if (nIndex < pListData->m_nCount && nStructIndex < m_pFileHeader->m_nStructCount) {
                    pStruct->m_nStructIndex = nStructIndex;
                    return 1;
                }
            }
        }
        return 0;
    }
    g_pErrorSystem->m_pLogger->Report(0x61B, "Resource_Scripting.cpp", 0);
    return 0;
}
