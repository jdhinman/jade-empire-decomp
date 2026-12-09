// Function: je_crt_004eccb0
// Address:  0x004eccb0 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:38:13.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eccb0
/*
 * Notes:
 * CActorSkillOwner::GetCategorySevenStyles collects up to 10 combat style IDs belonging to skill category 7 from an actor's skill list into the caller-supplied integer array pOutSlots (ret 0x4) and returns the number of matched entries found.
 * 
 * Starting with nCount = 0 and nIndex = 0, it retrieves the actor's CSkillList via virtual slot 30 (offset +0x78) and iterates entries with GetFirst() and GetNext() while pSkill is non-null and nIndex < 10. For each entry whose GetCategory() returns 7, it caches the 16-bit m_wSkillId at pSkill+0x0, indexes C2DA table 0xc from g_pRules->m_p2DAManager->m_a2DAs (+0x4, with CExoArrayList::operator[] asserting at c:\backup\bioware\jadepc\commoninclude\exobase.h line 0x72b), queries column 2 via GetINTEntry(wSkillId, 2, &nStyleId), stores nStyleId into pOutSlots[nIndex], and increments both nIndex and nCount.
 * 
 * After iteration completes, any remaining slots in [nIndex, 10) are filled with -1. If pOutSlots[0] is still -1 (no category-7 styles found), it writes the fallback style ID 0xc into pOutSlots[0] before returning nCount. Under MSVC 7.1 (/O2 /G7), caching wSkillId in a local unsigned short lets pSkill's register esi die before indexing m_a2DAs[0xc], while the trailing fill loop compiles to rep stosd with or eax, -1, matching all 74 instructions identically.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class C2DA {
public:
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct C2DAManager {
    unsigned char m_pad00[0x4];
    CExoArrayList<C2DA*> m_a2DAs;
};

struct CRules {
    C2DAManager* m_p2DAManager;
};

extern CRules* g_pRules;

struct CSkillEntry {
    unsigned short m_wSkillId;

    unsigned char GetCategory();
};

class CSkillList {
public:
    CSkillEntry* GetFirst();
    CSkillEntry* GetNext();
};

class CActorSkillOwner {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29();
    virtual CSkillList* GetSkillList();

    int GetCategorySevenStyles(int* pOutSlots);
};

int CActorSkillOwner::GetCategorySevenStyles(int* pOutSlots) {
    int nCount = 0;
    int nIndex = 0;
    CSkillEntry* pSkill = GetSkillList()->GetFirst();
    while (pSkill && nIndex < 10) {
        if (pSkill->GetCategory() == 7) {
            unsigned short wSkillId = pSkill->m_wSkillId;
            int nStyleId;
            g_pRules->m_p2DAManager->m_a2DAs[0xc]->GetINTEntry(wSkillId, 2, &nStyleId);
            pOutSlots[nIndex] = nStyleId;
            nIndex++;
            nCount++;
        }
        pSkill = GetSkillList()->GetNext();
    }
    for (; nIndex < 10; nIndex++) {
        pOutSlots[nIndex] = -1;
    }
    if (pOutSlots[0] == -1) {
        pOutSlots[0] = 0xc;
    }
    return nCount;
}
