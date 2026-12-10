// Function: je_crt_004be360
// Address:  0x004be360 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:29:42.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be360
/*
 * Notes:
 * CCreatureEffectsHost::RemoveAllEffectsOfType removes all active status effects whose 16-bit m_nEffectType (+0x8) matches nEffectType from the embedded effect manager at offset 0x1a0 (with its CExoArrayList<CEffectRecord*> starting at offset 0x1b0). Parameters: implicit this pointer in ecx (CCreatureEffectsHost*) and integer nEffectType. Iterating i from 0 while i < m_cEffectManager.m_nNum, the function fetches each CEffectRecord* via the bounds-checked CExoArrayList::operator[] (exobase.h line 0x72b) and compares zero-extended m_nEffectType against nEffectType. On match, it calls m_cEffectManager.RemoveEffect(pEffect) and decrements i by 1 so the shifted element at slot i is not skipped on the subsequent loop increment. Reloading m_nNum from [edi+0x1b0] each iteration ensures safe termination as the list shrinks.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};

struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CExoGlobals* g_pExoGlobals;

struct CEffectRecord {
    unsigned int m_pad00[2];
    unsigned short m_nEffectType;
};

struct CEffectArray {
    int m_nNum;
    int m_nArraySize;
    CEffectRecord** m_pElement;

    __forceinline CEffectRecord* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CEffectManager {
    unsigned int m_pad00[4];
    CEffectArray m_aEffects;

    void RemoveEffect(CEffectRecord* pEffect);
};

struct CCreatureEffectsHost {
    unsigned int m_pad00[104];
    CEffectManager m_cEffectManager;

    void RemoveAllEffectsOfType(int nEffectType);
};

void CCreatureEffectsHost::RemoveAllEffectsOfType(int nEffectType) {
    CEffectArray& aEffects = m_cEffectManager.m_aEffects;
    for (int i = 0; i < aEffects.m_nNum; ++i) {
        CEffectRecord* pEffect = aEffects[i];
        if (pEffect->m_nEffectType == nEffectType) {
            m_cEffectManager.RemoveEffect(pEffect);
            --i;
        }
    }
}
