// Function: je_crt_004eb4f0
// Address:  0x004eb4f0 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:38:35.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb4f0
/*
 * Notes:
 * CCreatureCombatAI::SelectBestStyle (0x004eb4f0, 403 B) in Engine_Runtime_CRT.cpp iterates a creature's combat style instance list to select the highest-scoring valid style matching an optional rule category filter.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EDI): CCreatureCombatAI* containing CExoArrayList<CCombatStyleInstance*> m_aStyles at +0x464 (+0x464 m_nNum, +0x46c m_pElements).
 * - nCategoryFilter (int, [esp+4] -> EBP): required style category ID, or -1 (0xffffffff) to accept any category.
 * - CCombatStyleInstance: +0x00 unsigned int m_nStyleId (valid when sign bit 31 is clear); +0x70 float m_fPriorityScore.
 * - Global rule lookup: g_pAppManager (0x0076c924) -> m_pRules (+0xac) -> m_pStyleTable (+0x0c) -> m_entries (+0x4c: CStyleEntryArray with m_pEntries at +0x00 and m_nEntryCount at +0x04; entry stride 0xbc = 188 bytes, m_nCategory at +0x74).
 * 
 * Algorithm & Side Effects:
 * - Initializes pBest = NULL and scans i = 0 .. m_aStyles.m_nNum - 1 using the bounds-checked CExoArrayList::operator[] (5 inlined assert sites referencing exobase.h:0x72b).
 * - Skips entries whose m_nStyleId has bit 31 set.
 * - Resolves the entry's rule table category (defaulting to -1 if out of bounds) and skips entries whose category does not match nCategoryFilter (when nCategoryFilter != -1).
 * - Keeps the entry with the highest strictly positive m_fPriorityScore (> 0.0f and > pBest->m_fPriorityScore when pBest != NULL) and returns pBest (or NULL if none qualify).
 * 
 * Compiler Codegen & Modding Notes:
 * - Returning 32-bit int ((~(m_nStyleId >> 31)) & 1) from IsValidStyle() emits shr eax, 31; not eax; test al, 1, and calling GetEntry on the embedded CStyleEntryArray subobject at +0x4c reproduces add eax, 0x4c across all 119 instructions.
 * - Modders tuning AI combat style selection or custom martial arts categories can adjust style priority weights (+0x70) or hook this selector to bias AI style switching.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

struct CStyleRuleEntry {
    unsigned char m_pad00[0x74];
    int m_nCategory;
    unsigned char m_pad78[0x44];
};

struct CStyleEntryArray {
    CStyleRuleEntry* m_pEntries;
    unsigned int m_nEntryCount;

    CStyleRuleEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nEntryCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CStyleRuleTable {
    unsigned char m_pad00[0x4c];
    CStyleEntryArray m_entries;

    CStyleEntryArray* GetEntries() { return &m_entries; }
};

struct CRulesSubSystem {
    unsigned char m_pad00[0xc];
    CStyleRuleTable* m_pStyleTable;
};

struct CAppManager {
    unsigned char m_pad00[0xac];
    CRulesSubSystem* m_pRules;

    CRulesSubSystem* GetRules() { return m_pRules; }
};

extern CAppManager* g_pAppManager;

struct CCombatStyleInstance {
    unsigned int m_nStyleId;
    unsigned char m_pad04[0x6c];
    float m_fPriorityScore;

    int IsValidStyle() { return ((~(m_nStyleId >> 31)) & 1); }
};

class CCombatStyleList {
public:
    int m_nNum;
    int m_nArraySize;
    CCombatStyleInstance** m_pElements;

    CCombatStyleInstance*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCreatureCombatAI {
public:
    unsigned char m_pad00[0x464];
    CCombatStyleList m_aStyles;

    CCombatStyleInstance* SelectBestStyle(int nCategoryFilter);
};

CCombatStyleInstance* CCreatureCombatAI::SelectBestStyle(int nCategoryFilter) {
    CCombatStyleInstance* pBest = 0;
    for (int i = 0; i < m_aStyles.m_nNum; ++i) {
        if (m_aStyles[i]->IsValidStyle()) {
            unsigned int nStyleId = m_aStyles[i]->m_nStyleId;
            CStyleRuleEntry* pRule = g_pAppManager->GetRules()->m_pStyleTable->GetEntries()->GetEntry(nStyleId);
            int nCategory = -1;
            if (pRule != 0) {
                nCategory = pRule->m_nCategory;
            }
            if (nCategoryFilter == -1 || nCategoryFilter == nCategory) {
                if ((pBest == 0 || m_aStyles[i]->m_fPriorityScore > pBest->m_fPriorityScore) && m_aStyles[i]->m_fPriorityScore > 0.0f) {
                    pBest = m_aStyles[i];
                }
            }
        }
    }
    return pBest;
}
