// Function: je_res_00652aa0
// Address:  0x00652aa0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:22:06.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652aa0
/*
 * Notes:
 * Subsystem: Aurora Engine GFF Binary Resource Writer (Resource_Scripting.cpp).
 * Role: Appends or updates a 3-float vector field (GFF field type `0x11` = `Vector`) inside a GFF struct (`CResStruct`), allocating 12 bytes in the field-data block, recording its relative offset in the field descriptor, and copying the 3D vector payload.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CResGFF*` in `ecx`):
 *   - `+0x5c`: `unsigned char* m_pFieldDataBase` (base pointer of the GFF field-data pool; subtracted from the allocated pointer to compute relative field data offset).
 *   - `+0x98`: `int m_bIsLoaded` (when non-zero, calls `PrepareForWrite()` `0x6506b0` to transition the GFF buffer into writable mode).
 * - `pStruct` (`CResStruct*`, `[esp+0x4]`): target GFF struct; returns `0` if null.
 * - `pValue` (`CVector3*`, `[esp+0x8]`): source 12-byte 3D vector to copy into the allocated field-data block.
 * - `szLabel` (`const char*`, `[esp+0xc]`): 16-char GFF field label; returns `0` if null.
 * 
 * Algorithm & Side Effects:
 * Validates `pStruct != 0 && szLabel != 0`, invokes `PrepareForWrite()` if `m_bIsLoaded != 0`, then adds a field of type `0x11` via `AddField(pStruct, szLabel, 0x11)` (`0x651720`). Allocates 12 (`0xc`) bytes via `AllocFieldData(-1, 0, 12)` (`0x650b80`), stores `(pDst - m_pFieldDataBase)` at `pField->m_nDataOrOffset (+0x8)`, copies the three 32-bit floats (`*pDst = *pValue`), and returns `1` (or `0` on any failure). Modders writing GFF save/area editors can verify GFF vector field type `0x11` and 12-byte packed storage in the field-data section.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CResStruct;

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrOffset;     // +0x8
};

class CResGFF {
public:
    unsigned char m_pad00[0x5c];
    unsigned char* m_pFieldDataBase;  // +0x5c
    unsigned char m_pad60[0x38];
    int m_bIsLoaded;                  // +0x98

    void PrepareForWrite();
    CResGFFField* AddField(CResStruct* pStruct, const char* szLabel, unsigned int nType);
    unsigned char* AllocFieldData(int nArg0, int nArg1, unsigned int nSize);

    int WriteFieldVector(CResStruct* pStruct, CVector3* pValue, const char* szLabel);
};

int CResGFF::WriteFieldVector(CResStruct* pStruct, CVector3* pValue, const char* szLabel) {
    if (pStruct == 0 || szLabel == 0) {
        return 0;
    }
    if (m_bIsLoaded != 0) {
        PrepareForWrite();
    }
    CResGFFField* pField = AddField(pStruct, szLabel, 0x11);
    if (pField == 0) {
        return 0;
    }
    CVector3* pDst = (CVector3*)AllocFieldData(-1, 0, sizeof(CVector3));
    if (pDst == 0) {
        return 0;
    }
    CVector3 v = *pValue;
    pField->m_nDataOrOffset = (unsigned int)((unsigned char*)pDst - m_pFieldDataBase);
    *pDst = v;
    return 1;
}
