// Function: je_render_005e5310
// Address:  0x005e5310 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:44:53.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5310
/*
 * Notes:
 * CAurVisibilityFilter::AcceptsObject tests a candidate scene object against both an include-rule list and an exclude-rule list, returning true only if all include rules match and no exclude rule matches.
 * 
 * Parameters: void* pObject (4-byte candidate object pointer; ret 4, returns bool in al).
 * 
 * Key fields: CAurVisibilityFilter stores fixed pointer array m_apInclude[8] (+0x4..+0x20) with count m_nIncludeCount (+0x24), followed by m_apExclude[8] (+0x28..+0x44) with count m_nExcludeCount (+0x48).
 * 
 * Algorithm: Iterates i = 0..m_nIncludeCount-1 calling MatchesVisibilityRule(pObject, m_apInclude[i]) (__cdecl returning bool); if any returns false, immediately returns false. Then iterates i = 0..m_nExcludeCount-1 calling MatchesVisibilityRule(pObject, m_apExclude[i]); if any returns true, immediately returns false. Returns true if both loops complete.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) keeps the rule array pointer in ebx and index in edi, uses add edi, 1 / add ebx, 4, aligns the second loop with lea esp, [esp+0], and shares a single xor al, al failure epilogue for both early exits.
 */

extern "C" bool MatchesVisibilityRule(void* pObject, void* pRule);

class CAurVisibilityFilter {
public:
    int m_nPad0;
    void* m_apInclude[8];
    int m_nIncludeCount;
    void* m_apExclude[8];
    int m_nExcludeCount;

    bool AcceptsObject(void* pObject);
};

bool CAurVisibilityFilter::AcceptsObject(void* pObject) {
    for (int i = 0; i < m_nIncludeCount; ++i) {
        if (!MatchesVisibilityRule(pObject, m_apInclude[i])) {
            return false;
        }
    }
    for (int i = 0; i < m_nExcludeCount; ++i) {
        if (MatchesVisibilityRule(pObject, m_apExclude[i])) {
            return false;
        }
    }
    return true;
}
