// Function: je_crt_004e5830
// Address:  0x004e5830 (1817 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:45:10.671Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5830
/*
 * Notes:
 * Role & Subsystem:
 * CGemTableManager::LoadGemTable (Engine_Runtime_CRT.cpp / BioWare rules & item table loader) populates the in-memory array of amulet gem definitions (`CGemEntry`) by joining Jade Empire's `items.2da` (table index 0x0c) with `gems.2da` (table index 0x47), initializing each gem's model name, icon ResRef, localized string references, upgrade metadata, alignment bounds, and three effect slots.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall taking `this` (CGemTableManager*) in ECX, with `CExoArrayList<CGemEntry> m_aGems` at +0x00 (`m_nNum` +0x00, `m_nAllocated` +0x04, `m_pElements` +0x08).
 * - Global `g_pRulesManager` (+0x00 `C2daManager*`) provides `GetTable(0x47)` for `gems.2da` and bounds-checked table array (`m_nNumTables` +0x04, `m_ppTables` +0x0c) indexed at 0x0c for `items.2da`.
 * - `C2daTable` embeds `C2daInner` at +0x1c with virtual `GetNumRows()` (+0x08) and `GetStringValue(row, col, CExoString*)` (+0x0c), plus non-virtual `GetIntValue` overloads by integer column index or `const CExoString&` column name.
 * - `CGemEntry` (size 0x5c = 92 bytes): `m_nItems2daRow` (+0x04), `m_nGemId` (+0x08), `m_nNameStrRef` (+0x0c), `m_nDescStrRef` (+0x10), `CResRef m_resIcon` (+0x14, 16 bytes), `CExoString m_sModelName` (+0x24, 12 bytes), `m_nField30` (+0x30), `m_nLevel` (+0x34), `m_nUpgradeCost` (+0x38), `m_nUpgrade` (+0x3c), `m_nUniqueSet` (+0x40), `m_nMinAlignment` (+0x50), `m_nMaxAlignment` (+0x54), `m_nAlignmentStrRef` (+0x58).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches `gems.2da` (0x47) and `items.2da` (0x0c), default-constructs a local `CExoString sTemp` (SEH state 0), and resizes `m_aGems` to `pGems2da->m_inner.GetNumRows()`.
 * 2. Iterates all rows `i` of `items.2da`, reading column 1 into `sTemp`. Only rows with `sTemp == "gems"` are processed.
 * 3. Reads `nGemId` from column 2; if `nGemId < m_aGems.GetNum()`, populates `m_aGems[nGemId]` from `items.2da` columns (3 -> m_nField30, 4 -> model name defaulting empty strings to `"IW_groundpile"`, 6 -> name StrRef, 7 -> description StrRef, 5 -> icon CResRef via implicit conversion) and from `gems.2da` named columns (`"Level"`, `"UpgradeCost"`, `"Upgrade"`, `"UniqueSet"`, `"MinAlignment"`, `"MaxAlignment"`, `"AlignmentSRTREF"`).
 * 4. Invokes `LoadGemEffect(pGems2da, nGemId, ...)` for `"Effect0"`, `"Effect1"`, and `"Effect2"`, then destroys `sTemp`.
 * 
 * Compiler Codegen:
 * - Inline `CGemEntry` setter methods prevent MSVC 7.1 from folding field offsets into `[base+idx*4+disp8]`, emitting exact two-instruction `lea reg, [base+idx*4]; mov [reg+field], val` sequences on all 13 element writes, while implicit `const char*` -> `const CExoString&` and `const CExoString&` -> `const CResRef&` conversions reproduce all 8 SEH states and the exact 0x90-byte stack frame layout.
 */

struct CExoAssertHandler {
    void ReportAssertion(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertHandler* m_pAssertHandler; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* szStr);
    int32_t operator==(const char* szOther);
};

struct CResRef {
    uint32_t m_aWords[4];

    CResRef(const CExoString& sName);
    CResRef operator=(const CResRef& other);
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;       // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    inline int32_t GetNum() const { return m_nNum; }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->ReportAssertion(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0
            );
        }
        return m_pElements[nIndex];
    }
};

struct C2daInner {
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual int32_t GetNumRows();                                                 // +0x08
    virtual int32_t GetStringValue(int32_t nRow, int32_t nCol, CExoString* pOut); // +0x0c
};

struct C2daTable {
    unsigned char m_pad00[0x1c];
    C2daInner m_inner; // +0x1c

    int32_t GetIntValue(int32_t nRow, int32_t nCol, int32_t* pOut);
    int32_t GetIntValue(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2daManager {
    unsigned char m_pad00[0x04];
    int32_t m_nNumTables;       // +0x04
    int32_t m_nAllocatedTables; // +0x08
    C2daTable** m_ppTables;     // +0x0c

    C2daTable* GetTable(int32_t nTableId);

    inline C2daTable* GetTableByIndex(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumTables) {
            g_pExoBase->m_pAssertHandler->ReportAssertion(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0
            );
        }
        return m_ppTables[nIndex];
    }
};

struct CRulesManager {
    C2daManager* m_p2daManager; // +0x00
};

extern CRulesManager* g_pRulesManager;

struct CGemEntry {
    int32_t m_nField00;         // +0x00
    int32_t m_nItems2daRow;     // +0x04
    int32_t m_nGemId;           // +0x08
    int32_t m_nNameStrRef;      // +0x0c
    int32_t m_nDescStrRef;      // +0x10
    CResRef m_resIcon;          // +0x14 (16 bytes -> +0x24)
    CExoString m_sModelName;    // +0x24 (12 bytes -> +0x30)
    int32_t m_nField30;         // +0x30
    int32_t m_nLevel;           // +0x34
    int32_t m_nUpgradeCost;     // +0x38
    int32_t m_nUpgrade;         // +0x3c
    int32_t m_nUniqueSet;       // +0x40
    unsigned char m_pad44[0x0c];
    int32_t m_nMinAlignment;    // +0x50
    int32_t m_nMaxAlignment;    // +0x54
    int32_t m_nAlignmentStrRef; // +0x58 (size = 0x5c = 92 bytes)

    inline void SetGemId(int32_t v) { m_nGemId = v; }
    inline void SetItems2daRow(int32_t v) { m_nItems2daRow = v; }
    inline void SetField30(int32_t v) { m_nField30 = v; }
    inline void SetModelName(CExoString& s) {
        if (s == "") {
            m_sModelName = "IW_groundpile";
        } else {
            m_sModelName = s;
        }
    }
    inline void SetNameStrRef(int32_t v) { m_nNameStrRef = v; }
    inline void SetDescStrRef(int32_t v) { m_nDescStrRef = v; }
    inline void SetIcon(const CExoString& s) { m_resIcon = s; }
    inline void SetLevel(int32_t v) { m_nLevel = v; }
    inline void SetUpgradeCost(int32_t v) { m_nUpgradeCost = v; }
    inline void SetUpgrade(int32_t v) { m_nUpgrade = v; }
    inline void SetUniqueSet(int32_t v) { m_nUniqueSet = v; }
    inline void SetMinAlignment(int32_t v) { m_nMinAlignment = v; }
    inline void SetMaxAlignment(int32_t v) { m_nMaxAlignment = v; }
    inline void SetAlignmentStrRef(int32_t v) { m_nAlignmentStrRef = v; }
};

struct CGemTableManager {
    CExoArrayList<CGemEntry> m_aGems; // +0x00

    void ResizeEntries(int32_t nCount);
    void LoadGemEffect(C2daTable* pGems2da, int32_t nGemId, const char* szColName);
    void LoadGemTable();
};

void CGemTableManager::LoadGemTable() {
    C2daTable* pGems2da = g_pRulesManager->m_p2daManager->GetTable(0x47);
    C2daTable* pItems2da = g_pRulesManager->m_p2daManager->GetTableByIndex(0x0c);

    CExoString sTemp;
    ResizeEntries(pGems2da->m_inner.GetNumRows());

    for (int32_t i = 0; i < pItems2da->m_inner.GetNumRows(); i++) {
        pItems2da->m_inner.GetStringValue(i, 1, &sTemp);
        if (sTemp == "gems") {
            int32_t nGemId;
            pItems2da->GetIntValue(i, 2, &nGemId);
            if (nGemId < m_aGems.GetNum()) {
                int32_t nVal;
                m_aGems[nGemId].SetGemId(nGemId);
                m_aGems[nGemId].SetItems2daRow(i);

                pItems2da->GetIntValue(i, 3, &nVal);
                m_aGems[nGemId].SetField30(nVal);

                pItems2da->m_inner.GetStringValue(i, 4, &sTemp);
                m_aGems[nGemId].SetModelName(sTemp);

                pItems2da->GetIntValue(i, 6, &nVal);
                m_aGems[nGemId].SetNameStrRef(nVal);

                pItems2da->GetIntValue(i, 7, &nVal);
                m_aGems[nGemId].SetDescStrRef(nVal);

                pItems2da->m_inner.GetStringValue(i, 5, &sTemp);
                m_aGems[nGemId].SetIcon(sTemp);

                pGems2da->GetIntValue(nGemId, "Level", &nVal);
                m_aGems[nGemId].SetLevel(nVal);

                pGems2da->GetIntValue(nGemId, "UpgradeCost", &nVal);
                m_aGems[nGemId].SetUpgradeCost(nVal);

                pGems2da->GetIntValue(nGemId, "Upgrade", &nVal);
                m_aGems[nGemId].SetUpgrade(nVal);

                pGems2da->GetIntValue(nGemId, "UniqueSet", &nVal);
                m_aGems[nGemId].SetUniqueSet(nVal);

                pGems2da->GetIntValue(nGemId, "MinAlignment", &nVal);
                m_aGems[nGemId].SetMinAlignment(nVal);

                pGems2da->GetIntValue(nGemId, "MaxAlignment", &nVal);
                m_aGems[nGemId].SetMaxAlignment(nVal);

                pGems2da->GetIntValue(nGemId, "AlignmentSRTREF", &nVal);
                m_aGems[nGemId].SetAlignmentStrRef(nVal);

                LoadGemEffect(pGems2da, nGemId, "Effect0");
                LoadGemEffect(pGems2da, nGemId, "Effect1");
                LoadGemEffect(pGems2da, nGemId, "Effect2");
            }
        }
    }
}
