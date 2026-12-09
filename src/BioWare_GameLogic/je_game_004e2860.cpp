// Function: je_game_004e2860
// Address:  0x004e2860 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:25:10.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2860
/*
 * Notes:
 * CPositionalData::LoadFromGff (0x004e2860, 203 bytes) deserializes an object's world position and orientation vectors from a BioWare GFF `"Positional"` child structure during area/savegame loading.
 * 
 * Parameters & Key Offsets:
 * - Takes CResGFF* pRes and CResStruct* pStruct (parent GFF struct containing the `"Positional"` sub-struct).
 * - Uses CResGFF::GetStructFromStruct (0x00651960) to open child struct `"Positional"` into a 4-byte CResStruct (default-initialized to -1).
 * - Uses CResGFF::ReadFieldVECTOR (0x00652220), returning a 12-byte Vector by value via hidden sret pointer, taking `(CResStruct*, const char*, int* pSuccess, const Vector& vDefault)`.
 * - Delegates to CPositionalData::SetPosition(const Vector&) (0x004e2780) and CPositionalData::SetOrientation(const Vector&) (0x00418670).
 * 
 * Algorithm & Side Effects:
 * 1. Opens the `"Positional"` sub-struct; returns 0 if absent.
 * 2. Reads `"Position"` with default Vector(0,0,0) and applies it via `SetPosition`; returns 0 if `bSuccess` is 0.
 * 3. Reads `"Orientation"` with default Vector(0,0,0) and applies it via `SetOrientation`, then returns 1 (ignoring the second `bSuccess` value).
 * 
 * Codegen Notes:
 * The 0x1c-byte stack frame holds `CResStruct sPosStruct` (4 bytes), the temporary default `Vector()` (12 bytes), and the `ReadFieldVECTOR` sret `Vector` (12 bytes), while MSVC 7.1 reuses the dead `pStruct` argument slot (`[esp+0x2c]`) for `int bSuccess`.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CResStruct {
    int m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResGFF {
    int GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* szLabel);
    Vector ReadFieldVECTOR(CResStruct* pStruct, const char* szLabel, int* pSuccess, const Vector& vDefault);
};

class CPositionalData {
public:
    void SetPosition(const Vector& vPos);
    void SetOrientation(const Vector& vOrient);
    int LoadFromGff(CResGFF* pRes, CResStruct* pStruct);
};

int CPositionalData::LoadFromGff(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct sPosStruct;
    if (!pRes->GetStructFromStruct(&sPosStruct, pStruct, "Positional")) {
        return 0;
    }

    int bSuccess;
    SetPosition(pRes->ReadFieldVECTOR(&sPosStruct, "Position", &bSuccess, Vector()));
    if (!bSuccess) {
        return 0;
    }

    SetOrientation(pRes->ReadFieldVECTOR(&sPosStruct, "Orientation", &bSuccess, Vector()));
    return 1;
}
