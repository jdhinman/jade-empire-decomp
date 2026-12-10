// Function: je_res_00651960
// Address:  0x00651960 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:22:33.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651960
/*
 * Notes:
 * Subsystem: Aurora Engine GFF Binary Resource Reader (Resource_Scripting.cpp / `.\resgff.cpp` line 0x650).
 * Role: Reads a nested GFF struct field (GFF field type `0xe` = `Struct`) by label from `pStruct`, writing the referenced struct table index to `*pnOutStructIdx` and returning `1` on success (`0` on missing field or type mismatch).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CResGFF*` in `ecx`): GFF document instance with `GetFieldByLabel(pStruct, szLabel)` (`0x651610`) and `GetField(pStruct, nIdx)` (`0x6505a0`).
 * - `pnOutStructIdx` (`int*`, `[esp+0x4]`): output pointer; returns `0` immediately if null (before pushing `esi`), otherwise initialized to `-1` (`0xffffffff`).
 * - `pStruct` (`CResStruct*`, `[esp+0x8]`): parent GFF struct; returns `0` if null.
 * - `szLabel` (`const char*`, `[esp+0xc]`): field label string; returns `0` if null.
 * - `CResGFFField`: `+0x00` = `m_nType` (must equal `0xe`), `+0x08` = `m_nDataOrOffset` (target struct index copied into `*pnOutStructIdx`).
 * 
 * Algorithm & Error Handling:
 * Returns `0` immediately if `pnOutStructIdx == 0`. Resets `*pnOutStructIdx = -1`, checks `pStruct && szLabel`, resolves the field index via `GetFieldByLabel`, and fetches `pField` via `GetField`. If `pField != 0` and `pField->m_nType == 0xe`, writes `*pnOutStructIdx = pField->m_nDataOrOffset` and returns `1`. If `pField` exists with a different GFF type, logs an error via `g_pExoBase->m_pDebug->LogError(0x650, ".\\resgff.cpp", 0)` (`0x5a3290`) and returns `0`. Modders inspecting GFF schemas can verify nested struct fields use type tag `0xe` (`14`).
 */

class CExoDebug {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct;

struct CResGFFField {
    unsigned int m_nType;             // +0x0
    unsigned int m_nLabelIndex;       // +0x4
    int m_nDataOrOffset;              // +0x8
};

class CResGFF {
public:
    int GetFieldByLabel(CResStruct* pStruct, const char* szLabel);
    CResGFFField* GetField(CResStruct* pStruct, int nIndex);

    int ReadFieldStruct(int* pnOutStructIdx, CResStruct* pStruct, const char* szLabel);
};

int CResGFF::ReadFieldStruct(int* pnOutStructIdx, CResStruct* pStruct, const char* szLabel) {
    if (pnOutStructIdx == 0) {
        return 0;
    }
    *pnOutStructIdx = -1;
    if (pStruct == 0 || szLabel == 0) {
        return 0;
    }
    int nIdx = GetFieldByLabel(pStruct, szLabel);
    CResGFFField* pField = GetField(pStruct, nIdx);
    if (pField == 0) {
        return 0;
    }
    if (pField->m_nType == 0xe) {
        *pnOutStructIdx = pField->m_nDataOrOffset;
        return 1;
    }
    g_pExoBase->m_pDebug->LogError(0x650, ".\\resgff.cpp", 0);
    return 0;
}
