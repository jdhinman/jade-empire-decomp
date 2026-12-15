// Function: je_ui_0046dfb0
// Address:  0x0046dfb0 (1563 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:55:06.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046dfb0
/*
 * Notes:
 * CStyleStorage::CStyleStorage(int nStyleId, int nParam2, const CExoString& sName) initializes a combat style's move table from BioWare's Aurora 2DA / binary MAI resources (originally in cstylestorage.cpp).
 * 
 * Layout of CStyleStorage: +0x00 CStyleMove* m_pMoves (array of 0x30-byte move records), +0x04 int m_nNumMoves, +0x08 int m_nStyleId, +0x0c CStyleSubData* m_pSubData (16-byte auxiliary style data), +0x10 CExoString m_sName (12 bytes), +0x1c int m_nParam2.
 * 
 * Loading pipeline:
 * 1. Constructs m_pSubData and fetches the styles master 2DA (ID 0x4d) from g_pExoBase->Get2DARepository().
 * 2. Reads the "UseExcel" flag for nStyleId. When both repository Excel support (+0x10) and the row flag are nonzero, attempts to load the move table directly from Excel using the "Workbook" and "MoveWorksheet" columns.
 * 3. Otherwise falls back to the 2DA named in "Move2DA" via C2DA::SetResRef / Load2DA.
 * 4. If 2DA loading fails, formats "MAI_%d" into a 256-byte buffer and demands the compiled binary CResMAI resource, calling LoadFromBinary on its payload. If that also fails, logs an assert ("Could not find 2da for CStyleStorage %d." at cstylestorage.cpp line 352) and allocates a single default CStyleMove entry.
 * 5. On 2DA success, allocates m_nNumMoves = cMove2da.m_nNumRows entries and populates 12 integer columns per row (cols 1, 2, 5 [default 200], 4 [default 0], 6..11, 12 [default -1], 13) via inline setters.
 * 
 * Compiler details: MSVC 7.1 (/O2 /GS /EHsc, 0x1ec-byte frame, 14 SEH states). Implicit const char* /CExoString -> CExoString/CResRef conversions, inline Get2DARepository()/GetAssertManager() getters, inline CStyleMove setters, and storing the col-12 GetINTEntry result in a local int reproduce exact scratch-register phasing, stack-slot sharing, and ebx=0 loop hoisting.
 */

extern "C" int sprintf(char* buffer, const char* format, ...);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const CExoString& sName);
    CResRef(const char* pName);
};

class C2DA {
public:
    unsigned char m_pad00[0x2c];
    int m_nNumRows;
    unsigned char m_pad30[0x54];

    C2DA();
    ~C2DA();

    int GetINTEntry(int nRow, const CExoString& sCol, int* pValue);
    int GetINTEntry(int nRow, int nCol, int* pValue);
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pValue);
    int LoadFromExcel(const CExoString& sWorkbook, const CExoString& sWorksheet);
    void SetResRef(const CResRef& resRef, int bFlag);
    int Load2DA();
};

class C2DARepository {
public:
    unsigned char m_pad00[0x10];
    int m_bUseExcel;

    C2DA* Get2DA(int nId);
};

struct CExoBase {
    C2DARepository* m_p2DARepository;
    C2DARepository* Get2DARepository() { return m_p2DARepository; }
};

extern CExoBase* g_pExoBase;

class CDebugAssertManager {
public:
    void LogAssert(int nLine, const char* pFile, const char* pMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugAssertManager* m_pAssertManager;
    CDebugAssertManager* GetAssertManager() { return m_pAssertManager; }
};

extern CDebugSystem* g_pDebugSystem;

class CResMAI {
public:
    unsigned char m_pad00[0x20];

    CResMAI(const CResRef& resRef);
    ~CResMAI();

    int Demand();
    void* GetData();
    void Release();
};

class CStyleSubData {
public:
    unsigned char m_pad00[0x10];

    CStyleSubData(int nStyleId, int nParam2);
};

class CStyleMove {
public:
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    int m_nField18;
    int m_nField1C;
    int m_nField20;
    int m_nField24;
    int m_nField28;
    int m_nField2C;

    CStyleMove();

    void SetField00(int v) { m_nField00 = v; }
    void SetField04(int v) { m_nField04 = v; }
    void SetField08(int v) { m_nField08 = v; }
    void SetField0C(int v) { m_nField0C = v; }
    void SetField10(int v) { m_nField10 = v; }
    void SetField14(int v) { m_nField14 = v; }
    void SetField18(int v) { m_nField18 = v; }
    void SetField1C(int v) { m_nField1C = v; }
    void SetField20(int v) { m_nField20 = v; }
    void SetField24(int v) { m_nField24 = v; }
    void SetField28(int v) { m_nField28 = v; }
    void SetField2C(int v) { m_nField2C = v; }
};

class CStyleStorage {
public:
    CStyleMove* m_pMoves;
    int m_nNumMoves;
    int m_nStyleId;
    CStyleSubData* m_pSubData;
    CExoString m_sName;
    int m_nParam2;

    CStyleStorage(int nStyleId, int nParam2, const CExoString& sName);
    void LoadFromBinary(void* pData);
};

CStyleStorage::CStyleStorage(int nStyleId, int nParam2, const CExoString& sName) {
    m_nParam2 = nParam2;
    m_nStyleId = nStyleId;
    m_sName = sName;
    m_pMoves = 0;

    m_pSubData = new CStyleSubData(nStyleId, nParam2);

    C2DA* pStyles2da = g_pExoBase->Get2DARepository()->Get2DA(0x4d);
    int bUseExcel = 0;
    pStyles2da->GetINTEntry(nStyleId, "UseExcel", &bUseExcel);

    CExoString sUnused;
    C2DA cMove2da;

    int bNeed2da = 1;
    int bExcel = g_pExoBase->Get2DARepository()->m_bUseExcel;
    if (bExcel && bUseExcel) {
        CExoString sWorkbook;
        CExoString sWorksheet;
        pStyles2da->GetCExoStringEntry(nStyleId, "Workbook", &sWorkbook);
        pStyles2da->GetCExoStringEntry(nStyleId, "MoveWorksheet", &sWorksheet);
        bNeed2da = !cMove2da.LoadFromExcel(sWorkbook, sWorksheet);
    }

    if (bNeed2da) {
        int bNeedBinary;
        {
            CExoString s2daName;
            pStyles2da->GetCExoStringEntry(nStyleId, "Move2DA", &s2daName);
            cMove2da.SetResRef(s2daName, 0);
            bNeedBinary = !cMove2da.Load2DA();
        }
        if (bNeedBinary) {
            char szBuf[256];
            sprintf(szBuf, "MAI_%d", nStyleId);
            int bLoadedBin = 0;
            {
                CResMAI resMai(szBuf);
                if (resMai.Demand()) {
                    void* pData = resMai.GetData();
                    if (pData) {
                        LoadFromBinary(pData);
                        bLoadedBin = 1;
                    }
                    resMai.Release();
                }
                if (bLoadedBin) {
                    return;
                }
            }
            sprintf(szBuf, "Could not find 2da for CStyleStorage %d.", nStyleId);
            g_pDebugSystem->GetAssertManager()->LogAssert(0x160, ".\\cstylestorage.cpp", szBuf);
            m_nNumMoves = 1;
            m_pMoves = new CStyleMove[1];
            return;
        }
    }

    int nVal;
    m_nNumMoves = cMove2da.m_nNumRows;
    m_pMoves = new CStyleMove[m_nNumMoves];

    for (int i = 0; i < m_nNumMoves; ++i) {
        cMove2da.GetINTEntry(i, 1, &nVal);
        m_pMoves[i].SetField00(nVal);

        cMove2da.GetINTEntry(i, 2, &nVal);
        m_pMoves[i].SetField04(nVal);

        if (cMove2da.GetINTEntry(i, 5, &nVal) && nVal != -1) {
            m_pMoves[i].SetField08(nVal);
        } else {
            m_pMoves[i].SetField08(200);
        }

        if (cMove2da.GetINTEntry(i, 4, &nVal) && nVal != -1) {
            m_pMoves[i].SetField0C(nVal);
        } else {
            m_pMoves[i].SetField0C(0);
        }

        cMove2da.GetINTEntry(i, 6, &nVal);
        m_pMoves[i].SetField10(nVal);

        cMove2da.GetINTEntry(i, 7, &nVal);
        m_pMoves[i].SetField14(nVal);

        cMove2da.GetINTEntry(i, 8, &nVal);
        m_pMoves[i].SetField18(nVal);

        cMove2da.GetINTEntry(i, 9, &nVal);
        m_pMoves[i].SetField1C(nVal);

        cMove2da.GetINTEntry(i, 10, &nVal);
        m_pMoves[i].SetField20(nVal);

        cMove2da.GetINTEntry(i, 11, &nVal);
        m_pMoves[i].SetField24(nVal);

        int bOk = cMove2da.GetINTEntry(i, 12, &nVal);
        if (bOk && nVal != -1) {
            m_pMoves[i].SetField28(nVal);
        } else {
            m_pMoves[i].SetField28(-1);
        }

        cMove2da.GetINTEntry(i, 13, &nVal);
        m_pMoves[i].SetField2C(nVal);
    }
}
