// Function: je_crt_004e0440
// Address:  0x004e0440 (361 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:26:22.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0440
/*
 * Notes:
 * CGameEffectList::ClearAllEffects tears down every effect attached to a game object. The owner pointer sits at +0x00. The main effect array is at +0x10, the temporary pointer list at +0x1c, and the two visual-effect arrays at +0x28 and +0x34. If the main array count is positive and the owner is non-null, the function first calls CGameObject::ClearTemporaryEffects. It then frees the temporary list storage. Each visual-effect array is drained while its count stays positive: the head CVisualEffect pointer is read through bounds-checked operator[] (assert line 0x731), index 0 is removed by the inlined DelIndex path (assert lines 0x7ee and 0x7f5, compacting remaining pointers downward), and a non-null visual effect is destroyed and freed. After each drain the array buffer is released and count, allocation, and pointer fields are zeroed. Asserts go through g_pExoBase+8. The matching lever was using operator[] for the head read so MSVC kept the target ecx/edx/eax scratch assignment in both drain loops.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CVisualEffect {
public:
    ~CVisualEffect();
};

class CGameObject {
public:
    void ClearTemporaryEffects();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void DelIndex(int nIndex) {
        int i = nIndex;
        if (i < 0 || i >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(0x7ee, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        m_nNum--;
        for (; i < m_nNum; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
        if (m_nNum < 0) {
            g_pExoBase->m_pErrorHandler->AssertFailed(0x7f5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
    }

    void Clear() {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nNum = 0;
    }
};

class CGameEffectList {
public:
    CGameObject* m_pOwner;
    int m_nPad4[3];
    CExoArrayList<void*> m_aEffects;
    CExoArrayList<void*> m_aTempList;
    CExoArrayList<CVisualEffect*> m_aVisualEffectsA;
    CExoArrayList<CVisualEffect*> m_aVisualEffectsB;

    void ClearAllEffects();
};

void CGameEffectList::ClearAllEffects() {
    if (m_aEffects.m_nNum > 0 && m_pOwner != 0) {
        m_pOwner->ClearTemporaryEffects();
    }

    m_aTempList.Clear();

    while (m_aVisualEffectsA.m_nNum > 0) {
        CVisualEffect* pVfx = m_aVisualEffectsA[0];
        m_aVisualEffectsA.DelIndex(0);
        if (pVfx != 0) {
            delete pVfx;
        }
    }
    m_aVisualEffectsA.Clear();

    while (m_aVisualEffectsB.m_nNum > 0) {
        CVisualEffect* pVfx = m_aVisualEffectsB[0];
        m_aVisualEffectsB.DelIndex(0);
        if (pVfx != 0) {
            delete pVfx;
        }
    }
    m_aVisualEffectsB.Clear();
}
