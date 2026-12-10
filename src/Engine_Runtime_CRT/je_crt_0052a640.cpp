// Function: je_crt_0052a640
// Address:  0x0052a640 (378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:08:42.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052a640
/*
 * Notes:
 * CAnimationTrack::AddLinearRamp populates an animation track's keyframe list at offset 0x20 with evenly spaced intermediate keyframes ramping from fStartVal to fEndVal, followed by a terminal keyframe at fEndTime. Parameters: implicit this pointer in ecx (CAnimationTrack*), float fStartVal, float fEndVal, float fStep, float fDuration, float fDelay, and int bKeepExisting. When bKeepExisting is zero, existing keyframes are cleared via PurgeKeyframes(4, FLT_MAX). It computes fEndTime = m_fCurrentTime (+0x4) + fDuration + fDelay and fDelta = fEndVal - fStartVal. When fEndTime > m_fCurrentTime, fDelta != 0.0f, and fStep > 0.0f, it negates fStep if fDelta < 0.0f, computes nSteps = (unsigned int)(fDelta / fStep) and fTimeStep = (fEndTime - (m_fCurrentTime + fDelay)) / (float)nSteps, and allocates an 8-byte STrackKeyframe per step while fCurTime < fEndTime, inserting each into m_cKeyframes. Finally, it unconditionally allocates and inserts the endpoint keyframe (fEndTime, fEndVal). MSVC 7.1 emits inline fnstcw/fistp/fldcw truncation plus the 0x4f800000 (2^32) signed-to-unsigned float bias for (float)(unsigned int).
 */

struct STrackKeyframe {
    float m_fTime;
    float m_fValue;
};

struct CKeyframeList {
    int m_nDummy;
    void InsertKeyframe(STrackKeyframe** ppKey);
    void Add(STrackKeyframe* pKey) { InsertKeyframe(&pKey); }
};

struct CAnimationTrack {
    unsigned int m_pad00;
    float m_fCurrentTime;
    unsigned int m_pad08[6];
    CKeyframeList m_cKeyframes;

    void PurgeKeyframes(int nMode, float fThreshold);

    void AddKey(float fTime, float fVal) {
        STrackKeyframe* pKey = new STrackKeyframe;
        pKey->m_fValue = fVal;
        STrackKeyframe* pInsert = pKey;
        pKey->m_fTime = fTime;
        m_cKeyframes.InsertKeyframe(&pInsert);
    }

    void AddLinearRamp(float fStartVal, float fEndVal, float fStep, float fDuration, float fDelay, int bKeepExisting);
};

void CAnimationTrack::AddLinearRamp(float fStartVal, float fEndVal, float fStep, float fDuration, float fDelay, int bKeepExisting) {
    if (bKeepExisting == 0) {
        PurgeKeyframes(4, 3.402823466e+38f);
    }
    float fBaseTime = m_fCurrentTime;
    float fEndTime = fBaseTime + fDuration + fDelay;
    float fDelta = fEndVal - fStartVal;
    if (fEndTime > fBaseTime && fDelta != 0.0f && fStep > 0.0f) {
        if (fDelta < 0.0f) {
            fStep = fStep * -1.0f;
        }
        float fCurVal = fStartVal;
        float fCurTime = fBaseTime + fDelay;
        unsigned int nSteps = (unsigned int)(int)(fDelta / fStep);
        float fTimeStep = (fEndTime - fCurTime) / (float)nSteps;
        for (; fCurTime < fEndTime; fCurTime += fTimeStep) {
            AddKey(fCurTime, fCurVal);
            fCurVal += fStep;
        }
    }
    AddKey(fEndTime, fEndVal);
}
