// Function: je_res_00652710
// Address:  0x00652710 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:56:00.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652710
/*
 * Notes:
 * CResGFF::WriteFieldFLOAT (VA 0x00652710, 76 bytes, Resource_Scripting.cpp) writes a 32-bit floating-point field (GFF field type 8 = GFF_FLOAT) into a BioWare Generic File Format (GFF) structure.
 * 
 * Parameters (__thiscall, this in ECX, ret 0xC):
 * - pStruct (stack +0x4): pointer to the target CResStruct handle receiving the field.
 * - fData (stack +0x8): 32-bit IEEE 754 float value to store inline in the GFF field record.
 * - szFieldID (stack +0xC): null-terminated field label string (up to 16 characters in GFF format).
 * 
 * Key Object Layout:
 * - CResGFF+0x98 m_bLoaded (int): non-zero when the GFF object is currently backed by a read-only/loaded resource buffer and must be converted for writing before mutation.
 * - CResGFFField+0x00 m_nType (uint32_t): GFF field type tag (8 for FLOAT).
 * - CResGFFField+0x04 m_nLabelIndex (uint32_t): index into the GFF label array.
 * - CResGFFField+0x08 m_nDataOrDataOffset / m_fData (uint32_t/float): inline 4-byte payload for simple GFF scalar types.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if either pStruct or szFieldID is null.
 * 2. If m_bLoaded is non-zero, calls InitializeForWriting() (VA 0x006506B0) to transition the GFF buffer into writable mode.
 * 3. Calls AddField(pStruct, szFieldID, 8) (VA 0x00651720) to allocate or locate the field record. Returns 0 if AddField fails.
 * 4. Stores fData directly into pField->m_fData (+0x08) and returns 1.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Oy) preserves pStruct in EBX, this in ESI, and szFieldID in EDI, interleaving push esi / push edi between test ebx, ebx and je. Because fData is simply copied into a 32-bit struct field without arithmetic, MSVC copies it via ECX (mov ecx, [esp+0x14]; mov [eax+0x8], ecx) without touching the x87 FPU, matching all 32 instructions with zero stack delta.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    union {
        uint32_t m_nDataOrDataOffset;
        float m_fData;
    };
};

class CResGFF {
public:
    unsigned char m_pad00[0x98];
    int m_bLoaded;

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, char* szFieldID, uint32_t nFieldType);

    int WriteFieldFLOAT(CResStruct* pStruct, float fData, char* szFieldID);
};

int CResGFF::WriteFieldFLOAT(CResStruct* pStruct, float fData, char* szFieldID) {
    if (pStruct == 0 || szFieldID == 0) {
        return 0;
    }

    if (m_bLoaded != 0) {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStruct, szFieldID, 8);
    if (pField == 0) {
        return 0;
    }

    pField->m_fData = fData;
    return 1;
}
