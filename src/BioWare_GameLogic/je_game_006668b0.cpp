// Function: je_game_006668b0
// Address:  0x006668b0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:11:51.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006668b0
/*
 * Notes:
 * EnumGamepadDevicesCallback (0x006668B0, 111 bytes, BioWare_GameLogic.cpp) is the DirectInput8 LPDIENUMDEVICESCALLBACKA callback invoked during gamepad enumeration to initialize the first detected controller.
 * 
 * Parameters & Layout:
 * - pDeviceInstance (const SDInputDeviceInstance*): 0x244-byte (0x91 dword) DIDEVICEINSTANCEA structure describing the enumerated DirectInput device, with m_guidInstance at offset +0x04.
 * - pUserContext (void*): pointer to CGamepadInputContext holding a copy of m_DeviceInstance at +0x220 (so guidInstance sits at +0x224), m_bDeviceFound at +0x4BC, IDirectInput8* m_pDirectInput at +0x4C0, and IDirectInputDevice8* m_pJoystickDevice at +0x4CC.
 * - Global g_dfJoystickFormat (0x00715DA4): static DIDATAFORMAT descriptor (size 0x18) passed to SetDataFormat.
 * 
 * Algorithm & Side Effects:
 * Copies the entire 0x244-byte device instance struct into pContext->m_DeviceInstance (+0x220) via rep movsd, sets m_bDeviceFound (+0x4BC) = 1, creates the DirectInput device via IDirectInput8::CreateDevice (vtable +0x0C) using &m_DeviceInstance.m_guidInstance, sets the joystick data format via SetDataFormat (vtable +0x2C), enumerates axes and buttons via EnumObjects (vtable +0x10) with EnumGamepadObjectsCallback (0x00665BF0) and flags 3 (DIDFT_AXIS | DIDFT_BUTTON), invokes ConfigureGamepadDevice (0x00665B10), and returns 0 (DIENUM_STOP) to stop enumeration after the first controller.
 * 
 * Modding & Codegen Notes:
 * Returning DIENUM_STOP unconditionally is why Jade Empire binds only the first enumerated DirectInput gamepad. Controller/XInput wrapper mods can hook this callback to filter specific VID/PID devices or skip virtual controllers before stopping enumeration.
 */

#include "je_common.h"

struct SDInputGuid {
    unsigned long m_nData1;
    unsigned short m_nData2;
    unsigned short m_nData3;
    unsigned char m_anData4[8];
};

struct SDInputDeviceInstance {
    unsigned long m_nSize;
    SDInputGuid m_guidInstance;
    unsigned char m_pad14[0x230];
};

struct SDInputDataFormat {
    unsigned long m_nSize;
    unsigned long m_nObjSize;
    unsigned long m_nFlags;
    unsigned long m_nDataSize;
    unsigned long m_nNumObjs;
    void* m_pObjData;
};

class IDirectInputDevice8Interface {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCapabilities(void* pCaps) = 0;
    virtual long __stdcall EnumObjects(int (__stdcall *pfnCallback)(const void*, void*), void* pvRef, unsigned long dwFlags) = 0;
    virtual long __stdcall GetProperty(const void* rguidProp, void* pdiph) = 0;
    virtual long __stdcall SetProperty(const void* rguidProp, const void* pdiph) = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
    virtual long __stdcall GetDeviceState(unsigned long cbData, void* lpvData) = 0;
    virtual long __stdcall GetDeviceData(unsigned long cbObjectData, void* rgdod, unsigned long* pdwInOut, unsigned long dwFlags) = 0;
    virtual long __stdcall SetDataFormat(const SDInputDataFormat* lpdf) = 0;
};

class IDirectInput8Interface {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateDevice(const SDInputGuid* rguid, IDirectInputDevice8Interface** lplpDirectInputDevice, void* pUnkOuter) = 0;
};

struct CGamepadInputContext {
    unsigned char m_pad00[0x220];
    SDInputDeviceInstance m_DeviceInstance;
    unsigned char m_pad464[0x58];
    int m_bDeviceFound;
    IDirectInput8Interface* m_pDirectInput;
    unsigned char m_pad4C4[0x08];
    IDirectInputDevice8Interface* m_pJoystickDevice;
};

extern const SDInputDataFormat g_dfJoystickFormat;
int __stdcall EnumGamepadObjectsCallback(const void* pObjInstance, void* pvRef);
void __cdecl ConfigureGamepadDevice(IDirectInputDevice8Interface* pDevice, CGamepadInputContext* pContext);

int __stdcall EnumGamepadDevicesCallback(const SDInputDeviceInstance* pDeviceInstance, void* pUserContext) {
    CGamepadInputContext* pContext = (CGamepadInputContext*)pUserContext;
    pContext->m_DeviceInstance = *pDeviceInstance;
    pContext->m_bDeviceFound = 1;
    pContext->m_pDirectInput->CreateDevice(&pContext->m_DeviceInstance.m_guidInstance, &pContext->m_pJoystickDevice, 0);
    pContext->m_pJoystickDevice->SetDataFormat(&g_dfJoystickFormat);
    pContext->m_pJoystickDevice->EnumObjects(EnumGamepadObjectsCallback, pContext->m_pJoystickDevice, 3);
    ConfigureGamepadDevice(pContext->m_pJoystickDevice, pContext);
    return 0;
}
