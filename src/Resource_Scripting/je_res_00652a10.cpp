// Function: je_res_00652a10
// Address:  0x00652a10 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:30.762Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652a10
/*
 * Notes:
 * Purpose: CResGFF::WriteFieldOrientation (sub_00652a10 in Resource_Scripting.cpp) serializes a 16-byte Quaternion (GFF field type 0x10 / Orientation) into a BioWare GFF structure and its field-data block, returning 1 on success and 0 on failure.
 * 
 * Struct Offsets & Callees:
 * - CResGFF +0x5c (m_pFieldData): base byte pointer of the GFF Field Data buffer; used to compute the relative offset (pData - m_pFieldData).
 * - CResGFF +0x98 (m_bLoaded): non-zero flag checked before writing; if set, calls this->je_res_006506b0() to prepare/reset write state while ecx still holds this.
 * - GffField +0x08 (m_nDataOrDataOffset): stores the 32-bit byte offset into m_pFieldData for the allocated 16-byte orientation payload.
 * - Callees: je_res_006506b0() (0-arg __thiscall), je_res_00651720(pStruct, szFieldID, 0x10) (creates/fetches the GffField entry of type 0x10), and je_res_00650b80(-1, 0, 0x10) (allocates 16 bytes in the Field Data block).
 * 
 * ABI & Codegen Rationale:
 * - __thiscall member function (ecx = this, 3 DWORD stack args, callee cleanup ret 0xc, 32-bit int32_t return value 0/1).
 * - Staging rValue into a local Quaternion before computing pField->m_nDataOrDataOffset and writing *reinterpret_cast<Quaternion*>(pData) reproduces the exact 0x10-byte local stack frame (sub esp, 0x10), 4-dword load into ecx/edx/ebx/ebp, spill of the 4th dword to [esp+0x1c] across the base-pointer subtraction, and interleaved epilogue pops.
 * 
 * Edge Cases:
 * - Returns 0 without modifying GFF buffers if pStruct or szFieldID is null, or if je_res_00651720 or je_res_00650b80 returns null. rValue is a const reference and is not null-checked.
 */

#include "je_common.h"

struct GffField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    uint8_t m_pad00[0x5c];
    uint8_t* m_pFieldData;
    uint8_t m_pad60[0x38];
    uint32_t m_bLoaded;

    void je_res_006506b0();
    GffField* je_res_00651720(void* pStruct, const char* szFieldID, uint32_t nType);
    uint8_t* je_res_00650b80(int32_t nIndex, int32_t nUnused, uint32_t nSize);

    int32_t sub_00652a10(void* pStruct, const Quaternion& rValue, const char* szFieldID);
};

int32_t CResGFF::sub_00652a10(void* pStruct, const Quaternion& rValue, const char* szFieldID) {
    if (!pStruct || !szFieldID) {
        return 0;
    }
    if (m_bLoaded) {
        je_res_006506b0();
    }
    GffField* pField = je_res_00651720(pStruct, szFieldID, 0x10);
    if (!pField) {
        return 0;
    }
    uint8_t* pData = je_res_00650b80(-1, 0, 0x10);
    if (!pData) {
        return 0;
    }
    Quaternion q = rValue;
    pField->m_nDataOrDataOffset = (uint32_t)(pData - m_pFieldData);
    *reinterpret_cast<Quaternion*>(pData) = q;
    return 1;
}
