// Function: je_crt_0051b610
// Address:  0x0051b610 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:50:10.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b610
/*
 * Notes:
 * Subsystem: GUI Control Layout / GFF Deserialization (`CGuiExtent`, `CResGFF`, `CResStruct`).
 * 
 * Role: `CGuiExtent::LoadFromGFF(CResGFF* pResGFF, CResStruct* pResStruct)` (`__thiscall`, 2 stack parameters) reads a nested `"EXTENT"` GFF structure from `pResStruct` and populates the control's bounding rectangle fields (`LEFT`, `TOP`, `WIDTH`, `HEIGHT`).
 * 
 * Parameters & Key Struct Offsets (`CGuiExtent`):
 * - `this` (`ecx`, preserved in `esi`): Target GUI extent rectangle:
 *   - `+0x0`: `int m_nLeft` (`"LEFT"`)
 *   - `+0x4`: `int m_nTop` (`"TOP"`)
 *   - `+0x8`: `int m_nWidth` (`"WIDTH"`)
 *   - `+0xc`: `int m_nHeight` (`"HEIGHT"`)
 * - `pResGFF` (`[esp+0x10]`, cached in `edi`): GFF reader instance (`GetStructFromStruct` at `0x651960`, `ReadFieldINT` at `0x651bf0`).
 * - `pResStruct` (`[esp+0xc]` at entry): Parent GFF structure containing `"EXTENT"`.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local `CResStruct extentStruct` initialized to `-1` (`0xffffffff`).
 * 2. Calls `pResGFF->GetStructFromStruct(&extentStruct, pResStruct, "EXTENT")`. If absent/false, leaves all fields unmodified and returns.
 * 3. Reads four signed 32-bit integer fields (`"LEFT"`, `"TOP"`, `"WIDTH"`, `"HEIGHT"`) with default value `0` via `ReadFieldINT(&extentStruct, szLabel, bSuccess, 0)` and stores them into `m_nLeft`, `m_nTop`, `m_nWidth`, and `m_nHeight`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates `extentStruct` via `push ecx` (4-byte frame) and reuses the dead `pResStruct` parameter slot (`[esp+0x18]` after `push 0`) for the `int bSuccess` output reference parameter across all four `ReadFieldINT` calls.
 */

struct CResStruct {
    int m_nIndex;

    CResStruct() : m_nIndex(-1) {}
};

struct CResGFF {
    int GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* szLabel);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int& bSuccess, int nDefault);
};

class CGuiExtent {
public:
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    void LoadFromGFF(CResGFF* pResGFF, CResStruct* pResStruct);
};

void CGuiExtent::LoadFromGFF(CResGFF* pResGFF, CResStruct* pResStruct) {
    CResStruct extentStruct;
    if (pResGFF->GetStructFromStruct(&extentStruct, pResStruct, "EXTENT")) {
        int bSuccess;
        m_nLeft = pResGFF->ReadFieldINT(&extentStruct, "LEFT", bSuccess, 0);
        m_nTop = pResGFF->ReadFieldINT(&extentStruct, "TOP", bSuccess, 0);
        m_nWidth = pResGFF->ReadFieldINT(&extentStruct, "WIDTH", bSuccess, 0);
        m_nHeight = pResGFF->ReadFieldINT(&extentStruct, "HEIGHT", bSuccess, 0);
    }
}
