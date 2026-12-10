// Function: je_crt_004fa3c0
// Address:  0x004fa3c0 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:40:26.179Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa3c0
/*
 * Notes:
 * CAnimController::SampleTrack (0x004fa3c0, 317 bytes) evaluates an indexed animation track, applies the controller's floating-point time/value scale factor, and checks the override table for any matching track ID replacement value.
 * 
 * Parameters:
 * - this (ecx): CAnimController* with CExoArrayList<SAnimOverrideEntry> m_aOverrides at +0x4C (8-byte entries: uint16_t m_nTrackId at +0x00, int32_t m_nValue at +0x04), float m_fTimeScale at +0x5C, and CExoArrayList<SAnimTrack> m_aTracks at +0x8C (8-byte entries).
 * - nTrackIndex (int32_t): zero-based index into m_aTracks.
 * - pOutValue (int32_t*): output pointer populated by SAnimTrack::Evaluate (0x004e18e0), scaled, and optionally overridden.
 * 
 * Algorithm and side effects:
 * 1. Resolves the track via GetTrack(nTrackIndex), which bounds-checks nTrackIndex < m_aTracks.m_nLength && nTrackIndex >= 0 before indexing via const CExoArrayList::operator[] (exobase.h line 0x731), and calls SAnimTrack::Evaluate(pOutValue) (0x004e18e0).
 * 2. If Evaluate returns non-zero (bResult != 0), scales *pOutValue in place by multiplying by m_fTimeScale (+0x5C) and truncating back to int32_t.
 * 3. Scans m_aOverrides[0..m_nLength-1] (bounds-checked via exobase.h line 0x72B). Whenever m_aOverrides[i].m_nTrackId matches GetTrack(nTrackIndex)->m_nTrackId, overwrites *pOutValue with m_aOverrides[i].m_nValue.
 * 4. Returns bResult.
 * 
 * Codegen notes: Splitting GetTrack() (range check) from const CExoArrayList::operator[] (0x731 assert) reproduces the exact double m_nLength comparison, and inline float-to-int truncation emits fnstcw / or ah, 0xc / fldcw / fistp / fldcw directly into [ebp+0x0].
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    const T& operator[](int32_t nIndex) const {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SAnimOverrideEntry {
    uint16_t m_nTrackId;
    uint16_t m_nPad02;
    int32_t m_nValue;
};

struct SAnimTrack {
    uint16_t m_nTrackId;
    uint16_t m_nPad02;
    int32_t m_nData;

    int32_t Evaluate(int32_t* pOutValue);
};

class CAnimController {
public:
    uint8_t m_pad00[0x4C];
    CExoArrayList<SAnimOverrideEntry> m_aOverrides;
    uint8_t m_pad58[0x04];
    float m_fTimeScale;
    uint8_t m_pad60[0x2C];
    CExoArrayList<SAnimTrack> m_aTracks;

    SAnimTrack* GetTrack(int32_t nIndex) {
        if (nIndex < m_aTracks.m_nLength && nIndex >= 0) {
            return (SAnimTrack*)&((const CExoArrayList<SAnimTrack>&)m_aTracks)[nIndex];
        }
        return 0;
    }

    int32_t SampleTrack(int32_t nTrackIndex, int32_t* pOutValue);
};

int32_t CAnimController::SampleTrack(int32_t nTrackIndex, int32_t* pOutValue) {
    int32_t bResult = GetTrack(nTrackIndex)->Evaluate(pOutValue);
    if (bResult) {
        *pOutValue = (int32_t)((float)(*pOutValue) * m_fTimeScale);
    }

    for (int32_t i = 0; i < m_aOverrides.m_nLength; ++i) {
        if (m_aOverrides[i].m_nTrackId == GetTrack(nTrackIndex)->m_nTrackId) {
            *pOutValue = m_aOverrides[i].m_nValue;
        }
    }

    return bResult;
}
