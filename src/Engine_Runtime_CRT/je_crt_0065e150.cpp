// Function: je_crt_0065e150
// Address:  0x0065e150 (981 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:33:28.500Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e150
/*
 * Notes:
 * CTwoDimArrays::Load2DArrays (VA 0x0065e150, 981 bytes, 266 instructions, Engine_Runtime_CRT / 2DA table repository) loads the master `2DAs.2da` manifest and iterates every row to construct and load all engine 2DA tables into `m_aTables`. ABI: C++ __thiscall member function on CTwoDimArrays (`this` in ECX, 0 stack arguments, plain `ret`; returns int in EAX: 1 if `2DAs.2da` and every listed table loaded successfully, 0 if any allocation or load failed; local frame `sub esp, 0x80` with C++ SEH `fs:0x0` tracking 10 unwind states for `operator new`, `CExoString` temporaries, and `CResRef` construction). Key struct layouts & callees: `CTwoDimArrays` holds `C2DA* m_pMasterTable` at +0x00, `CExoArrayList<C2DA*> m_aTables` at +0x04 (m_nNumElements +0x04, m_nArraySize +0x08, m_pElements +0x0c), and `int m_bUseExcel` at +0x10. Each `C2DA` is 0x84 bytes with an embedded `I2DAProducer` / row interface subobject at +0x1c whose vtable slot 2 (+0x08) is `GetNumRows()`. Algorithm: allocates `m_pMasterTable = new C2DA("2DAs", 0)` (0x00658aa0) and calls `Load2DArray()` (0x00659a70). For each row `i` in `[0, GetNumRows())`, allocates `pTable = new C2DA()` (0x00658b90), queries integer column `"UseExcel"` (0x00658620), and if `m_bUseExcel && nUseExcel > 0`, reads `"Workbook"` and `"Worksheet"` and invokes `pTable->LoadFromExcel(...)`. If Excel loading was skipped or failed, reads `"File"`; if non-empty, constructs `CResRef(sFile)`, calls `SetResRef(resRef, 0)` and `Load2DArray()`. Failed `C2DA` instances are deleted via virtual scalar deleting destructor vtable[0] and a NULL slot is appended to `m_aTables` so table indices remain aligned with `2DAs.2da` row numbers; `bAllLoaded &= bLoaded` accumulates overall status. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen note: caching `CExoArrayList<C2DA*>* pTables = &m_aTables` before the loop breaks the `/G7` graph-coloring tie in favor of assigning `ESI` to `{pTable, bLoadFromFile, &m_aTables}` and `EDI` to `bLoaded`, and using `for (int i = 0; i < nNumRows; i++)` places `add ebp, 1` after `~sTableName()`, producing a 100.00% byte-identical match.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* sText);
    ~CExoString();
    CExoString& operator=(const CExoString& other);

    int IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }
};

class CResRef {
public:
    unsigned int m_nData[4];

    CResRef(const char* sName);
    CResRef(const CExoString& sName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class C2DARowInterface {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();

    unsigned char m_pad04[0x18];
    C2DARowInterface m_rowInterface; // +0x1C
    unsigned char m_pad20[0x64];     // total size 0x84

    C2DA();
    C2DA(CResRef resRef, int bAutoRequest);

    int Load2DArray();
    int LoadFromExcel(const CExoString& sWorkbook, const CExoString& sWorksheet);
    void SetResRef(const CResRef& resRef, int bAutoRequest);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOutValue);
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOutValue);
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements; // +0x00
    int m_nArraySize;   // +0x04
    T* m_pElements;     // +0x08

    void Allocate(int nSize);

    __forceinline void Add(T elem) {
        if (m_nNumElements > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77c, "..\\commoninclude\\exobase.h", 0);
        }
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 0x10);
        }
        m_pElements[m_nNumElements] = elem;
        m_nNumElements++;
    }
};

class CTwoDimArrays {
public:
    C2DA* m_pMasterTable;              // +0x00
    CExoArrayList<C2DA*> m_aTables;    // +0x04
    int m_bUseExcel;                   // +0x10

    int Load2DArrays();
};

int CTwoDimArrays::Load2DArrays()
{
    int bAllLoaded = 0;

    m_pMasterTable = new C2DA("2DAs", 0);
    if (m_pMasterTable) {
        bAllLoaded = m_pMasterTable->Load2DArray();
        if (bAllLoaded) {
            int nNumRows = m_pMasterTable->m_rowInterface.GetNumRows();
            CExoArrayList<C2DA*>* pTables = &m_aTables;
            for (int i = 0; i < nNumRows; i++) {
                int bLoaded = 0;
                CExoString sTableName;
                C2DA* pTable = new C2DA();
                if (pTable) {
                    int nUseExcel = 0;
                    m_pMasterTable->GetINTEntry(i, "UseExcel", &nUseExcel);

                    int bLoadFromFile = 1;
                    if (m_bUseExcel && nUseExcel > 0) {
                        CExoString sWorkbook;
                        CExoString sWorksheet;
                        m_pMasterTable->GetCExoStringEntry(i, "Workbook", &sWorkbook);
                        m_pMasterTable->GetCExoStringEntry(i, "Worksheet", &sWorksheet);
                        bLoaded = pTable->LoadFromExcel(sWorkbook, sWorksheet);
                        sTableName = sWorkbook;
                        bLoadFromFile = (bLoaded == 0);
                    }

                    if (bLoadFromFile) {
                        CExoString sFile;
                        m_pMasterTable->GetCExoStringEntry(i, "File", &sFile);
                        if (!sFile.IsEmpty()) {
                            CResRef resRef(sFile);
                            pTable->SetResRef(resRef, 0);
                            bLoaded = pTable->Load2DArray();
                            sTableName = sFile;
                        } else {
                            bLoaded = 0;
                        }
                    }

                    if (!bLoaded) {
                        delete pTable;
                    }
                }

                if (bLoaded) {
                    pTables->Add(pTable);
                } else {
                    pTables->Add(0);
                }

                bAllLoaded &= bLoaded;
            }
        }
    }

    return bAllLoaded;
}
