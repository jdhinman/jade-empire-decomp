// Function: je_crt_0057fbe0
// Address:  0x0057fbe0 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:24:05.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fbe0
/*
 * Notes:
 * CStyleNameLookup::GetEntryNameStrRef (0x0057FBE0, __thiscall, 1 stack arg, ret 0x4) looks up the "STRREF_NAME" integer column from rules 2DA table index 12 for a given row index, returning 0 if the row is out of bounds.
 * 
 * Parameters & Key Offsets:
 * - nRow ([esp+0x20]): 32-bit signed 2DA row index; returns 0 immediately if nRow < 0.
 * - g_pGameRulesTables (0x0076C928): pointer to a wrapper whose +0x00 points to a C2DAArrayList (m_nNum at +0x04, m_pElements at +0x0C). Indexing [12] (+0x30) asserts via g_pExoBase->m_pExoDebug (+0x08) at "../commoninclude\\exobase.h" line 0x72B if m_nNum <= 12.
 * - C2DA: embeds C2DATableInterface at +0x1C with virtual GetNumRows() at vtable[0x08].
 * 
 * Algorithm & Codegen:
 * 1. Guards nRow < 0 (returns 0).
 * 2. Fetches table 12 via bounds-checked operator[](12) and guards nRow >= p2DA->m_table.GetNumRows() (returns 0).
 * 3. In an inner scope, constructs CExoString sCol("STRREF_NAME") (0x006534B0, protected by fs:0 SEH), calls C2DA::GetINTEntry (0x00658620) writing into local nOut, destroys sCol (0x005A1A50), and returns nOut. MSVC 7.1 (/O2 /EHsc) overlays nOut onto nRow's dead parameter stack slot ([esp+0x24]) while enregistering nRow in edi.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString(const char* pszSource);
    ~CExoString();
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class C2DATableInterface {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int32_t GetNumRows();
};

class C2DA {
public:
    uint8_t m_pad00[0x1c];
    C2DATableInterface m_table;

    int32_t GetINTEntry(int32_t nRow, const CExoString& sColumn, int32_t* pnOutValue);
};

class C2DAArrayList {
public:
    uint32_t m_nReserved00;
    int32_t m_nNum;
    uint32_t m_nArraySize;
    C2DA** m_pElements;

    C2DA* operator[](int32_t nIndex) {
        if (m_nNum <= nIndex) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGameRulesTables {
public:
    C2DAArrayList* m_pTables;
};

extern CGameRulesTables* g_pGameRulesTables;

class CStyleNameLookup {
public:
    int32_t GetEntryNameStrRef(int32_t nRow);
};

int32_t CStyleNameLookup::GetEntryNameStrRef(int32_t nRow) {
    if (nRow < 0) {
        return 0;
    }

    C2DA* p2DA = (*g_pGameRulesTables->m_pTables)[12];
    if (nRow >= p2DA->m_table.GetNumRows()) {
        return 0;
    }

    int32_t nOut;
    {
        CExoString sCol("STRREF_NAME");
        p2DA->GetINTEntry(nRow, sCol, &nOut);
    }
    return nOut;
}
