// Function: je_res_006528c0
// Address:  0x006528c0 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:15:24.175Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006528c0
/*
 * Notes:
 * Serializes a CExoLocString field (GFF field type 0x12) into a BioWare Aurora GFF resource structure.
 * 
 * Signature: __thiscall int32_t CResGFF::WriteFieldCExoLocString(CResStruct* pStruct, CExoLocStringObj& value, char* szLabel) (ret 0xc; returns 1 on success, 0 on failure).
 * 
 * Key Struct Offsets:
 * - CResGFF: unsigned char* m_pDataBlock at +0x5c (base pointer for computing field data offsets), int32_t m_bReadOnly at +0x98.
 * - CResGFFField: uint32_t m_nDataOrDataOffset at +0x08.
 * - CExoLocString: CExoString m_sText at +0x00 (12 bytes), int32_t m_nStrRef at +0x0c.
 * 
 * Algorithm & Binary Format:
 * 1. Validates pStruct != 0 and szLabel != 0; if m_bReadOnly != 0, converts the GFF to writable mode via PrepareForWrite (0x006506b0).
 * 2. Creates a GFF field of type 0x12 (CExoLocString) via AddField (0x00651720).
 * 3. Computes payload size: 4 bytes for the StrRef, or (nStrLen + 8) bytes when value.GetStrRef() == -1 (copying value.m_sText into local sTemp via 0x00653700 and querying GetLength via 0x006540a0).
 * 4. Allocates (nTotalSize + 4) bytes via AddDataField(-1, 0, nTotalSize + 4) (0x00650b80), stores (pData - m_pDataBlock) in pField->m_nDataOrDataOffset, and writes [uint32 nTotalSize][int32 nStrRef], followed by [uint32 nStrLen][char data[nStrLen]] via CStr (0x00653f10) and inlined rep movsd/movsb memcpy when StrRef == -1.
 * 
 * Codegen: Using inline CExoLocString::GetStrRef() reproduces both the mov eax,[esi+0xc]; cmp eax,-1 check and the exact ebp/esi/ebx register coloring across all 104 instructions.
 */

#include "je_common.h"
#include <string.h>

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj();
    ~CExoStringObj();

    CExoStringObj& operator=(const CExoStringObj& other);
    uint32_t GetLength();
    const char* CStr();
};

class CExoLocStringObj {
public:
    CExoStringObj m_sText;
    int32_t m_nStrRef;
    int32_t m_bCustom;
    int32_t GetStrRef() { return m_nStrRef; }
};

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x5c];
    unsigned char* m_pDataBlock;
    unsigned char m_pad60[0x38];
    int32_t m_bReadOnly;

    void PrepareForWrite();
    CResGFFField* AddField(CResStruct* pStruct, char* szLabel, uint32_t nType);
    unsigned char* AddDataField(int32_t nUnused, uint32_t nOffset, uint32_t nSize);

    int32_t WriteFieldCExoLocString(CResStruct* pStruct, CExoLocStringObj& value, char* szLabel);
};

int32_t CResGFF::WriteFieldCExoLocString(CResStruct* pStruct, CExoLocStringObj& value, char* szLabel) {
    uint32_t nStrLen = 0;
    CExoStringObj sTemp;

    if (pStruct == 0 || szLabel == 0) {
        return 0;
    }

    if (m_bReadOnly != 0) {
        PrepareForWrite();
    }

    CResGFFField* pField = AddField(pStruct, szLabel, 0x12);
    if (pField == 0) {
        return 0;
    }

    uint32_t nTotalSize = 4;
    if (value.GetStrRef() == -1) {
        sTemp = value.m_sText;
        nStrLen = sTemp.GetLength();
        nTotalSize += nStrLen + 4;
    }

    unsigned char* pData = AddDataField(-1, 0, nTotalSize + 4);
    if (pData == 0) {
        return 0;
    }

    pField->m_nDataOrDataOffset = (uint32_t)(pData - m_pDataBlock);
    *(uint32_t*)pData = nTotalSize;
    pData += 4;
    *(int32_t*)pData = value.GetStrRef();
    pData += 4;

    if (value.GetStrRef() == -1) {
        *(uint32_t*)pData = nStrLen;
        pData += 4;
        memcpy(pData, sTemp.CStr(), nStrLen);
    }

    return 1;
}
