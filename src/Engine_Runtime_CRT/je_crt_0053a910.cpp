// Function: je_crt_0053a910
// Address:  0x0053a910 (821 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:19:00.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053a910
/*
 * Notes:
 * Subsystem & Role:
 * CPanelStyleSelect::LoadStartingStyles() populates the character-creation / style-selection panel's array of starting martial arts styles from the 2DA table (index 18 in the global 2DA list) and the rules combat style table (Engine_Runtime_CRT / Aurora rules & GUI subsystem).
 * 
 * Parameters & Key Struct Layout:
 * - `this` (CPanelStyleSelect*): embeds CExoArrayList<SStartingStyleEntry> m_aStartingStyles at +0x5c40 (12-byte header: m_nLength at +0x0, m_nAllocated at +0x4, m_pData at +0x8).
 * - `SStartingStyleEntry` (36 bytes / 0x24): m_nNameStrRef (+0x0), m_nDescStrRef (+0x4), m_nStyleId (+0x8), m_sMovieName (+0xc, 12-byte CExoString), m_sFullPath (+0x18, 12-byte CExoString).
 * - `CCombatStyleTable` (via g_pAppManager->m_pRules at +0xac -> m_pStyleTable at +0xc): m_pStyles (+0x4c, stride 0xbc) and m_nNumStyles (+0x50). Each SCombatStyleInfo holds m_nNameStrRef (+0x4), m_nDescStrRef (+0x8), and m_resPreviewMovie (+0x50, 16-byte CResRef).
 * - `C2DAManager` (*g_pp2DAManager): array length at +0x4, C2DA** data pointer at +0xc; table virtual interface at C2DA+0x1c with GetNumRows() at vtable slot +0x8.
 * 
 * Algorithm & Side Effects:
 * 1. Clears m_aStartingStyles (resetting m_nLength to 0 if > 0), fetches CRules and C2DA #18 (with bounds assertion at ../commoninclude\exobase.h:1835), and reads total row count via C2DA::m_table.GetNumRows().
 * 2. Initializes sDataPath = "HD0:\Data\" and an empty sMovieName CExoString.
 * 3. For each row i in [0, nNumRows), queries C2DA::GetINTEntry(i, "StartingStyle", &bStartingStyle).
 * 4. If bStartingStyle != 0, looks up name and description string references through CCombatStyleTable::GetStyle(i) (defaulting to 0 if null), reads the preview movie CResRef string into sMovieName, grows m_aStartingStyles (doubling capacity or starting at 16 via Allocate, asserting at exobase.h:1944), and writes all five fields of the new SStartingStyleEntry (including sDataPath + sMovieName), with per-access bounds assertions at exobase.h:1835.
 * 
 * Compiler Codegen Notes:
 * Using `if (nIndex < m_nNumStyles) return &m_pStyles[nIndex]; return 0;` in GetStyle combined with `g_pAppManager->GetRules()` inline getter for the movie lookup aligns MSVC 7.1 (/O2 /EHsc /G7) register phase at L102-L106 (`mov eax, ds:<addr>; mov eax, [eax+0xac]`) and reproduces the exact duplicated bounds checks, 0x4c-byte frame, and 4-state SEH unwind table across all 239 instructions.
 */

typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CResRef {
public:
    char m_resRef[16];
    const char* GetResRefStr() const;
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* szOther);
    CExoString operator+(const CExoString& sOther) const;
};

template <typename T>
class CExoArrayList {
public:
    int m_nLength;
    int m_nAllocated;
    T* m_pData;

    void Allocate(int nNewSize);

    void Clear() {
        int nLen = m_nLength;
        if (nLen > 0) {
            m_nLength = 0;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }

    void GrowOne() {
        if (m_nLength > m_nAllocated) {
            g_pExoBase->m_pExoDebug->Assert(0x798, "../commoninclude\\exobase.h", 0);
        }
        if (m_nLength == m_nAllocated) {
            Allocate(m_nAllocated > 0 ? m_nAllocated * 2 : 16);
        }
        m_nLength++;
    }
};

class C2DATableBase {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual int GetNumRows();
};

class C2DA {
public:
    int m_nPad0[7];
    C2DATableBase m_table;

    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

class C2DAManager {
public:
    int m_nPad0;
    int m_nLength;
    int m_nAllocated;
    C2DA** m_pData;

    C2DA* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct SCombatStyleInfo {
    int m_nPad0;
    int m_nNameStrRef;
    int m_nDescStrRef;
    int m_nPad1[17];
    CResRef m_resPreviewMovie;
    int m_nPad2[23];
};

class CCombatStyleTable {
public:
    int m_nPad0[19];
    SCombatStyleInfo* m_pStyles;
    uint32_t m_nNumStyles;

    SCombatStyleInfo* GetStyle(uint32_t nIndex) {
        if (nIndex < m_nNumStyles) {
            return &m_pStyles[nIndex];
        }
        return 0;
    }
};

class CRules {
public:
    int m_nPad0[3];
    CCombatStyleTable* m_pStyleTable;
};

class CAppManager {
public:
    int m_nPad0[43];
    CRules* m_pRules;
    CRules* GetRules() { return m_pRules; }
};

struct SStartingStyleEntry {
    int m_nNameStrRef;
    int m_nDescStrRef;
    int m_nStyleId;
    CExoString m_sMovieName;
    CExoString m_sFullPath;
};

extern C2DAManager** g_pp2DAManager;
extern CAppManager* g_pAppManager;

class CPanelStyleSelect {
public:
    int m_nPad0[5904];
    CExoArrayList<SStartingStyleEntry> m_aStartingStyles;

    void LoadStartingStyles();
};

void CPanelStyleSelect::LoadStartingStyles() {
    m_aStartingStyles.Clear();

    CRules* pRules = g_pAppManager->m_pRules;
    C2DA* pStyle2DA = (**g_pp2DAManager)[18];
    int nNumRows = pStyle2DA->m_table.GetNumRows();

    int nStyleCount = 0;
    CExoString sDataPath("HD0:\\Data\\");
    CExoString sMovieName;

    for (int i = 0; i < nNumRows; ++i) {
        int bStartingStyle;
        pStyle2DA->GetINTEntry(i, "StartingStyle", &bStartingStyle);
        if (bStartingStyle != 0) {
            int nNameStrRef = (pRules->m_pStyleTable->GetStyle(i) != 0) ? pRules->m_pStyleTable->GetStyle(i)->m_nNameStrRef : 0;
            int nDescStrRef = (pRules->m_pStyleTable->GetStyle(i) != 0) ? pRules->m_pStyleTable->GetStyle(i)->m_nDescStrRef : 0;

            sMovieName = g_pAppManager->GetRules()->m_pStyleTable->m_pStyles[i].m_resPreviewMovie.GetResRefStr();

            m_aStartingStyles.GrowOne();
            m_aStartingStyles[nStyleCount].m_nNameStrRef = nNameStrRef;
            m_aStartingStyles[nStyleCount].m_nDescStrRef = nDescStrRef;
            m_aStartingStyles[nStyleCount].m_nStyleId = i;
            m_aStartingStyles[nStyleCount].m_sMovieName = sMovieName;
            m_aStartingStyles[nStyleCount].m_sFullPath = sDataPath + sMovieName;
            nStyleCount++;
        }
    }
}
