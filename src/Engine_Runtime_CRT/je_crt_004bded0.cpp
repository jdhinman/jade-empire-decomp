// Function: je_crt_004bded0
// Address:  0x004bded0 (349 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:39:04.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bded0
/*
 * Notes:
 * CAnimTrackBuilder::BuildMergedCurve (Engine_Runtime_CRT.cpp, 0x004bded0, 349 bytes) builds a normalized 30-Hz keyframe time array and uploads animation channel value/tangent buffers into the track builder's curve sink.
 * 
 * Parameters (thiscall, ret 0x8):
 * - ppPrimary (CAnimPosChannel**): Pointer to optional primary animation channel (checked first).
 * - ppFallback (CAnimRotChannel**): Pointer to optional fallback animation channel used when *ppPrimary is null.
 * 
 * Key struct fields:
 * - CAnimPosChannel / CAnimRotChannel: m_pValues (+0x2C) and m_pTangents (+0x30) data buffers; each exposes GetKeyCount() (merged by /OPT:ICF in the binary).
 * - CAnimTrackBuilder: vtable slot 51 (+0xCC) GetCurveSink() returns CCurveSink* whose vtable slot 0 (+0x00) is SetKeyframes; m_nFlags (+0x04) bit 3 controls the looping boolean argument.
 * 
 * Algorithm and side effects:
 * 1. Queries GetKeyCount() from *ppPrimary if non-null, else from *ppFallback if non-null; returns 0 immediately if both channels are null.
 * 2. Computes fDuration = (float)nCount / 30.0f (using unsigned uint32-to-float conversion with 2^32 bias correction) and allocates two float arrays of length nCount (pfTimes and pfScratch).
 * 3. Populates pfTimes[i] = (float)i / (float)nCount for 0 <= i < (int)nCount, then clamps pfTimes[nCount - 1] = 1.0f.
 * 4. If GetCurveSink() is non-null, clears it via SetKeyframes(0, 0, 0, 0, 0.0f, 0).
 * 5. If GetCurveSink() is still non-null, selects m_pValues and m_pTangents from the active channel and invokes SetKeyframes(pfTimes, pValues, pTangents, nCount, fDuration, (m_nFlags >> 3) & 1), capturing the return value.
 * 6. Frees both pfTimes and pfScratch with operator delete[] and returns the upload result.
 * 
 * Compiler codegen notes:
 * Using two distinct channel classes (CAnimPosChannel and CAnimRotChannel) prevents MSVC 7.1 /O2 from tail-merging the two GetKeyCount() calls (which share a VA via /OPT:ICF). Keeping (float)nCount inline in the loop prevents loop-invariant reciprocal hoisting while still allowing CSE with the pre-loop conversion.
 */

class CAnimPosChannel {
public:
    uint32_t m_pad00[0x2C / 4];
    void* m_pValues;     // +0x2C
    void* m_pTangents;   // +0x30

    uint32_t GetKeyCount();
};

class CAnimRotChannel {
public:
    uint32_t m_pad00[0x2C / 4];
    void* m_pValues;     // +0x2C
    void* m_pTangents;   // +0x30

    uint32_t GetKeyCount();
};

class CCurveSink {
public:
    virtual int SetKeyframes(float* pfTimes, void* pValues, void* pTangents, int nCount, float fDuration, int bLooping);
};

class CAnimTrackBuilder {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual CCurveSink* GetCurveSink(); // +0xCC (slot 51)

    uint32_t m_nFlags; // +0x04

    int BuildMergedCurve(CAnimPosChannel** ppPrimary, CAnimRotChannel** ppFallback);
};

int CAnimTrackBuilder::BuildMergedCurve(CAnimPosChannel** ppPrimary, CAnimRotChannel** ppFallback)
{
    uint32_t nCount;
    if (*ppPrimary == 0) {
        if (*ppFallback == 0) {
            return 0;
        }
        nCount = (*ppFallback)->GetKeyCount();
    } else {
        nCount = (*ppPrimary)->GetKeyCount();
    }

    float fDuration = (float)nCount / 30.0f;
    float* pfTimes = new float[nCount];
    float* pfScratch = new float[nCount];
    int nResult = 0;

    for (int i = 0; i < (int)nCount; ++i) {
        pfTimes[i] = (float)i / (float)nCount;
    }
    pfTimes[nCount - 1] = 1.0f;

    if (GetCurveSink() != 0) {
        GetCurveSink()->SetKeyframes(0, 0, 0, 0, 0.0f, 0);
    }

    if (GetCurveSink() != 0) {
        void* pTangents = (*ppPrimary != 0) ? (*ppPrimary)->m_pTangents : (*ppFallback)->m_pTangents;
        void* pValues = (*ppPrimary != 0) ? (*ppPrimary)->m_pValues : (*ppFallback)->m_pValues;
        nResult = GetCurveSink()->SetKeyframes(pfTimes, pValues, pTangents, (int)nCount, fDuration, (m_nFlags >> 3) & 1);
    }

    if (pfTimes != 0) {
        delete[] pfTimes;
    }
    if (pfScratch != 0) {
        delete[] pfScratch;
    }
    return nResult;
}
