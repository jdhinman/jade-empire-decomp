// Function: je_res_00652650
// Address:  0x00652650 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:55:43.975Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652650
/*
 * Notes:
 * CResGFF::WriteFieldINT (Resource_Scripting.cpp, VA 0x00652650, 76 bytes) writes a 32-bit signed integer field (GFF field type 5, GFF_TYPE_INT) into a BioWare GFF (Generic File Format) structure. Called widely across savegame, game-logic, and UI serialization routines (0x00423970, 0x00426640, 0x00456550, 0x0045a640, 0x00466140, 0x0046bf60), this __thiscall method takes three stack arguments: CResStruct* pStruct ([esp+0x4]), int32_t nValue ([esp+0x8]), and char* szFieldID ([esp+0xC]), cleaned via ret 0xC, returning 1 on success or 0 on failure.
 * 
 * Struct layout and callees:
 * - CResGFF (+0x98): int32_t m_bLoadedFromFile (non-zero when the GFF buffer is currently in read-only loaded form and must be unpacked for writing).
 * - CResGFF::InitializeForWriting (VA 0x006506b0): __thiscall converting a loaded GFF resource into mutable writeable tables.
 * - CResGFF::AddField (VA 0x00651720): __thiscall taking (CResStruct* pStruct, char* szFieldID, uint32_t nFieldType) and returning a pointer to the allocated CResGFFField entry, or null on failure.
 * - CResGFFField (+0x08): int32_t m_nDataOrDataOffset (stores the 32-bit integer value inline for GFF_TYPE_INT fields).
 * 
 * Algorithm & compiler codegen:
 * The method first checks pStruct and szFieldID for null, returning 0 immediately if either is missing. If m_bLoadedFromFile is non-zero, it calls InitializeForWriting(). It then calls AddField(pStruct, szFieldID, 5); if allocation fails, it returns 0. Otherwise it writes nValue directly into pField->m_nDataOrDataOffset (+0x08) and returns 1. MSVC 7.1 (/O2) assigns pStruct to EBX, this to ESI, and szFieldID to EDI, reusing ECX across the InitializeForWriting() call and sharing a single failure epilogue across all three null checks.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nId;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    int32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    uint8_t m_pad00[0x98];
    int32_t m_bLoadedFromFile;

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, char* szFieldID, uint32_t nFieldType);
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, char* szFieldID);
};

int32_t CResGFF::WriteFieldINT(CResStruct* pStruct, int32_t nValue, char* szFieldID) {
    if (pStruct == 0 || szFieldID == 0) {
        return 0;
    }
    if (m_bLoadedFromFile != 0) {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pStruct, szFieldID, 5);
    if (pField == 0) {
        return 0;
    }
    pField->m_nDataOrDataOffset = nValue;
    return 1;
}
