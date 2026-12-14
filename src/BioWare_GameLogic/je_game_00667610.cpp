// Function: je_game_00667610
// Address:  0x00667610 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:35.378Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667610
/*
 * Notes:
 * CInputManager::PollInputStates polls all connected input devices and accumulates mapped control bindings into the manager's output input-state array.
 * 
 * Subsystem & Parameters:
 * - Belongs to the game input subsystem (CInputManager, __thiscall, no explicit arguments).
 * - Returns a pointer to m_aInputStates[0] at offset +0xE6E0 (three 28-byte SInputState structs, 84 bytes total).
 * 
 * Key Struct Layout & Offsets:
 * - CInputManager::m_aDevices[4] starts at +0x4D0, with each CInputDevice occupying 0x33A8 bytes and storing a connected/active flag at +0x32F8.
 * - CInputManager::m_aInputStates[3] resides at +0xE6E0 (stride 0x1C, 7 dwords per entry).
 * - Two parallel 44-entry (0x2C) int tables follow: m_aActionTarget at +0xE738 (mapping each binding slot to an SInputState index, or -1 if unbound) and m_aBindingParam at +0xE7E8.
 * 
 * Algorithm & Side Effects:
 * - Zero-initializes m_aInputStates (0x15 dwords via inline memset / rep stosd).
 * - Iterates over device indices 0..3. For each active device (m_bConnected != 0), calls CInputDevice::UpdateDeviceState(i, 0), then loops over binding indices 0..43. Whenever m_aActionTarget[j] != -1, invokes CInputManager::AccumulateBinding(&m_aInputStates[nTarget], i, j, m_aBindingParam[j]).
 * 
 * Compiler Codegen Notes:
 * - Caching m_aActionTarget[j] in a local int (nTarget) causes MSVC 7.1 (/O2) to anchor the inner loop induction pointer edi at m_aBindingParam (+0xE7E8) and read m_aActionTarget via [edi-0xB0], matching the original binary byte-for-byte.
 */

#include <string.h>

struct SInputState {
    int m_anData[7];
};

class CInputDevice {
public:
    unsigned char m_pad00[0x32F8];
    int m_bConnected;
    unsigned char m_pad32FC[0xAC];

    void UpdateDeviceState(int nDeviceIndex, int bReset);
};

class CInputManager {
public:
    unsigned char m_pad00[0x4D0];
    CInputDevice m_aDevices[4];
    unsigned char m_padD370[0x1370];
    SInputState m_aInputStates[3];
    int m_nReserved;
    int m_aActionTarget[44];
    int m_aBindingParam[44];

    void AccumulateBinding(SInputState* pState, int nDeviceIndex, int nBindingIndex, int nParam);
    SInputState* PollInputStates();
};

SInputState* CInputManager::PollInputStates()
{
    memset(m_aInputStates, 0, sizeof(m_aInputStates));
    for (int i = 0; i < 4; ++i)
    {
        if (m_aDevices[i].m_bConnected)
        {
            m_aDevices[i].UpdateDeviceState(i, 0);
            for (int j = 0; j < 44; ++j)
            {
                int nTarget = m_aActionTarget[j];
                if (nTarget != -1)
                {
                    AccumulateBinding(&m_aInputStates[nTarget], i, j, m_aBindingParam[j]);
                }
            }
        }
    }
    return m_aInputStates;
}
