// Function: je_res_00652490
// Address:  0x00652490 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:20:03.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652490
/*
 * Notes:
 * Subsystem: GFF Binary Resource Writer (`CResGFF::AddStructToField`, Resource_Scripting.cpp).
 * Role: Creates a nested GFF struct field (`GFF_STRUCT`, type `14` / `0xe`) inside `pParent` under `sLabel`, allocates a new child struct entry with ID `nStructId`, links the field's data offset to the new struct index, and writes that index into `pOutStruct`.
 * 
 * Parameters & Key Struct Offsets (`CResGFF*` in `ecx`, `ret 0x10`):
 * - `+0x98`: `int m_bLoadedFromRes` (when non-zero, triggers `CopyToEditable()` at `0x6506b0` before mutating GFF tables).
 * - `pOutStruct` (`CResStruct*`, `[esp+0x4]`): output struct handle (`+0x00` = `m_nStructIndex`, initialized to `0xffffffff`).
 * - `pParent` (`CResStruct*`, `[esp+0x8]`): parent GFF struct receiving the new field.
 * - `sLabel` (`const char*`, `[esp+0xc]`): 16-char GFF field label name.
 * - `nStructId` (`unsigned int`, `[esp+0x10]`): user-defined GFF struct type ID passed to `AddStruct` (`0x650960`).
 * 
 * Algorithm & Edge Cases:
 * Validates `pOutStruct != 0`, resets `pOutStruct->m_nStructIndex = 0xffffffff`, and validates `pParent != 0 && sLabel != 0`. Ensures the GFF tables are heap-editable via `CopyToEditable()` if needed, inserts a type-`0xe` field via `AddField(pParent, sLabel, 0xe)` (`0x651720`), allocates a child struct via `AddStruct(nStructId)` (`0x650960`), and on success (`!= 0xffffffff`) stores the index into both `pField->m_nDataOrOffset` (`+0x08`) and `pOutStruct->m_nStructIndex`, returning `1` (or `0` on any failure).
 */

struct CResStruct {
    unsigned int m_nStructIndex;      // +0x00
};

struct CGFFField {
    unsigned int m_nType;             // +0x00
    unsigned int m_nLabelIndex;       // +0x04
    unsigned int m_nDataOrOffset;     // +0x08
};

class CResGFF {
public:
    unsigned char m_pad00[0x98];
    int m_bLoadedFromRes;             // +0x98

    void CopyToEditable();
    CGFFField* AddField(CResStruct* pParent, const char* sLabel, unsigned int nFieldType);
    unsigned int AddStruct(unsigned int nStructId);
    int AddStructToField(CResStruct* pOutStruct, CResStruct* pParent, const char* sLabel, unsigned int nStructId);
};

int CResGFF::AddStructToField(CResStruct* pOutStruct, CResStruct* pParent, const char* sLabel, unsigned int nStructId) {
    if (pOutStruct == 0) {
        return 0;
    }
    pOutStruct->m_nStructIndex = 0xffffffff;
    if (pParent == 0 || sLabel == 0) {
        return 0;
    }
    if (m_bLoadedFromRes != 0) {
        CopyToEditable();
    }
    CGFFField* pField = AddField(pParent, sLabel, 0xe);
    if (pField == 0) {
        return 0;
    }
    unsigned int nStructIndex = AddStruct(nStructId);
    if (nStructIndex == 0xffffffff) {
        return 0;
    }
    pField->m_nDataOrOffset = nStructIndex;
    pOutStruct->m_nStructIndex = nStructIndex;
    return 1;
}
