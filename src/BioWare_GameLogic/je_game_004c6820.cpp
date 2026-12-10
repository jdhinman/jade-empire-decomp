// Function: je_game_004c6820
// Address:  0x004c6820 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:03:12.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6820
/*
 * Notes:
 * CNWSCreature::GetActiveStyle returns the currently selected combat style pointer from the creature's known styles array after checking both non-empty and bounds assertions.
 * 
 * Parameters: None (__thiscall, returns CCombatStyle* in eax with ret 0).
 * 
 * Key globals and fields: CNWSCreature::m_aStyles (+0x464: num at +0x464, array_size at +0x468, CCombatStyle** element at +0x46C) and m_nActiveStyleIndex (+0x584). Assertion failures report to g_pExoBase->m_pDebug->Assert (+0x8).
 * 
 * Algorithm: Checks m_aStyles.num > 0; if not, triggers assertion at ccreature.cpp line 10777 with message "This creature knows no styles.". Loads m_nActiveStyleIndex into edi and bounds-checks it via CExoArrayList::operator[] (asserting 0 <= idx < num at exobase.h line 1835), then returns m_aStyles.element[idx].
 * 
 * Compiler codegen details: MSVC 7.1 inlines CExoArrayList::operator[] and duplicates the final array load (mov reg, [esi+0x46C]; mov eax, [reg+edi*4]) across the assertion-taken and fast paths.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CCombatStyle;

struct CStyleArrayList {
    int num;
    int array_size;
    CCombatStyle** element;

    CCombatStyle* operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= num) {
            g_pExoBase->m_pDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return element[nIdx];
    }
};

class CNWSCreature {
public:
    int m_nPad0[281];
    CStyleArrayList m_aStyles;
    int m_nPad1[69];
    int m_nActiveStyleIndex;

    CCombatStyle* GetActiveStyle();
};

CCombatStyle* CNWSCreature::GetActiveStyle() {
    if (m_aStyles.num <= 0) {
        g_pExoBase->m_pDebug->Assert(10777, ".\\ccreature.cpp", "This creature knows no styles.");
    }
    return m_aStyles[m_nActiveStyleIndex];
}
