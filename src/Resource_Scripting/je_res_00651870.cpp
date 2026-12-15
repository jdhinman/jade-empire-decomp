// Function: je_res_00651870
// Address:  0x00651870 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:50:59.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651870
/*
 * Notes:
 * CResGFF::GetFieldType (VA 0x00651870, 55 bytes, Resource_Scripting.cpp) queries the GFF field type enum value for a field inside a Generic File Format (GFF) structure in the BioWare Aurora/Odyssey resource subsystem.
 * 
 * Parameters & Types:
 * - `this` (`CResGFF*`, ECX): GFF resource reader holding header (`+0x40`), struct array (`+0x44`), field array (`+0x4C`), label array (`+0x54`), and field index table (`+0x64`).
 * - `pStruct` (`CResStruct*`, `[esp+4]`): Handle wrapping the 32-bit struct index (`m_nIndex` at `+0x0`).
 * - `szFieldID` (`const char*`, `[esp+8]`): Optional null-terminated GFF field label (up to 16 chars). When non-null, overrides `nFieldIndex`.
 * - `nFieldIndex` (`uint32_t`, `[esp+0xC]`): Zero-based field index within `pStruct`, used directly when `szFieldID` is null.
 * 
 * Algorithm & Side Effects:
 * 1. If `szFieldID != NULL`, calls `CResGFF::GetFieldByLabel(pStruct, szFieldID)` (VA 0x00651610) to resolve the label string to its field index inside `pStruct`.
 * 2. Calls `CResGFF::GetField(pStruct, nFieldIndex)` (VA 0x006505A0) to bounds-check `pStruct` and `nFieldIndex` and return a pointer to the 12-byte `GFFField` record (`m_nType` at `+0x0`, `m_nLabelIndex` at `+0x4`, `m_nDataOrDataOffset` at `+0x8`).
 * 3. If `GetField` returns null (invalid struct, missing label, or out-of-range index), returns `0xFFFFFFFF` (`-1`). Otherwise returns `pField->m_nType`. Pure read-only query with no side effects.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` saves `esi` (`this`) and `edi` (`pStruct`), keeps `ecx` live across the `szFieldID` branch so `GetFieldByLabel` needs no reload, and restores `esi`/`edi` before branching on `pField == NULL` to emit `or eax, 0xFFFFFFFF; ret 0xC` versus `mov eax, [eax]; ret 0xC`.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nIndex;
};

struct GFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldID);
    GFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    uint32_t GetFieldType(CResStruct* pStruct, const char* szFieldID, uint32_t nFieldIndex);
};

uint32_t CResGFF::GetFieldType(CResStruct* pStruct, const char* szFieldID, uint32_t nFieldIndex) {
    if (szFieldID != 0) {
        nFieldIndex = GetFieldByLabel(pStruct, szFieldID);
    }
    GFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField == 0) {
        return 0xFFFFFFFF;
    }
    return pField->m_nType;
}
