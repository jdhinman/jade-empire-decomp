// Function: je_crt_00520750
// Address:  0x00520750 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:33:23.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520750
/*
 * Notes:
 * CGuiNavigableControl::LoadMoveToFromGff reads directional navigation links (`LEFT`, `RIGHT`, `UP`, `DOWN`) from an optional `"MOVETO"` sub-struct in a GUI layout GFF before delegating common control loading to `CGuiBaseControl::LoadFromGff`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiNavigableControl` (derived from `CGuiBaseControl`), storing four integer control target IDs: `m_nMoveUpId` at `+0x98`, `m_nMoveLeftId` at `+0x9c`, `m_nMoveDownId` at `+0xa0`, and `m_nMoveRightId` at `+0xa4`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CResGFF* pGff`, `CResStruct* pStruct`.
 * 
 * Algorithm & Side Effects:
 * - Initializes a local `CResStruct cMoveToStruct` (`m_nStructId = -1`) and queries `pGff->GetStructFromStruct(&cMoveToStruct, pStruct, "MOVETO")`.
 * - If the `"MOVETO"` struct exists, reads `"LEFT"` into `m_nMoveLeftId`, `"RIGHT"` into `m_nMoveRightId`, `"UP"` into `m_nMoveUpId`, and `"DOWN"` into `m_nMoveDownId` via `CResGFF::ReadFieldINT(..., &bSuccess, 0)`.
 * - Always tail-delegates to `CGuiBaseControl::LoadFromGff(pGff, pStruct)` and returns its result.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 allocates `cMoveToStruct` with a single `push ecx` (initialized to `-1`) and reuses the dead stack slot of `pStruct` (`ebx`) for the address-taken `int bSuccess` output parameter, achieving an exact 61-instruction match.
 */

#include "je_common.h"

struct CResStruct {
    int m_nStructId;
    CResStruct() : m_nStructId(-1) {}
};

class CResGFF {
public:
    int GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* sLabel);
    int ReadFieldINT(CResStruct* pStruct, const char* sLabel, int* pbSuccess, int nDefault);
};

class CGuiBaseControl {
public:
    int LoadFromGff(CResGFF* pGff, CResStruct* pStruct);
};

class CGuiNavigableControl : public CGuiBaseControl {
public:
    int LoadMoveToFromGff(CResGFF* pGff, CResStruct* pStruct);

    unsigned char m_padA[0x98];
    int m_nMoveUpId;
    int m_nMoveLeftId;
    int m_nMoveDownId;
    int m_nMoveRightId;
};

int CGuiNavigableControl::LoadMoveToFromGff(CResGFF* pGff, CResStruct* pStruct) {
    CResStruct cMoveToStruct;
    if (pGff->GetStructFromStruct(&cMoveToStruct, pStruct, "MOVETO")) {
        int bSuccess;
        m_nMoveLeftId = pGff->ReadFieldINT(&cMoveToStruct, "LEFT", &bSuccess, 0);
        m_nMoveRightId = pGff->ReadFieldINT(&cMoveToStruct, "RIGHT", &bSuccess, 0);
        m_nMoveUpId = pGff->ReadFieldINT(&cMoveToStruct, "UP", &bSuccess, 0);
        m_nMoveDownId = pGff->ReadFieldINT(&cMoveToStruct, "DOWN", &bSuccess, 0);
    }
    return CGuiBaseControl::LoadFromGff(pGff, pStruct);
}
