// Function: je_crt_0055b990
// Address:  0x0055b990 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:58:52.427Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055b990
/*
 * Notes:
 * CClientOptions::LoadProfileSetting resolves a named configuration profile from 2DA table 0x14 (20) during client startup and applies its integer setting from column 0x15 (21).
 * 
 * Parameters & Layout:
 * - Implicit `this` (CClientOptions*, passed in `ecx`): stores the 12-byte CExoString `m_sProfileName` at offset `+0x10bc`.
 * - `g_pRules` (global CRules*): holds `m_p2DAManager` at offset `+0x00`, whose `Get2DA(int)` returns a `C2DA*`.
 * - `C2DA` uses multiple inheritance (`CResHelper` at `+0x00` with virtual table and 0x18 bytes of resource data, followed by `I2DATable` at `+0x1c`). `GetNumRows()` is vtable slot `+0x08` and `GetCExoStringEntry(row, col, &out)` is slot `+0x0c`; `GetINTEntry(row, col, &out)` is a non-virtual method on `C2DA`.
 * 
 * Algorithm & Edge Cases:
 * 1. Retrieves 2DA table 0x14 via `g_pRules->m_p2DAManager->Get2DA(0x14)` and queries row count via `GetNumRows()`.
 * 2. Constructs a stack-allocated 12-byte `CExoString` (registered in SEH state 0) and scans rows `0 .. nNumRows - 1`, reading column 1 into `sEntry` and comparing against `m_sProfileName` (`operator==`).
 * 3. On the first match, breaks out with `nFoundRow = nRow`. If `nFoundRow >= 0`, calls `GetINTEntry(nFoundRow, 0x15, &nValue)` and forwards `nValue` on success or `0` on parse/bounds failure to `ApplyProfileSetting(int)`.
 * 4. If no row matches or `nNumRows <= 0`, `ApplyProfileSetting` is skipped and `sEntry` is destroyed cleanly on exit.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC 7.1 `/O2 /G7 /EHsc`, yielding a 0x14-byte local frame (`this` at `[esp+0x10]`, `nValue` at `[esp+0x14]`, `sEntry` at `[esp+0x18]`), `neg/sbb/and` branchless ternary selection, and `add edi, 1` loop increment.
 */

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolIndex;

    CExoString();
    ~CExoString();
    int operator==(const CExoString& sOther);
};

class I2DATable {
public:
    virtual ~I2DATable();
    virtual void Reserved04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nColumn, CExoString* pOut);
};

class CResHelper {
public:
    virtual ~CResHelper();
    unsigned char m_pad04[0x18];
};

class C2DA : public CResHelper, public I2DATable {
public:
    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

extern CRules* g_pRules;

class CClientOptions {
public:
    unsigned char m_pad00[0x10bc];
    CExoString m_sProfileName;

    void ApplyProfileSetting(int nValue);
    void LoadProfileSetting();
};

void CClientOptions::LoadProfileSetting() {
    C2DAManager* pMgr = g_pRules->m_p2DAManager;
    C2DA* p2DA = pMgr->Get2DA(0x14);
    int nNumRows = p2DA->GetNumRows();
    CExoString sEntry;
    int nFoundRow = -1;
    for (int nRow = 0; nRow < nNumRows; ++nRow) {
        p2DA->GetCExoStringEntry(nRow, 1, &sEntry);
        if (m_sProfileName == sEntry) {
            nFoundRow = nRow;
            break;
        }
    }
    if (nFoundRow >= 0) {
        int nValue;
        int nRes = p2DA->GetINTEntry(nFoundRow, 0x15, &nValue) ? nValue : 0;
        ApplyProfileSetting(nRes);
    }
}
