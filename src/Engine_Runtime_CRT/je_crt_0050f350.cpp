// Function: je_crt_0050f350
// Address:  0x0050f350 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:06:21.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f350
/*
 * Notes:
 * Subsystem: Engine Runtime / Global Sample & Event Weight Recorder (Engine_Runtime_CRT.cpp).
 * Role: RecordProfileSample(int nTag) appends a 12-byte CProfileSample record (type=1, tag=nTag, weight=1) to the global sample list when sampling is enabled and accumulates the newly appended record's weight into g_nTotalSampleWeight.
 * 
 * Parameters & Key Struct Offsets:
 * - nTag (int, __cdecl): sample tag/identifier written to sample.m_nTag (+0x04).
 * - g_bSamplingDisabled (0x76cae0): global guard flag; returns immediately when non-zero.
 * - g_aProfileSamples (0x76cae4): global CProfileSampleList (+0x00 m_nNum at 0x76cae4, +0x04 m_nArraySize at 0x76cae8, +0x08 CProfileSample* m_pData at 0x76caec; Add at 0x50f210).
 * - g_nTotalSampleWeight (0x76cadc): global running sum updated by adding the last entry's m_nWeight (+0x08).
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x72b, "../commoninclude\\exobase.h", 0) (0x6531f0) fires if indexing m_nNum - 1 is out of bounds.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if g_bSamplingDisabled != 0.
 * 2. Constructs local CProfileSample { m_nType=1, m_nTag=nTag, m_nWeight=1 } and appends it via g_aProfileSamples.Add(sample).
 * 3. Indexes g_aProfileSamples[g_aProfileSamples.m_nNum - 1] via bounds-checked operator[] and adds its m_nWeight (+0x08) to g_nTotalSampleWeight.
 * 
 * Edge Cases & Modding Notes:
 * - Reads back m_nWeight from the appended slot (rather than hardcoding += 1) because Add() may merge or adjust the entry's weight.
 * - Compiler codegen: matches all 32 instructions verbatim, including ESI holding m_nNum - 1 and 12-byte element indexing via lea ecx, [esi+esi*2]; [edx+ecx*4+8].
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CProfileSample {
    int m_nType;
    int m_nTag;
    int m_nWeight;
};

class CProfileSampleList {
public:
    int m_nNum;
    int m_nArraySize;
    CProfileSample* m_pData;

    void Add(const CProfileSample& sample);

    CProfileSample& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

extern int g_nTotalSampleWeight;
extern int g_bSamplingDisabled;
extern CProfileSampleList g_aProfileSamples;

void __cdecl RecordProfileSample(int nTag) {
    if (g_bSamplingDisabled != 0) {
        return;
    }

    CProfileSample sample;
    sample.m_nType = 1;
    sample.m_nTag = nTag;
    sample.m_nWeight = 1;
    g_aProfileSamples.Add(sample);
    g_nTotalSampleWeight += g_aProfileSamples[g_aProfileSamples.m_nNum - 1].m_nWeight;
}
