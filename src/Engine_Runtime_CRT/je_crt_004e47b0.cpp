// Function: je_crt_004e47b0
// Address:  0x004e47b0 (392 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:10:04.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e47b0
/*
 * Notes:
 * Serializes an equipped or inventory spirit gem item and its variable-length list of active gem effects into an Aurora GFF structure (CGemItem::SaveGem, __thiscall, parameters CResGFF* pRes, CResStruct* pParentStruct, returns 1 on success or 0 on any write failure). Creates a child "Gem" struct under pParentStruct via pRes->AddStruct(&cGemStruct, pParentStruct, "Gem", 0). When m_nItemId (+0x4, unsigned short) is non-zero, writes "ItemID" via WriteFieldWORD. Creates the "GemsEffectList" GFF list via AddList and loops i from 0 to m_aEffects.m_nNum (+0x44) - 1, adding a list element struct per effect and writing non-zero "GemsEffectType" (+0x0), non-zero "GemsEffectValue" (+0x4), "GemsEffectCurValue" (+0x8), and float "GemsEffectDuration" (+0xc). Returns 0 immediately if any GFF operation fails. Compiler notes: MSVC 7.1 inlines the first CExoArrayList::operator[] bounds assertion (line 0x72b of exobase.h) while calling the outlined helper for the remaining three field accesses in the loop body.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct {
    int m_nStructId;

    CResStruct() {
        m_nStructId = -1;
    }
};

struct CResList {
    int m_nListA;
    int m_nListB;

    CResList() {
        m_nListA = -1;
        m_nListB = -1;
    }
};

class CResGFF {
public:
    int AddStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* pFieldId, unsigned int nStructId);
    int AddList(CResList* pNewList, CResStruct* pParentStruct, const char* pFieldId);
    int AddListElement(CResStruct* pNewStruct, CResList* pList, unsigned int nStructId);
    int WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* pFieldId);
    int WriteFieldINT(CResStruct* pStruct, int nVal, const char* pFieldId);
    int WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* pFieldId);
};

struct SGemEffect {
    int m_nEffectType;
    int m_nEffectValue;
    int m_nCurValue;
    float m_fDuration;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
    __declspec(noinline) T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

class CGemItem {
public:
    int m_nPad00;
    unsigned short m_nItemId;
    unsigned short m_nPad06;
    int m_nPad08[15];
    CExoArrayList<SGemEffect> m_aEffects;

    int SaveGem(CResGFF* pRes, CResStruct* pParentStruct);
};

int CGemItem::SaveGem(CResGFF* pRes, CResStruct* pParentStruct) {
    CResList cEffectList;
    CResStruct cEffectStruct;
    CResStruct cGemStruct;
    if (!pRes->AddStruct(&cGemStruct, pParentStruct, "Gem", 0)) {
        return 0;
    }
    if (m_nItemId != 0) {
        if (!pRes->WriteFieldWORD(&cGemStruct, m_nItemId, "ItemID")) {
            return 0;
        }
    }
    if (!pRes->AddList(&cEffectList, &cGemStruct, "GemsEffectList")) {
        return 0;
    }
    int nCount = m_aEffects.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        if (!pRes->AddListElement(&cEffectStruct, &cEffectList, 0)) {
            return 0;
        }
        const CExoArrayList<SGemEffect>& rConstEffects = m_aEffects;
        int nEffectType = rConstEffects[i].m_nEffectType;
        if (nEffectType != 0) {
            if (!pRes->WriteFieldINT(&cEffectStruct, nEffectType, "GemsEffectType")) {
                return 0;
            }
        }
        int nEffectValue = m_aEffects[i].m_nEffectValue;
        if (nEffectValue != 0) {
            if (!pRes->WriteFieldINT(&cEffectStruct, nEffectValue, "GemsEffectValue")) {
                return 0;
            }
        }
        if (!pRes->WriteFieldINT(&cEffectStruct, m_aEffects[i].m_nCurValue, "GemsEffectCurValue")) {
            return 0;
        }
        if (!pRes->WriteFieldFLOAT(&cEffectStruct, m_aEffects[i].m_fDuration, "GemsEffectDuration")) {
            return 0;
        }
    }
    return 1;
}
