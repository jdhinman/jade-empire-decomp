// Function: je_crt_0049c7a0
// Address:  0x0049c7a0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:48:17.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c7a0
/*
 * Notes:
 * CFloatInterpolator::CFloatInterpolator (Engine_Runtime_CRT.cpp, VA 0x0049c7a0, 93 B, __thiscall, ret 0x18) constructs a time-based scalar float interpolator object (vtable 0x006e8c60) that smoothly blends between two float values over a duration and invokes an apply callback on each update tick.
 * 
 * Parameters & layout (sizeof = 0x20):
 * - +0x00: vftable (0x006e8c60; vt[1] = Update(float fDeltaTime) at 0x0049c800, vt[5] = default Blend)
 * - +0x04: float m_fStartValue (arg1, [esp+0x4])
 * - +0x08: float m_fEndValue (arg2, [esp+0x8])
 * - +0x0c: float m_fElapsedTime (initialized to 0.0f)
 * - +0x10: float m_fInvDuration (computed from arg3 fDuration at [esp+0xc]: 0.0f when fDuration == 0.0f to guard against division by zero, else 1.0f / fDuration)
 * - +0x14: FloatApplyCallback m_pfnApplyCallback (arg4, [esp+0x10], called as pfn(fValue, m_pUserData))
 * - +0x18: FloatBlendFunc m_pfnBlendFunc (arg6, [esp+0x18], optional custom blend override; if null, Update dispatches to virtual vt[5])
 * - +0x1c: void* m_pUserData (arg5, [esp+0x14], opaque context pointer forwarded to m_pfnApplyCallback)
 * 
 * Behavior & codegen: Returns this in eax. Under MSVC 7.1 /O2, the ternary guard fDuration == 0.0f ? 0.0f : (1.0f / fDuration) emits fucompp / fnstsw ax / test ah, 0x44 / jp interleaved with the vtable and field stores, and assigning m_pUserData, m_pfnApplyCallback, m_pfnBlendFunc in the constructor body reproduces the exact eax/edx load and store order.
 */

typedef void (__cdecl *FloatApplyCallback)(float fValue, void* pUserData);
typedef float (__cdecl *FloatBlendFunc)(const float* pfStart, const float* pfEnd, float fAlpha);

class CFloatInterpolator {
public:
    float m_fStartValue;
    float m_fEndValue;
    float m_fElapsedTime;
    float m_fInvDuration;
    FloatApplyCallback m_pfnApplyCallback;
    FloatBlendFunc m_pfnBlendFunc;
    void* m_pUserData;

    virtual ~CFloatInterpolator();
    CFloatInterpolator(float fStartValue, float fEndValue, float fDuration, FloatApplyCallback pfnApplyCallback, void* pUserData, FloatBlendFunc pfnBlendFunc);
};

CFloatInterpolator::CFloatInterpolator(float fStartValue, float fEndValue, float fDuration, FloatApplyCallback pfnApplyCallback, void* pUserData, FloatBlendFunc pfnBlendFunc)
    : m_fStartValue(fStartValue),
      m_fEndValue(fEndValue),
      m_fElapsedTime(0.0f),
      m_fInvDuration(fDuration == 0.0f ? 0.0f : (1.0f / fDuration))
{
    m_pUserData = pUserData;
    m_pfnApplyCallback = pfnApplyCallback;
    m_pfnBlendFunc = pfnBlendFunc;
}
