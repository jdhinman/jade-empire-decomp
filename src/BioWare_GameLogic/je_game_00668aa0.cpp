// Function: je_game_00668aa0
// Address:  0x00668aa0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:26:23.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668aa0
/*
 * Notes:
 * Member function CRumbleTimer::Update() in the gamepad force-feedback/haptics subsystem (0x00668aa0, 204 bytes, __thiscall, 4-byte stack local via push ecx).
 * 
 * Role and Algorithm:
 * Polls the Windows multimedia clock via timeGetTime() (IAT 0x006e11cc) and checks two independent motor timeout timers on this:
 * 1. Left motor: m_nLeftStartTime (offset 0x33A0) and m_nLeftDuration (offset 0x3398). When unsigned (nNow - m_nLeftStartTime) > m_nLeftDuration, resets m_nLeftDuration = 0 and m_nLeftStartTime = 0xFFFFFFFF, then stops rumble output: if g_bUseXInput (0x0076d738) is non-zero, zeroes a 4-byte XINPUT_VIBRATION struct via memset and calls XInputSetState(0, &vib) (0x00668bdc); otherwise, checks g_pGameApp (0x0076c924), &g_pGameApp->m_InputSubsystem (offset +0xDC), and m_pForceEffect (app offset +0x540) and calls IDirectInputEffect::Stop() (COM vtable offset 0x20 = slot 8).
 * 2. Right motor: performs the identical expiration check and stop sequence for m_nRightStartTime (offset 0x33A4) and m_nRightDuration (offset 0x339C).
 * 
 * Compiler Codegen Notes:
 * Declaring timeGetTime with __declspec(dllimport) emits call DWORD PTR ds:<iat>, memset(&vib, 0, 4) emits a single DWORD zero store from ebx (which holds 0 throughout), and caching IDirectInputEffect* pEffect before the null test matches mov eax, [eax+0x540] / cmp eax, ebx.
 */

#include <string.h>

extern "C" __declspec(dllimport) unsigned int __stdcall timeGetTime();

struct XINPUT_VIBRATION {
    unsigned short wLeftMotorSpeed;
    unsigned short wRightMotorSpeed;
};

extern "C" unsigned int __stdcall XInputSetState(unsigned int dwUserIndex, XINPUT_VIBRATION* pVibration);

class IDirectInputEffect {
public:
    virtual int __stdcall V00();
    virtual int __stdcall V01();
    virtual int __stdcall V02();
    virtual int __stdcall V03();
    virtual int __stdcall V04();
    virtual int __stdcall V05();
    virtual int __stdcall V06();
    virtual int __stdcall V07();
    virtual int __stdcall Stop();
};

struct CInputSubsystem {
    unsigned char m_pad00[0x464];
    IDirectInputEffect* m_pForceEffect;
};

struct CGameApp {
    unsigned char m_pad00[0xdc];
    CInputSubsystem m_InputSubsystem;
};

extern CGameApp* g_pGameApp;
extern unsigned char g_bUseXInput;

class CRumbleTimer {
public:
    unsigned char m_pad00[0x3398];
    unsigned int m_nLeftDuration;
    unsigned int m_nRightDuration;
    unsigned int m_nLeftStartTime;
    unsigned int m_nRightStartTime;

    void Update();
};

void CRumbleTimer::Update() {
    unsigned int nNow = timeGetTime();

    if (nNow - m_nLeftStartTime > m_nLeftDuration) {
        m_nLeftDuration = 0;
        m_nLeftStartTime = 0xffffffff;
        if (g_bUseXInput) {
            XINPUT_VIBRATION vib;
            memset(&vib, 0, sizeof(vib));
            XInputSetState(0, &vib);
        } else if (g_pGameApp && &g_pGameApp->m_InputSubsystem) {
            IDirectInputEffect* pEffect = g_pGameApp->m_InputSubsystem.m_pForceEffect;
            if (pEffect) {
                pEffect->Stop();
            }
        }
    }

    if (nNow - m_nRightStartTime > m_nRightDuration) {
        m_nRightDuration = 0;
        m_nRightStartTime = 0xffffffff;
        if (g_bUseXInput) {
            XINPUT_VIBRATION vib;
            memset(&vib, 0, sizeof(vib));
            XInputSetState(0, &vib);
        } else if (g_pGameApp && &g_pGameApp->m_InputSubsystem) {
            IDirectInputEffect* pEffect = g_pGameApp->m_InputSubsystem.m_pForceEffect;
            if (pEffect) {
                pEffect->Stop();
            }
        }
    }
}
