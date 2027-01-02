// Function: je_game_006689b0
// Address:  0x006689b0 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:48:02.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006689b0
/*
 * Notes:
 * Starts a controller vibration motor; __thiscall (byte motor, float strength, int duration), ret 0xc. Strength times 65535 is truncated to 16 bits and values up to 10000 are ignored. A null input device global also returns early. Motor 1 adds the duration to +0x3398 and motor 2 to +0x339c. When the byte flag is set, a zeroed pair of 16-bit speeds is filled for the chosen motor and passed with user 0 to a two-argument call that fits XInputSetState; the scale there is 65335, not 65535, which looks like an original typo. Otherwise the COM object at device+0x540 is called at vtable +0x1c with (1, 0), which fits IDirectInputEffect::Start, and a negative result is reported. Names are inferred from these call shapes.
 */

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned int nCount);

struct VibrationState {
    unsigned short m_nLeftMotorSpeed;
    unsigned short m_nRightMotorSpeed;
};

struct ForceFeedbackEffect {
    virtual long __stdcall QueryInterface(const void* pIid, void** ppOut) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Initialize(void* hInstance, unsigned long nVersion, const void* pGuid) = 0;
    virtual long __stdcall GetEffectGuid(void* pGuid) = 0;
    virtual long __stdcall GetParameters(void* pEffect, unsigned long nFlags) = 0;
    virtual long __stdcall SetParameters(const void* pEffect, unsigned long nFlags) = 0;
    virtual long __stdcall Start(unsigned long nIterations, unsigned long nFlags) = 0; // +0x1c
};

struct InputDevice {
    char m_pad000[0xdc];
    char m_aControllers[0x464];       // +0xdc
    ForceFeedbackEffect* m_pRumble;   // +0x540

    char* GetControllers() { return m_aControllers; }
};

extern InputDevice* g_pInputDevice;
extern InputDevice* g_pRumbleDevice;
extern bool g_bXInputAvailable;
extern const char g_sRumbleFailed[];
extern "C" unsigned long __stdcall XInputSetState(unsigned long nUser, VibrationState* pState);
extern void __cdecl ReportInputError(const char* sMessage);

class CRumbleManager {
public:
    char m_pad0000[0x3398];
    int m_nLeftTime;  // +0x3398
    int m_nRightTime; // +0x339c

    void StartMotor(unsigned char nMotor, float fStrength, int nDuration);
};

void CRumbleManager::StartMotor(unsigned char nMotor, float fStrength, int nDuration) {
    if ((unsigned short)(fStrength * 65535.0f) <= 10000) {
        return;
    }
    if (!g_pInputDevice || !g_pInputDevice->GetControllers()) {
        return;
    }

    switch (nMotor) {
    case 1:
        m_nLeftTime += nDuration;
        break;
    case 2:
        m_nRightTime += nDuration;
        break;
    }

    if (g_bXInputAvailable) {
        VibrationState state;
        memset(&state, 0, sizeof(state));
        if (nMotor == 1) {
            state.m_nLeftMotorSpeed = (unsigned short)(fStrength * 65335.0f);
        } else if (nMotor == 2) {
            state.m_nRightMotorSpeed = (unsigned short)(fStrength * 65335.0f);
        }
        XInputSetState(0, &state);
    } else {
        ForceFeedbackEffect* pRumble = g_pRumbleDevice->m_pRumble;
        if (pRumble && pRumble->Start(1, 0) < 0) {
            ReportInputError(g_sRumbleFailed);
        }
    }
}
