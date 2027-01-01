// Function: je_crt_004e1530
// Address:  0x004e1530 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:40.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1530
/*
 * Notes:
 * ApplyPendingEffects is a thiscall method with no stack arguments, called from CCreature::Activate at 0x004cf500. It iterates i from 0 while i is less than the pending-effect count at this+0x28, bounds-checks through the inlined CExoArrayList operator[] (assert at exobase.h line 0x72b via g_pExoBase+8), loads the effect pointer from the array at this+0x30, and calls ApplyEffect(pEffect, 1, 0) at 0x004e0d90. After the loop it writes 0 to the count, dropping every pending entry without freeing the backing store. An empty list skips the loop and still clears the count. Modders watching creature activation should treat this as a drain of the secondary effect list.
 */

typedef int int32_t;

class CAssertLog {
public:
    void AssertFailed(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CAssertLog* m_pAssertLog;
};

extern CExoBase* g_pExoBase;

struct CGameEffect;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pAssertLog->AssertFailed(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

class CEffectManager {
public:
    unsigned char m_pad00[0x28];
    CExoArrayList<CGameEffect*> m_aPendingEffects;

    void ApplyEffect(CGameEffect* pEffect, int32_t a2, int32_t a3);
    void ApplyPendingEffects();
};

void CEffectManager::ApplyPendingEffects() {
    for (int32_t i = 0; i < m_aPendingEffects.m_nCount; ++i) {
        ApplyEffect(m_aPendingEffects[i], 1, 0);
    }
    m_aPendingEffects.m_nCount = 0;
}
