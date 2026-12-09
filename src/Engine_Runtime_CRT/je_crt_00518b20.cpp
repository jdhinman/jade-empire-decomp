// Function: je_crt_00518b20
// Address:  0x00518b20 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:10.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518b20
/*
 * Notes:
 * Exact clean-room match for je_crt_00518b20.
 */

#include "je_common.h"

struct BioString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    ~BioString();
    BioString& operator=(const BioString& other);
};

struct ResRefWrap {
    char m_resRef[16];
    ResRefWrap(const BioString& str);
    ResRefWrap& operator=(const BioString& str);
};

struct TimerObj {
    uint64_t GetTime();
};

struct AppManager {
    uint8_t pad00[0xd0];
    TimerObj* m_pTimer;
};

extern AppManager* g_pAppManager;

struct FadeController {
    void SetFade(float a, float b, float c, float d, float e, int32_t f);
};

struct VisualEffectPart {
    uint8_t pad00[0x80];
    FadeController m_fade;
    void SetResRef(const ResRefWrap& ref);
};

struct EffectInitInfo {
    uint32_t m_nField00;
    float m_fDuration;
    float m_fStartVal;
    float m_fEndVal;
    uint32_t m_nField10;
    uint32_t m_bFade;
    uint8_t pad18[0x34];
    Vector3 m_vPos;

    __forceinline float GetDuration() const { return m_fDuration; }
    BioString GetTag();
    BioString GetModelName();
    BioString GetResName();
};

struct EffectInstance {
    uint8_t pad00[0x10];
    uint64_t m_nEndTime;
    ResRefWrap m_resTag;
    VisualEffectPart* m_pPartA;
    VisualEffectPart* m_pPartB;
    float m_fCurrentVal;
    float m_fRate;
    uint32_t m_nField38;

    void InitVisual(const BioString& name, Vector3 pos);
    void sub_00518b20(EffectInitInfo* info);
};

void EffectInstance::sub_00518b20(EffectInitInfo* info) {
    InitVisual(info->GetModelName(), info->m_vPos);

    uint64_t durationUs;
    uint64_t endTime;
    if (info->GetDuration() < 0.0f) {
        endTime = (uint64_t)-1;
        durationUs = (uint64_t)-1;
    } else {
        TimerObj* pTimer = g_pAppManager->m_pTimer;
        endTime = pTimer->GetTime();
        durationUs = (uint64_t)(int64_t)(info->GetDuration() * 1000000.0f);
        endTime += durationUs;
    }
    m_nEndTime = endTime;

    m_fCurrentVal = info->m_fEndVal;
    if (m_fCurrentVal == info->m_fStartVal) {
        m_fRate = 0.0f;
    } else {
        float diff = m_fCurrentVal - info->m_fStartVal;
        m_fRate = diff / (float)durationUs;
    }
    m_nField38 = info->m_nField10;

    if (info->m_bFade != 0) {
        if (m_pPartA != 0) {
            m_pPartA->m_fade.SetFade(1.0f, 0.0f, 0.05f, info->GetDuration() * 0.75f, info->GetDuration() * 0.25f, 0);
        }
        if (m_pPartB != 0) {
            m_pPartB->m_fade.SetFade(1.0f, 0.0f, 0.05f, info->GetDuration() * 0.75f, info->GetDuration() * 0.25f, 0);
        }
    }

    if (m_pPartB != 0) {
        m_pPartB->SetResRef(info->GetResName());
    }

    {
        BioString tag = info->GetTag();
        m_resTag = tag;
    }
}
