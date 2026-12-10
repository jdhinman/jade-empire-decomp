// Function: je_crt_004521d0
// Address:  0x004521d0 (378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:13:16.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004521d0
/*
 * Notes:
 * CStatusTimerList::UpdateTimers advances all status timers in a creature's CExoArrayList of CStatusTimerEntry pointers and deactivates expired non-persistent entries. Parameters: implicit this pointer in ecx (CStatusTimerList*, with m_nNum at 0x0 and m_pElement at 0x8) and CCreatureObject* pCreature. Iterating i from 0 to m_nNum - 1 using the bounds-checked CExoArrayList::operator[] (exobase.h line 0x72b) on every dereference, it first decrements m_fRemainingTime (+0x10) by g_pAppManager->m_fFrameDeltaTime (+0x20) whenever m_fRemainingTime > 0.0f. Next, if m_fRemainingTime <= 0.0f, m_bActive (+0x14) is non-zero, and m_bPersistent (+0x3c) is zero, it clears m_bActive to 0, fetches CCreatureStats* via virtual slot 0x7c (GetStats), and performs a saturating unsigned decrement by 1 on m_nActiveTimerCount (+0x90) so the counter never underflows below zero.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CAppManager {
    unsigned int m_pad00[8];
    float m_fFrameDeltaTime;
};
extern CAppManager* g_pAppManager;

struct CCreatureStats {
    unsigned int m_pad00[36];
    unsigned int m_nActiveTimerCount;
};

struct CCreatureObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureStats* GetStats() = 0;
};

struct CStatusTimerEntry {
    unsigned int m_pad00[4];
    float m_fRemainingTime;
    int m_bActive;
    unsigned int m_pad18[9];
    int m_bPersistent;
};

struct CStatusTimerList {
    int m_nNum;
    int m_nArraySize;
    CStatusTimerEntry** m_pElement;

    __forceinline CStatusTimerEntry* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void UpdateTimers(CCreatureObject* pCreature);
};

void CStatusTimerList::UpdateTimers(CCreatureObject* pCreature) {
    for (int i = 0; i < m_nNum; ++i) {
        if ((*this)[i]->m_fRemainingTime > 0.0f) {
            (*this)[i]->m_fRemainingTime -= g_pAppManager->m_fFrameDeltaTime;
        }
        if ((*this)[i]->m_fRemainingTime < 0.0f && (*this)[i]->m_bActive != 0 && (*this)[i]->m_bPersistent == 0) {
            (*this)[i]->m_bActive = 0;
            CCreatureStats* pStats = pCreature->GetStats();
            unsigned int nCur = pStats->m_nActiveTimerCount;
            unsigned int nSub = (nCur < 1) ? nCur : 1;
            pStats->m_nActiveTimerCount = nCur - nSub;
        }
    }
}
