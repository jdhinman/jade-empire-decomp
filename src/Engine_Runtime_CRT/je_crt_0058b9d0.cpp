// Function: je_crt_0058b9d0
// Address:  0x0058b9d0 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:37.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b9d0
/*
 * Notes:
 * CEffectList::RemoveByTag is a thiscall method with three stack arguments and ret 0xc: unsigned short nTagId, int nParam, and int bRemoveAll. It calls FindIndexByTagId at 0x0058b5c0. When bRemoveAll is nonzero it loops while the index is not -1; if the index is below m_aEffects.m_nNum it deletes the element and calls DelIndex at 0x0057ebe0, then searches again. The nIdx < count test lets MSVC drop the upper-bound half of the inlined operator[] assert, leaving only test esi,esi / jge. When bRemoveAll is zero and the index is not -1, it calls RemoveAt(nIdx, nParam) at 0x0058b720. Callers are 0x004be030 and 0x004c1d30. Modders removing tagged effects should treat the third argument as the remove-all switch.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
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

    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CActiveEffect {
    int m_nDummy;
};

class CEffectList {
public:
    CExoArrayList<CActiveEffect*> m_aEffects;

    int FindIndexByTagId(unsigned short nTagId);
    void RemoveAt(int nIndex, int nParam);
    void RemoveByTag(unsigned short nTagId, int nParam, int bRemoveAll);
};

void CEffectList::RemoveByTag(unsigned short nTagId, int nParam, int bRemoveAll) {
    int nIdx = FindIndexByTagId(nTagId);
    if (bRemoveAll) {
        while (nIdx != -1) {
            if (nIdx < m_aEffects.m_nNum) {
                delete m_aEffects[nIdx];
                m_aEffects.DelIndex(nIdx);
            }
            nIdx = FindIndexByTagId(nTagId);
        }
    } else {
        if (nIdx != -1) {
            RemoveAt(nIdx, nParam);
        }
    }
}
