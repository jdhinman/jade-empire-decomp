// Function: je_res_00652b20
// Address:  0x00652b20 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:29.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652b20
/*
 * Notes:
 * Writes an arbitrary binary blob (GFF field type 13 / 0x0d VOID) into a CResStruct inside a BioWare Aurora GFF resource (CResGFF::WriteFieldVOID in Resource_Scripting.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (CResStruct* pStruct, const void* pData, uint32_t nSize, const char* szFieldName), returning int (1 on success, 0 on failure; ret 0x10).
 * - CResGFF fields: uint8_t* m_pFieldDataBlock at +0x5c, int m_bLoaded at +0x98.
 * - CResGFFField: uint32_t m_dwDataOrOffset at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pStruct != NULL and szFieldName != NULL; returns 0 if either is NULL.
 * 2. If m_bLoaded != 0, prepares the GFF buffer for mutation by calling InitializeForWriting().
 * 3. Adds a new GFF field of type 13 (VOID) to pStruct under szFieldName via AddField(pStruct, szFieldName, 13); returns 0 on allocation failure.
 * 4. Allocates nSize + 4 bytes in the field data block via AllocateFieldData(0xffffffff, 0, nSize + 4); returns 0 if allocation fails.
 * 5. Stores the relative offset (pDest - m_pFieldDataBlock) in pField->m_dwDataOrOffset, writes the 4-byte length prefix nSize at pDest[0..3], copies nSize bytes from pData into pDest + 4 via inline memcpy (rep movsd/movsb), and returns 1.
 */

#include "je_common.h"
#include <string.h>

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_dwDataOrOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x5c];
    uint8_t* m_pFieldDataBlock;
    unsigned char m_pad60[0x38];
    int m_bLoaded;

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, const char* szFieldName, uint32_t nType);
    uint8_t* AllocateFieldData(uint32_t nOffset, int bZero, uint32_t nSize);

    int WriteFieldVOID(CResStruct* pStruct, const void* pData, uint32_t nSize, const char* szFieldName);
};

int CResGFF::WriteFieldVOID(CResStruct* pStruct, const void* pData, uint32_t nSize, const char* szFieldName) {
    if (pStruct == NULL || szFieldName == NULL) {
        return 0;
    }
    if (m_bLoaded != 0) {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pStruct, szFieldName, 13);
    if (pField == NULL) {
        return 0;
    }
    uint8_t* pDest = AllocateFieldData(0xffffffff, 0, nSize + 4);
    if (pDest == NULL) {
        return 0;
    }
    pField->m_dwDataOrOffset = (uint32_t)(pDest - m_pFieldDataBlock);
    *(uint32_t*)pDest = nSize;
    memcpy(pDest + 4, pData, nSize);
    return 1;
}
