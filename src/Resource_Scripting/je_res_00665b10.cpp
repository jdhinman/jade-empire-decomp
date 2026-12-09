// Function: je_res_00665b10
// Address:  0x00665b10 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:02:58.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665b10
/*
 * Notes:
 * CreateConstantForceEffect initializes and starts a DirectInput 8 constant-force feedback effect on pDevice and stores the resulting IDirectInputEffect interface pointer at pState->m_pEffect (+0x464).
 * 
 * The function sets up two force-feedback axes (rgdwAxes = { 0, 4 } for X and Y), zeroed direction vectors (rglDirection = { 0, 0 }), a DICONSTANTFORCE payload with magnitude 10000 (DI_FFNOMINALMAX), and a 56-byte DIEFFECT descriptor (dwSize = 0x38, dwFlags = 0x12 for DIEFF_OBJECTOFFSETS | DIEFF_CARTESIAN, dwDuration = INFINITE, dwGain = 10000, dwTriggerButton = DIEB_NOTRIGGER, cAxes = 2, and pointers to axes, direction, and constant-force parameters). It calls IDirectInputDevice8::CreateEffect(g_GUID_ConstantForce, &eff, &pEffect, 0) (COM slot 18 at vtable +0x48). If the HRESULT is negative, it returns false immediately. Otherwise it saves pEffect into pState->m_pEffect, sends DISFFC_RESET (1) and DISFFC_SETACTUATORSON (0x10) via SendForceFeedbackCommand (COM slot 22 at +0x58), starts the effect via pEffect->Start(1, 0) (COM slot 7 at +0x1c), and returns true.
 */

struct SDirectInputConstantForce {
    long m_lMagnitude;
};

struct SDirectInputEffectDesc {
    unsigned long m_dwSize;
    unsigned long m_dwFlags;
    unsigned long m_dwDuration;
    unsigned long m_dwSamplePeriod;
    unsigned long m_dwGain;
    unsigned long m_dwTriggerButton;
    unsigned long m_dwTriggerRepeatInterval;
    unsigned long m_cAxes;
    unsigned long* m_rgdwAxes;
    long* m_rglDirection;
    void* m_lpEnvelope;
    unsigned long m_cbTypeSpecificParams;
    void* m_lpvTypeSpecificParams;
    unsigned long m_dwStartDelay;
};

class IDirectInputEffect {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2();
    virtual void __stdcall V3(); virtual void __stdcall V4(); virtual void __stdcall V5();
    virtual void __stdcall V6();
    virtual long __stdcall Start(unsigned long dwIterations, unsigned long dwFlags);
};

class IDirectInputDevice {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2();
    virtual void __stdcall V3(); virtual void __stdcall V4(); virtual void __stdcall V5();
    virtual void __stdcall V6(); virtual void __stdcall V7(); virtual void __stdcall V8();
    virtual void __stdcall V9(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14();
    virtual void __stdcall V15(); virtual void __stdcall V16(); virtual void __stdcall V17();
    virtual long __stdcall CreateEffect(const void* rguid, const SDirectInputEffectDesc* lpeff, IDirectInputEffect** ppdeff, void* punkOuter);
    virtual void __stdcall V19(); virtual void __stdcall V20(); virtual void __stdcall V21();
    virtual long __stdcall SendForceFeedbackCommand(unsigned long dwFlags);
};

struct SForceFeedbackState {
    unsigned char m_pad00[0x464];
    IDirectInputEffect* m_pEffect;
};

extern const unsigned char g_GUID_ConstantForce[16];

bool CreateConstantForceEffect(IDirectInputDevice* pDevice, SForceFeedbackState* pState) {
    unsigned long rgdwAxes[2] = { 0, 4 };
    long rglDirection[2] = { 0, 0 };
    SDirectInputConstantForce cf;
    cf.m_lMagnitude = 10000;

    IDirectInputEffect* pEffect = 0;

    SDirectInputEffectDesc eff;
    eff.m_dwSize = sizeof(SDirectInputEffectDesc);
    eff.m_dwFlags = 0x12;
    eff.m_dwDuration = 0xffffffff;
    eff.m_dwSamplePeriod = 0;
    eff.m_dwGain = 10000;
    eff.m_dwTriggerButton = 0xffffffff;
    eff.m_dwTriggerRepeatInterval = 0;
    eff.m_cAxes = 2;
    eff.m_rgdwAxes = rgdwAxes;
    eff.m_rglDirection = rglDirection;
    eff.m_lpEnvelope = 0;
    eff.m_cbTypeSpecificParams = sizeof(SDirectInputConstantForce);
    eff.m_lpvTypeSpecificParams = &cf;
    eff.m_dwStartDelay = 0;

    if (pDevice->CreateEffect(g_GUID_ConstantForce, &eff, &pEffect, 0) < 0) {
        return false;
    }

    pState->m_pEffect = pEffect;
    pDevice->SendForceFeedbackCommand(1);
    pDevice->SendForceFeedbackCommand(0x10);
    pEffect->Start(1, 0);
    return true;
}
