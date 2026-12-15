// Function: je_game_00666850
// Address:  0x00666850 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:18:25.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666850
/*
 * Notes:
 * Role & Subsystem:
 * EnumJoysticksCallback (VA 0x00666850, 96 bytes, BioWare_GameLogic.cpp) is the DirectInput 8 `LPDIENUMDEVICESCALLBACKA` callback invoked during gamepad/joystick enumeration. Upon discovering the first attached controller, it records its device descriptor, creates the `IDirectInputDevice8A` interface, binds the joystick data format, enumerates its axes, and stops enumeration.
 * 
 * Parameters & Struct Layout (__stdcall, 2 stack args, ret 0x8):
 * - pDeviceInstance ([esp+4]): `LPCDIDEVICEINSTANCEA` (580 bytes / `0x244` = `0x91` dwords; `guidInstance` at `+0x04`).
 * - pvRef ([esp+8]): `CInputJoystickManager*` context pointer:
 *   - +0x220 (`DIDEVICEINSTANCEA m_diDeviceInstance`, 580 bytes): copy of the enumerated device descriptor (`guidInstance` lands at `+0x224`).
 *   - +0x4BC (`int m_bJoystickFound`): set to 1 once a controller is detected.
 *   - +0x4C0 (`IDirectInput8A* m_pDirectInput`): DirectInput 8 factory interface.
 *   - +0x4CC (`IDirectInputDevice8A* m_pJoystick`): output pointer receiving the created joystick device.
 * 
 * Algorithm & Side Effects:
 * 1. Copies the 580-byte `DIDEVICEINSTANCEA` structure into `pManager->m_diDeviceInstance` (+0x220).
 * 2. Sets `pManager->m_bJoystickFound = 1` (+0x4BC).
 * 3. Calls `IDirectInput8A::CreateDevice` (vtable `+0x0C`) with `m_diDeviceInstance.guidInstance`, `&m_pJoystick`, and `NULL`.
 * 4. Calls `IDirectInputDevice8A::SetDataFormat` (vtable `+0x2C`) with `&c_dfDIJoystick2` (`0x00715da4`, `dwSize == 0x18`).
 * 5. Calls `IDirectInputDevice8A::EnumObjects` (vtable `+0x10`) with axis callback `0x00665bf0`, `pvRef = m_pJoystick`, and `dwFlags = DIDFT_AXIS` (`0x3`).
 * 6. Returns `DIENUM_STOP` (`0`) so only the first enumerated joystick is bound.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: emits `mov ecx, 0x91; rep movsd` for the 580-byte struct assignment, caches `&pManager->m_pJoystick` (`lea esi, [eax+0x4cc]`) in ESI across the `CreateDevice` and `SetDataFormat` COM `__stdcall` calls, then dereferences `esi = [esi]` for `EnumObjects`, returning `0` via `xor eax, eax; ret 0x8`.
 */

#include <windows.h>
#include "je_common.h"

struct DirectInputDataFormat {
    unsigned int dwSize;
};

struct DirectInputDeviceInstance {
    unsigned int dwSize;
    GUID guidInstance;
    unsigned char m_data[0x244 - 0x14];
};

struct IDirectInputDevice8Interface {
    virtual long __stdcall QueryInterface(const GUID&, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCapabilities(void*) = 0;
    virtual long __stdcall EnumObjects(int (__stdcall *pfnCallback)(const void*, void*), void* pvRef, unsigned int dwFlags) = 0;
    virtual long __stdcall GetProperty(const GUID&, void*) = 0;
    virtual long __stdcall SetProperty(const GUID&, const void*) = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
    virtual long __stdcall GetDeviceState(unsigned int, void*) = 0;
    virtual long __stdcall GetDeviceData(unsigned int, void*, unsigned int*, unsigned int) = 0;
    virtual long __stdcall SetDataFormat(const DirectInputDataFormat* pFormat) = 0;
};

struct IDirectInput8Interface {
    virtual long __stdcall QueryInterface(const GUID&, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateDevice(const GUID& rguid, IDirectInputDevice8Interface** ppDevice, void* pUnkOuter) = 0;
};

extern const DirectInputDataFormat g_diJoystickDataFormat;
extern int __stdcall EnumJoystickAxesCallback(const void* pDeviceObjectInstance, void* pvRef);

class CInputJoystickManager {
public:
    unsigned char m_pad000[0x220];
    DirectInputDeviceInstance m_diDeviceInstance; // +0x220 (0x244 bytes -> +0x464)
    unsigned char m_pad464[0x4BC - 0x464];
    int m_bJoystickFound;                         // +0x4BC
    IDirectInput8Interface* m_pDirectInput;       // +0x4C0
    unsigned char m_pad4C4[0x8];                  // +0x4C4..+0x4CB
    IDirectInputDevice8Interface* m_pJoystick;    // +0x4CC
};

int __stdcall EnumJoysticksCallback(const DirectInputDeviceInstance* pDeviceInstance, void* pvRef) {
    CInputJoystickManager* pManager = (CInputJoystickManager*)pvRef;
    pManager->m_diDeviceInstance = *pDeviceInstance;
    pManager->m_bJoystickFound = 1;
    pManager->m_pDirectInput->CreateDevice(pManager->m_diDeviceInstance.guidInstance, &pManager->m_pJoystick, 0);
    pManager->m_pJoystick->SetDataFormat(&g_diJoystickDataFormat);
    pManager->m_pJoystick->EnumObjects(EnumJoystickAxesCallback, pManager->m_pJoystick, 3);
    return 0;
}
