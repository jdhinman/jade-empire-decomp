// Function: je_game_006822f0
// Address:  0x006822f0 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:58:17.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006822f0
/*
 * Notes:
 * Member function CRumbleManager::TriggerAllControllers(float fDurationSec, float fStrength) in the gameplay input/haptics subsystem (0x006822f0, 199 bytes, __thiscall, 4-byte scratch stack slot via push ecx).
 * 
 * Role and Algorithm:
 * Records the active rumble parameters into this->m_fLastDuration (offset 0x20E70), this->m_fCurrentDuration (offset 0x20E6C), and this->m_fStrength (offset 0x20E74), then iterates over all m_nControllerCount (offset 0x440) entries in the SControllerSlot array m_pControllers (offset 0x444, element stride 0x298 bytes, device handle at slot offset +0x1A4).
 * For each controller slot, dispatches two calls to g_pGameApp->m_RumbleDevice.SetMotorSpeed (g_pGameApp at 0x0076c924 + offset 0xDC, method 0x00666760): first for motor channel 2 and then for motor channel 1, passing scaled strength fStrength * (1.0f / 30.0f) (0x3d088889), duration in milliseconds (int)(fDurationSec * 1000.0f) (converted via _ftol2 at 0x006b32a0), and the slot's device handle.
 * 
 * Compiler Codegen Notes:
 * Inlining the fStrength * (1.0f / 30.0f) and (int)(fDurationSec * 1000.0f) expressions directly in both SetMotorSpeed argument lists allows MSVC 7.1 loop-invariant code motion to hoist both computations above the loop (into ebp and ebx) while preserving the direct memory comparison cmp DWORD PTR [esi+0x440], edi and loop-tail add eax, 1 / cmp eax, [esi+0x440].
 */

class CRumbleDevice {
public:
    void SetMotorSpeed(int nMotorId, float fSpeed, int nDurationMs, int nDeviceHandle);
};

struct CGameApp {
    unsigned char m_pad00[0xdc];
    CRumbleDevice m_RumbleDevice;
};

extern CGameApp* g_pGameApp;

struct SControllerSlot {
    unsigned char m_pad00[0x1a4];
    int m_nDeviceHandle;
    unsigned char m_pad1A8[0xf0];
};

class CRumbleManager {
public:
    unsigned char m_pad00[0x440];
    int m_nControllerCount;
    SControllerSlot* m_pControllers;
    unsigned char m_pad448[0x20a24];
    float m_fCurrentDuration;
    float m_fLastDuration;
    float m_fStrength;

    void TriggerAllControllers(float fDurationSec, float fStrength);
};

void CRumbleManager::TriggerAllControllers(float fDurationSec, float fStrength) {
    m_fLastDuration = fDurationSec;
    m_fCurrentDuration = fDurationSec;
    m_fStrength = fStrength;

    for (int i = 0; i < m_nControllerCount; ++i) {
        g_pGameApp->m_RumbleDevice.SetMotorSpeed(2, fStrength * (1.0f / 30.0f), (int)(fDurationSec * 1000.0f), m_pControllers[i].m_nDeviceHandle);
        g_pGameApp->m_RumbleDevice.SetMotorSpeed(1, fStrength * (1.0f / 30.0f), (int)(fDurationSec * 1000.0f), m_pControllers[i].m_nDeviceHandle);
    }
}
