// Function: je_crt_0052a000
// Address:  0x0052a000 (766 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:18:26.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052a000
/*
 * Notes:
 * CGuiAnimator::ClearAnimations (0x0052a000, 766 B) removes and frees queued GUI animation keyframe objects whose start timestamp is less than or equal to a cutoff time across up to five bitmask-selected animation channels.
 * 
 * Parameters & layout:
 * - this (ECX): CGuiAnimator containing five CExoArrayList<T*> channel lists: m_aPosAnims (+0x08, bit 0x01), m_aColorAnims (+0x14, bit 0x02), m_aAlphaAnims (+0x20, bit 0x04), m_aScaleAnims (+0x2c, bit 0x08), and m_aSoundAnims (+0x38, bit 0x10).
 * - dwChannelMask ([esp+0x4]): bitmask tested in order 0x01, 0x04, 0x02, 0x08, 0x10.
 * - fCutoffTime ([esp+0x8]): float threshold compared against each keyframe's m_fStartTime (+0x00).
 * 
 * Algorithm & side effects:
 * - For each enabled channel, iterates i = 0..m_nNum - 1 using bounds-checked CExoArrayList::operator[] (asserting via exobase.h line 0x72b).
 * - Whenever list[i]->m_fStartTime <= fCutoffTime, deletes list[i], removes index i via CExoArrayList::DelIndex (0x0057ebe0), and decrements i so the shifted next element is not skipped.
 * - Channels 0x01, 0x04, and 0x08 hold POD keyframe structs freed directly via operator delete (0x006b2306); channels 0x02 and 0x10 hold non-trivial keyframe types whose destructor (0x00659d60) is invoked when non-null before operator delete.
 * 
 * Codegen:
 * - Force-inlining CExoArrayList::operator[] and giving channels 0x02/0x10 a non-trivial destructor reproduces all ten bounds checks, the x87 fcomp/test ah,0x41/jp comparisons, lazy EBP push in channel 0x02, and exact register reuse.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    __forceinline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
};

struct CSimpleAnimKey {
    float m_fStartTime;
};

struct CComplexAnimKey {
    float m_fStartTime;
    ~CComplexAnimKey();
};

class CGuiAnimator {
public:
    unsigned char m_pad00[0x08];
    CExoArrayList<CSimpleAnimKey*> m_aPosAnims;     // +0x08
    CExoArrayList<CComplexAnimKey*> m_aColorAnims;  // +0x14
    CExoArrayList<CSimpleAnimKey*> m_aAlphaAnims;   // +0x20
    CExoArrayList<CSimpleAnimKey*> m_aScaleAnims;   // +0x2C
    CExoArrayList<CComplexAnimKey*> m_aSoundAnims;  // +0x38

    void ClearAnimations(uint32_t dwChannelMask, float fCutoffTime);
};

void CGuiAnimator::ClearAnimations(uint32_t dwChannelMask, float fCutoffTime) {
    if (dwChannelMask & 0x01) {
        for (int i = 0; i < m_aPosAnims.m_nNum; ++i) {
            if (m_aPosAnims[i]->m_fStartTime <= fCutoffTime) {
                delete m_aPosAnims[i];
                m_aPosAnims.DelIndex(i);
                --i;
            }
        }
    }
    if (dwChannelMask & 0x04) {
        for (int i = 0; i < m_aAlphaAnims.m_nNum; ++i) {
            if (m_aAlphaAnims[i]->m_fStartTime <= fCutoffTime) {
                delete m_aAlphaAnims[i];
                m_aAlphaAnims.DelIndex(i);
                --i;
            }
        }
    }
    if (dwChannelMask & 0x02) {
        for (int i = 0; i < m_aColorAnims.m_nNum; ++i) {
            if (m_aColorAnims[i]->m_fStartTime <= fCutoffTime) {
                delete m_aColorAnims[i];
                m_aColorAnims.DelIndex(i);
                --i;
            }
        }
    }
    if (dwChannelMask & 0x08) {
        for (int i = 0; i < m_aScaleAnims.m_nNum; ++i) {
            if (m_aScaleAnims[i]->m_fStartTime <= fCutoffTime) {
                delete m_aScaleAnims[i];
                m_aScaleAnims.DelIndex(i);
                --i;
            }
        }
    }
    if (dwChannelMask & 0x10) {
        for (int i = 0; i < m_aSoundAnims.m_nNum; ++i) {
            if (m_aSoundAnims[i]->m_fStartTime <= fCutoffTime) {
                delete m_aSoundAnims[i];
                m_aSoundAnims.DelIndex(i);
                --i;
            }
        }
    }
}
