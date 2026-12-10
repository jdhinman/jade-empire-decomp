// Function: je_crt_00474580
// Address:  0x00474580 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:12:03.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474580
/*
 * Notes:
 * Subsystem: Timed visual/gameplay effect list management (Engine_Runtime_CRT / CTimedEffectList).
 * Role: CTimedEffectList::UpdateAll(float fDeltaTime) steps all active CTimedEffect objects in reverse order, removing and destroying any effect whose normalized progress reaches or exceeds 1.0f.
 * Parameters and struct layout:
 * - this (ecx): CTimedEffectList (CExoArrayList<CTimedEffect*>) with m_nNum (+0x00), m_nArraySize (+0x04), and m_pElements (+0x08).
 * - fDeltaTime ([esp+0x04]): elapsed frame time passed to each effect's virtual Update(float) method.
 * - CTimedEffect vtable: scalar deleting destructor at +0x00, Update(float) at +0x04.
 * Algorithm and edge cases:
 * Starts at i = m_nNum - 1 and iterates downward while i >= 0 so removing elements via DelIndex(i) does not skip subsequent items. Each iteration indexes via CExoArrayList::operator[], which performs a bounds check asserting into g_pExoDebug->m_pInternal->Assert(1835, "../commoninclude\\exobase.h", 0). It invokes pEffect->Update(fDeltaTime) and compares the x87 return value against 1.0f; when Update(fDeltaTime) >= 1.0f, it calls DelIndex(i) and deletes pEffect virtually (flag 1).
 * Modding hooks and codegen details:
 * Modders tweaking buff, fade, or visual effect durations can inspect the 1.0f completion threshold here. MSVC 7.1 keeps `this` in ebx, reverse index in edi, fDeltaTime in ebp, and pEffect in esi, emitting `fcomp 1.0f; fnstsw ax; test ah, 0x1; jne` for `>= 1.0f`.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoDebug {
public:
    unsigned char m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

class CTimedEffect {
public:
    virtual ~CTimedEffect();
    virtual float Update(float fDeltaTime);
};

class CTimedEffectList {
public:
    int m_nNum;
    int m_nArraySize;
    CTimedEffect** m_pElements;

    void DelIndex(int nIndex);

    inline CTimedEffect*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void UpdateAll(float fDeltaTime);
};

void CTimedEffectList::UpdateAll(float fDeltaTime) {
    for (int i = m_nNum - 1; i >= 0; --i) {
        CTimedEffect* pEffect = (*this)[i];
        if (pEffect->Update(fDeltaTime) >= 1.0f) {
            DelIndex(i);
            delete pEffect;
        }
    }
}
