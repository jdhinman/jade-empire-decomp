// Function: je_crt_0043b0a0
// Address:  0x0043b0a0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:03.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b0a0
/*
 * Notes:
 * InsertPatternIdle queues a type-2 combat action on the CCombatAI object. It first indexes the pattern pointer array at +0x24 with CExoArrayList::operator[](0), asserting at exobase.h 0x72b if the array is empty. The first pattern pointer becomes the action's leading field. The integer argument is converted to float with fild/fstp and stored in the action. A local Vector3 zero is copied into the last 12 bytes of the 24-byte record. The record is passed by pointer to the queue object at this+0x80, and the function returns 0. Modders changing idle-pattern insertion must keep the 24-byte action layout and the +0x80 queue pointer; an empty pattern array is a debug assert, not a silent no-op.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SCombatAction {
    void* m_pVptr;
    int m_nType;
    float m_fParam;
    Vector3 m_vZero;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCombatActionQueue {
public:
    void Insert(SCombatAction* pAction);
};

class CCombatAI {
public:
    unsigned char m_pad00[0x24];
    CExoArrayList<void*> m_aPatterns;
    unsigned char m_pad30[0x50];
    CCombatActionQueue* m_pQueue;

    int InsertPatternIdle(int nParam);
};

int CCombatAI::InsertPatternIdle(int nParam) {
    SCombatAction action;
    action.m_pVptr = m_aPatterns[0];
    Vector3 vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    action.m_nType = 2;
    action.m_fParam = (float)nParam;
    action.m_vZero = vZero;
    m_pQueue->Insert(&action);
    return 0;
}
