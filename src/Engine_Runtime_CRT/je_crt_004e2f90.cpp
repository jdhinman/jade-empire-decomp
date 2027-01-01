// Function: je_crt_004e2f90
// Address:  0x004e2f90 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:35.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2f90
/*
 * Notes:
 * CGameObject_SoundSource::SlowModePitchShift is a thiscall method with no stack arguments. It first calls the parent object at this+0x30 through vtable slot +0x28; a nonzero immunity result returns immediately. Otherwise it walks the CExoArrayList of cue pointers at this+0x38 (count +0x38, elements +0x40) using the inlined exobase.h line 0x72b bounds assert. Each non-null cue receives SetParameterControl(cue, CExoString("SlowMode"), pitch) where pitch is loaded from g_pExoSound+0x2e4. The by-value string is constructed in the argument slot, so the caller has no SEH frame. Modders changing slow-mode audio should watch parent immunity, the cue array, the SlowMode parameter name, and the global pitch field.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoStringEx {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoStringEx(const char* szStr);
    ~CExoStringEx();
};

template <class T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CExoSound {
public:
    uint8_t m_pad00[0x2e4];
    float m_fSlowModePitch;
};

extern CExoSound* g_pExoSound;

class CSoundCue;

class CSoundParentObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsImmuneToSlowMode();
};

class CGameObject_SoundSource {
public:
    uint8_t m_pad00[0x30];
    CSoundParentObject* m_pParent;
    uint32_t m_nPad34;
    CExoArrayList<CSoundCue*> m_aCues;

    void SetParameterControl(CSoundCue* pCue, CExoStringEx sParamName, float fValue);
    void SlowModePitchShift();
};

void CGameObject_SoundSource::SlowModePitchShift() {
    if (m_pParent->IsImmuneToSlowMode()) {
        return;
    }
    for (int32_t i = 0; i < m_aCues.m_nCount; ++i) {
        CSoundCue* pCue = m_aCues[i];
        if (pCue != 0) {
            float fPitch = g_pExoSound->m_fSlowModePitch;
            SetParameterControl(pCue, "SlowMode", fPitch);
        }
    }
}
