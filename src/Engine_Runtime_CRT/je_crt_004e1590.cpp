// Function: je_crt_004e1590
// Address:  0x004e1590 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:43:43.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1590
/*
 * Notes:
 * Deserializes a CLootItemEntry record from a BioWare GFF resource structure in the Aurora game/inventory subsystem.
 * 
 * Parameters & Struct Layout:
 * - this (CLootItemEntry* in ECX): uint16_t m_wItemId (+0x0), uint8_t m_nType (+0x2), uint8_t m_nCount (+0x3), int m_nCondVariable (+0x4).
 * - pGff (CResGFF*): GFF reader instance providing ReadFieldWORD, ReadFieldBYTE, and ReadFieldINT.
 * - pStruct (CResStruct*): target GFF struct node containing the item fields.
 * - Return value (int): always returns 1.
 * 
 * Algorithm & Side Effects:
 * - Initializes local int bSuccess = 1 and sequentially reads four GFF fields with defaults:
 *   - "ItemId" (WORD, default 0) -> m_wItemId
 *   - "Count" (BYTE, default 0) -> m_nCount
 *   - "Type" (BYTE, default 0) -> m_nType
 *   - "CondVariable" (INT, default -1) -> m_nCondVariable
 * - Returns 1 unconditionally regardless of individual field success flags.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 allocates a single 4-byte stack slot (push ecx) for bSuccess, caches pGff in EBX, pStruct in EDI, and this in ESI, interleaving each field write with the argument setup for the next CResGFF::ReadField* call.
 */

#include "je_common.h"

struct CResStruct;

class CResGFF {
public:
    uint16_t ReadFieldWORD(CResStruct* pStruct, const char* szFieldName, int& bSuccess, uint16_t wDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szFieldName, int& bSuccess, uint8_t nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szFieldName, int& bSuccess, int nDefault);
};

class CLootItemEntry {
public:
    uint16_t m_wItemId;
    uint8_t m_nType;
    uint8_t m_nCount;
    int m_nCondVariable;

    int LoadFromGff(CResGFF* pGff, CResStruct* pStruct);
};

int CLootItemEntry::LoadFromGff(CResGFF* pGff, CResStruct* pStruct) {
    int bSuccess = 1;
    m_wItemId = pGff->ReadFieldWORD(pStruct, "ItemId", bSuccess, 0);
    m_nCount = pGff->ReadFieldBYTE(pStruct, "Count", bSuccess, 0);
    m_nType = pGff->ReadFieldBYTE(pStruct, "Type", bSuccess, 0);
    m_nCondVariable = pGff->ReadFieldINT(pStruct, "CondVariable", bSuccess, -1);
    return 1;
}
