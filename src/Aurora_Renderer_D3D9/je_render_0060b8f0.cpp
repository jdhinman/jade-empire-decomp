// Function: je_render_0060b8f0
// Address:  0x0060b8f0 (439 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:43:16.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b8f0
/*
 * Notes:
 * CAuroraKeyframeFloatController::CAuroraKeyframeFloatController constructs a single-channel scalar keyframe animation controller in the Aurora D3D9 renderer subsystem (vtable 0x0070C120).
 * 
 * Parameters & Layout:
 * - this (CAuroraKeyframeFloatController*, 0x4C bytes): inherits CAuroraFloatControllerBase (0x3C bytes, virtual destructor; m_pOwner at +0x10; float scale/weight defaults 1.0f at +0x14, +0x24, +0x30; zeroed control fields at +0x04..+0x0C, +0x18..+0x20, +0x28, +0x34..+0x38). Derived fields: m_nChannelType (+0x3C), m_pTimes (+0x40), m_pValues (+0x44), m_nNumKeys (+0x48).
 * - pOwner (CAuroraAnimNode*): owning animation node/clip providing m_fTimeScale at +0x50 via GetTimeScale().
 * - pValues (const float*), pTimes (const float*): input keyframe value and normalized timestamp arrays.
 * - nNumKeys (int): keyframe count; nChannelType (int): controller channel/target identifier.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes the base controller fields and installs the derived vtable under an SEH unwind guard for the base destructor.
 * 2. Allocates m_pTimes and m_pValues via operator new[] (nNumKeys * 4 bytes each).
 * 3. Copies all nNumKeys entries, scaling each timestamp by pOwner->GetTimeScale() while copying values verbatim.
 * 4. Stores m_nNumKeys and m_nChannelType and returns this.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) 4x-unrolls the keyframe copy loop with a scalar remainder loop. Accessing m_fTimeScale through an inline GetTimeScale() method reproduces the exact commutative x87 fld/fmul operand ordering in the fourth unrolled iteration.
 */

struct CAuroraAnimNode
{
    unsigned char m_pad00[0x50];
    float m_fTimeScale;

    float GetTimeScale() const { return m_fTimeScale; }
};

class CAuroraFloatControllerBase
{
public:
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    CAuroraAnimNode* m_pOwner;
    float m_fField14;
    int m_nField18;
    int m_nField1C;
    int m_nField20;
    float m_fField24;
    int m_nField28;
    int m_nField2C;
    float m_fField30;
    int m_nField34;
    int m_nField38;

    CAuroraFloatControllerBase(CAuroraAnimNode* pOwner)
    {
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField04 = 0;
        m_pOwner = pOwner;
        m_fField14 = 1.0f;
        m_nField18 = 0;
        m_nField20 = 0;
        m_nField1C = 0;
        m_fField24 = 1.0f;
        m_nField28 = 0;
        m_nField34 = 0;
        m_fField30 = 1.0f;
        m_nField38 = 0;
    }

    virtual ~CAuroraFloatControllerBase();
};

class CAuroraKeyframeFloatController : public CAuroraFloatControllerBase
{
public:
    int m_nChannelType;
    float* m_pTimes;
    float* m_pValues;
    int m_nNumKeys;

    CAuroraKeyframeFloatController(
        CAuroraAnimNode* pOwner,
        const float* pValues,
        const float* pTimes,
        int nNumKeys,
        int nChannelType);
    virtual ~CAuroraKeyframeFloatController();
};

CAuroraKeyframeFloatController::CAuroraKeyframeFloatController(
    CAuroraAnimNode* pOwner,
    const float* pValues,
    const float* pTimes,
    int nNumKeys,
    int nChannelType)
    : CAuroraFloatControllerBase(pOwner)
{
    m_pTimes = new float[nNumKeys];
    m_pValues = new float[nNumKeys];

    for (int i = 0; i < nNumKeys; i++)
    {
        m_pTimes[i] = pTimes[i] * pOwner->GetTimeScale();
        m_pValues[i] = pValues[i];
    }

    m_nNumKeys = nNumKeys;
    m_nChannelType = nChannelType;
}
