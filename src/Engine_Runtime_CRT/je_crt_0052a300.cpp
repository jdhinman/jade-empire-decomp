// Function: je_crt_0052a300
// Address:  0x0052a300 (825 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:23:36.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052a300
/*
 * Notes:
 * CGuiExtentAnimator::AddExtentAnimation generates a sequence of linearly interpolated GUI rectangle keyframes (CGuiExtentKey) from the current/start extent to a target extent over a scheduled time window and appends them to the animator's keyframe array.
 * 
 * Parameters & layout:
 * - this (CGuiExtentAnimator*): holds float m_fCurrentTime at +0x04 and CExoArrayList<CGuiExtentKey*> m_aKeyframes at +0x08 (m_nUsed at +0x08, m_nAllocated at +0x0C, m_pElements at +0x10).
 * - pStartExtent, pTargetExtent (const CGuiExtent*): 16-byte integer extents { m_nLeft, m_nTop, m_nWidth, m_nHeight }.
 * - fDuration, fDelay (float): transition duration and start offset relative to m_fCurrentTime.
 * - nMode (int): 0 purges all existing keyframes via PurgeKeyframes(1, FLT_MAX); 2 purges keyframes after fDelay + m_fCurrentTime; other values append without purging.
 * 
 * Algorithm & side effects:
 * - Computes fStartTime = fDelay + m_fCurrentTime and fEndTime = fStartTime + fDuration.
 * - If fEndTime > fStartTime, takes startExtent from the last queued keyframe (if m_aKeyframes.m_nUsed > 0) or *pStartExtent, computes per-component integer deltas, and finds nMaxSteps = max(|dLeft|, |dTop|, |dWidth|, |dHeight|).
 * - When nMaxSteps > 0, steps fTime from fStartTime while fTime < fEndTime by |fDuration / nMaxSteps|, allocating a 0x14-byte CGuiExtentKey per step with truncated linear offsets and calling m_aKeyframes.Add(pKey).
 * - Always allocates and appends a final CGuiExtentKey holding *pTargetExtent at fEndTime (with null check).
 * 
 * Codegen: writing pKey->m_fTime = fTime after all four extent fields produces the exact eax/ecx/edx/eax/ecx round-robin coloring while letting the scheduler hoist the m_fTime store into the float-to-int stall slot.
 */

#include "je_common.h"
#include <math.h>
#include <stdlib.h>

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nUsed;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nUsed) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(const T& elem) {
        if (m_nUsed > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nUsed == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nUsed] = elem;
        m_nUsed++;
    }
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiExtent() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

struct CGuiExtentKey {
    float m_fTime;        // +0x00
    CGuiExtent m_extent;  // +0x04

    CGuiExtentKey() : m_fTime(0.0f) {}
};

struct CGuiExtentAnimator {
    uint32_t m_nFlags;                         // +0x00
    float m_fCurrentTime;                      // +0x04
    CExoArrayList<CGuiExtentKey*> m_aKeyframes; // +0x08

    void PurgeKeyframes(int bDelete, float fCutoffTime);
    void AddExtentAnimation(const CGuiExtent* pStartExtent, const CGuiExtent* pTargetExtent, float fDuration, float fDelay, int nMode);
};

void CGuiExtentAnimator::AddExtentAnimation(const CGuiExtent* pStartExtent, const CGuiExtent* pTargetExtent, float fDuration, float fDelay, int nMode) {
    if (nMode == 0) {
        PurgeKeyframes(1, 3.4028234663852886e+38f);
    } else if (nMode == 2) {
        PurgeKeyframes(1, fDelay + m_fCurrentTime);
    }

    float fStartTime = fDelay + m_fCurrentTime;
    float fEndTime = fStartTime + fDuration;

    if (fEndTime > fStartTime) {
        CGuiExtent startExtent;
        if (m_aKeyframes.m_nUsed > 0) {
            startExtent = m_aKeyframes[m_aKeyframes.m_nUsed - 1]->m_extent;
        } else {
            startExtent = *pStartExtent;
        }

        int nDeltaLeft = pTargetExtent->m_nLeft - startExtent.m_nLeft;
        int nDeltaTop = pTargetExtent->m_nTop - startExtent.m_nTop;
        int nDeltaWidth = pTargetExtent->m_nWidth - startExtent.m_nWidth;
        int nDeltaHeight = pTargetExtent->m_nHeight - startExtent.m_nHeight;

        int nMaxSteps = abs(nDeltaLeft);
        if (nMaxSteps < abs(nDeltaTop)) {
            nMaxSteps = abs(nDeltaTop);
        }
        if (nMaxSteps < abs(nDeltaWidth)) {
            nMaxSteps = abs(nDeltaWidth);
        }
        if (nMaxSteps < abs(nDeltaHeight)) {
            nMaxSteps = abs(nDeltaHeight);
        }

        if (nMaxSteps > 0) {
            float fTimeStep = (float)fabs(fDuration / (float)nMaxSteps);
            float fStepLeft = (float)nDeltaLeft / (float)nMaxSteps;
            float fStepTop = (float)nDeltaTop / (float)nMaxSteps;
            float fStepWidth = (float)nDeltaWidth / (float)nMaxSteps;
            float fStepHeight = (float)nDeltaHeight / (float)nMaxSteps;

            float fTime = fStartTime;
            int nStep = 1;
            while (fTime < fEndTime) {
                CGuiExtentKey* pKey = new CGuiExtentKey();
                pKey->m_extent.m_nLeft = startExtent.m_nLeft + (int)((float)nStep * fStepLeft);
                pKey->m_extent.m_nTop = startExtent.m_nTop + (int)((float)nStep * fStepTop);
                pKey->m_extent.m_nWidth = startExtent.m_nWidth + (int)((float)nStep * fStepWidth);
                pKey->m_extent.m_nHeight = startExtent.m_nHeight + (int)((float)nStep * fStepHeight);
                pKey->m_fTime = fTime;
                m_aKeyframes.Add(pKey);
                fTime += fTimeStep;
                nStep++;
            }
        }
    }

    CGuiExtentKey* pEndKey = new CGuiExtentKey();
    if (pEndKey != 0) {
        pEndKey->m_extent = *pTargetExtent;
        pEndKey->m_fTime = fEndTime;
        m_aKeyframes.Add(pEndKey);
    }
}
