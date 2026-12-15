// Function: je_crt_00518d40
// Address:  0x00518d40 (320 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:15:01.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518d40
/*
 * Notes:
 * CEffectController::ApplyEffectParams (0x00518d40, 320 bytes) in Engine_Runtime_CRT.cpp.
 * 
 * Role & Subsystem:
 * Configures a timed visual/environment effect controller from a parameter descriptor (CEffectParams), forwarding color and parameter values to its optional render target, computing the 64-bit microsecond expiration timestamp and linear value decay rate, and copying the effect name.
 * 
 * Parameters & Key Offsets:
 * - this (CEffectController*): m_nEndTimeUs (uint64) at +0x10, m_sName (CEngineString, 12 bytes) at +0x18, m_pTarget (CEffectTarget*) at +0x28, m_fCurrentValue (float) at +0x30, m_fDecayRate (float) at +0x34
 * - pParams (CEffectParams*): m_fDuration (float) at +0x04, m_fEndValue (float) at +0x08, m_fStartValue (float) at +0x0c, m_vColor (Vector4) at +0x30, m_nParam1 (u32) at +0x40, m_nParam2 (u32) at +0x44
 * - g_pExoApp+0xd0: m_pTimer (CExoTimer*), GetCurrentTimeUs() returns uint64 in edx:eax
 * 
 * Algorithm & Codegen:
 * Copies m_vColor/m_nParam1/m_nParam2 and calls m_pTarget->SetColorAndParams if m_pTarget != NULL. If m_fDuration < 0.0f, sets both nEndTime and nDurationUs to 0xFFFFFFFFFFFFFFFFui64; otherwise fetches current microsecond time via local CExoTimer*, scales duration by 1,000,000.0f (__ftol2), and accumulates nEndTime += nDurationUs. Stores m_fCurrentValue = m_fStartValue, computes m_fDecayRate = (fStart == m_fEndValue) ? 0.0f : (fStart - m_fEndValue) / (float)nDurationUs using a local fDelta (yielding x87 fdivr + merge-point fstp), and assigns m_sName from a block-scoped CEngineString local so its stack slot overlaps the uint64-to-float fild QWORD temporary at [esp+0x10].
 */

#include "je_common.h"

struct CEngineString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CEngineString();
    CEngineString(const CEngineString& rhs);
    ~CEngineString();
    CEngineString& operator=(const CEngineString& rhs);
};

struct CExoTimer {
    unsigned __int64 GetCurrentTimeUs();
};

struct CExoApp {
    unsigned char m_pad00[0xd0];
    CExoTimer* m_pTimer;
};

extern CExoApp* g_pExoApp;

struct CEffectTarget {
    void SetColorAndParams(const Vector4* pColor, unsigned int nParam1, unsigned int nParam2);
};

struct CEffectParams {
    unsigned char m_pad00[0x04];
    float m_fDuration;
    float m_fEndValue;
    float m_fStartValue;
    unsigned char m_pad10[0x20];
    Vector4 m_vColor;
    unsigned int m_nParam1;
    unsigned int m_nParam2;

    CEngineString GetName();
};

class CEffectController {
public:
    unsigned char m_pad00[0x10];
    unsigned __int64 m_nEndTimeUs;
    CEngineString m_sName;
    unsigned char m_pad24[0x04];
    CEffectTarget* m_pTarget;
    unsigned char m_pad2c[0x04];
    float m_fCurrentValue;
    float m_fDecayRate;

    void ApplyEffectParams(CEffectParams* pParams);
};

void CEffectController::ApplyEffectParams(CEffectParams* pParams) {
    unsigned int nParam2 = pParams->m_nParam2;
    unsigned int nParam1 = pParams->m_nParam1;
    Vector4 vColor = pParams->m_vColor;
    if (m_pTarget != 0) {
        m_pTarget->SetColorAndParams(&vColor, nParam1, nParam2);
    }

    unsigned __int64 nEndTime;
    unsigned __int64 nDurationUs;
    if (pParams->m_fDuration < 0.0f) {
        nEndTime = (unsigned __int64)-1;
        nDurationUs = (unsigned __int64)-1;
    } else {
        CExoTimer* pTimer = g_pExoApp->m_pTimer;
        nEndTime = pTimer->GetCurrentTimeUs();
        nDurationUs = (unsigned __int64)(__int64)(pParams->m_fDuration * 1000000.0f);
        nEndTime += nDurationUs;
    }
    m_nEndTimeUs = nEndTime;

    float fStart = pParams->m_fStartValue;
    m_fCurrentValue = fStart;
    if (fStart == pParams->m_fEndValue) {
        m_fDecayRate = 0.0f;
    } else {
        float fDelta = fStart - pParams->m_fEndValue;
        m_fDecayRate = fDelta / (float)nDurationUs;
    }

    {
        CEngineString sName = pParams->GetName();
        m_sName = sName;
    }
}
