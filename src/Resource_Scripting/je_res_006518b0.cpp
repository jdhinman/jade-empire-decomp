// Function: je_res_006518b0
// Address:  0x006518b0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:12.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006518b0
/*
 * Notes:
 * Subsystem: Aurora Engine GFF Resource Reader (`CResGFF::GetList`).
 * 
 * Role:
 * Looks up a named `GFF_LIST` (field type `15`) field inside a `CResStruct` of a `CResGFF` document, verifies that the field exists, has type `15`, and points to a valid list-indices block of at least 4 bytes, and outputs the resolved `(m_nStructIndex, m_nListIndex)` pair into `pOutList`. Logs a diagnostic error at `.\resgff.cpp:1477` (`0x5c5`) if the named field exists with a non-list type.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EBX`, `CResGFF*`).
 * - `CResList* pOutList` (`[esp+0xc]` saved in `EBP`): output handle (`+0x00` = `m_nStructIndex`, `+0x04` = `m_nListIndex`), reset to `(-1, -1)`.
 * - `CResStruct* pParentStruct` (`[esp+0x14]` saved in `ESI`): parent struct (`+0x00` = `m_nStructIndex`).
 * - `const char* szLabel` (`[esp+0x18]`): field label string.
 * - Global `g_pDebugLogSystem` (`0x76c588`): `+0x08` -> `LogError(1477, ".\\resgff.cpp", 0)` (`0x5a3290`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `pOutList == 0`.
 * 2. Invalidates `pOutList` to `(-1, -1)` and returns `0` if `pParentStruct == 0` or `szLabel == 0`.
 * 3. Resolves `nFieldIdx = GetFieldIndex(pParentStruct, szLabel)` (`0x651610`) and `pField = GetField(pParentStruct, nFieldIdx)` (`0x6505a0`); returns `0` if null.
 * 4. If `pField->m_nType == 15`, calls `GetListData(pField, &nSize)` (`0x650670`); if non-null and `nSize >= 4`, writes `pOutList->m_nListIndex = nFieldIdx` and `pOutList->m_nStructIndex = pParentStruct->m_nStructIndex` and returns `1`.
 * 5. If `pField->m_nType != 15`, logs an error at `.\resgff.cpp:1477` and returns `0`.
 * 
 * Edge Cases & Codegen:
 * - MSVC 7.1 `/O2` automatically reuses the dead `pOutList` parameter stack slot (`[esp+0x14]`) for local `unsigned int nSize`, eliminating any `sub esp` frame allocation.
 * - Writing `if (pField->m_nType == 15) { ... return 1; } LogError(...); return 0;` matches the exact fallthrough and tail error block.
 */

class CDebugLogWriter {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugLogSystem {
    unsigned char m_pad00[0x08];
    CDebugLogWriter* m_pWriter;
};

extern CDebugLogSystem* g_pDebugLogSystem;

struct CResList {
    unsigned int m_nStructIndex;
    unsigned int m_nListIndex;
};

struct CResStruct {
    unsigned int m_nStructIndex;
};

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrOffset;
};

class CResGFF {
public:
    unsigned int GetFieldIndex(CResStruct* pStruct, const char* szLabel);
    CResGFFField* GetField(CResStruct* pStruct, unsigned int nFieldIndex);
    void* GetListData(CResGFFField* pField, unsigned int* pnOutSize);

    int GetList(CResList* pOutList, CResStruct* pParentStruct, const char* szLabel);
};

int CResGFF::GetList(CResList* pOutList, CResStruct* pParentStruct, const char* szLabel) {
    if (pOutList == 0) {
        return 0;
    }

    pOutList->m_nStructIndex = 0xffffffff;
    pOutList->m_nListIndex = 0xffffffff;

    if (pParentStruct == 0 || szLabel == 0) {
        return 0;
    }

    unsigned int nFieldIdx = this->GetFieldIndex(pParentStruct, szLabel);
    CResGFFField* pField = this->GetField(pParentStruct, nFieldIdx);
    if (pField == 0) {
        return 0;
    }

    if (pField->m_nType == 15) {
        unsigned int nSize;
        if (this->GetListData(pField, &nSize) == 0 || nSize < 4) {
            return 0;
        }

        pOutList->m_nStructIndex = pParentStruct->m_nStructIndex;
        pOutList->m_nListIndex = nFieldIdx;
        return 1;
    }

    g_pDebugLogSystem->m_pWriter->LogError(1477, ".\\resgff.cpp", 0);
    return 0;
}
