// Function: je_game_00666290
// Address:  0x00666290 (391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:24:41.640Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666290
/*
 * Notes:
 * Initializes one of four controller input slots in the DirectInput input manager and queries localized button/axis names when a joystick device is present (CInputManager::InitGamepadSlot, __thiscall, parameter int nSlotIndex, returns 1). Indexes m_aSlots[nSlotIndex] starting at offset +0x4d0 with stride 0x33a8 bytes. Always binds keyboard device/state pointers (+0x37c8/+0x37cc) and mouse device/state pointers (+0x37d0/+0x37d4). When m_nJoystickCount (+0x4bc) > 0, binds m_pJoyDevice (+0x4cc) and m_aJoyState (+0x46c), iterates all 44 object offsets in g_anGamepadObjectOffsets calling IDirectInputDevice8A::GetObjectInfo into a zeroed 0x13c-byte SDIDeviceObjectInstanceA buffer, copies tszName (+0x20) or "-" into m_aszButtonNames[i] (stride 0x104 at slot+0x648), and invokes m_cMapper.BindDefaultProfile(m_aDefaultProfile). Otherwise clears the joystick pointers to NULL. Finally sets bit (1 << nSlotIndex) in m_nActiveSlotMask (+0xd380), calls ResetVibration() and RefreshMapping(nSlotIndex, 0), increments m_nActiveSlotCount (+0xd37c), and returns 1. Compiler notes: MSVC 7.1 emits inline rep stosd (0x4f dwords) for memset, inline byte-copy loop for strcpy, and /GS stack cookie protection.
 */

#include <string.h>

struct SDIGuid {
    unsigned int m_nData1;
    unsigned short m_nData2;
    unsigned short m_nData3;
    unsigned char m_aData4[8];
};

struct SDIDeviceObjectInstanceA {
    unsigned int m_nSize;
    SDIGuid m_cGuidType;
    unsigned int m_nOfs;
    unsigned int m_nType;
    unsigned int m_nFlags;
    char m_szName[260];
    unsigned int m_nFFMaxForce;
    unsigned int m_nFFForceResolution;
    unsigned short m_nCollectionNumber;
    unsigned short m_nDesignatorIndex;
    unsigned short m_nUsagePage;
    unsigned short m_nUsage;
    unsigned int m_nDimension;
    unsigned short m_nExponent;
    unsigned short m_nReportId;
};

struct IDirectInputDevice8A {
    virtual int __stdcall QueryInterface();
    virtual int __stdcall AddRef();
    virtual int __stdcall Release();
    virtual int __stdcall GetCapabilities();
    virtual int __stdcall EnumObjects();
    virtual int __stdcall GetProperty();
    virtual int __stdcall SetProperty();
    virtual int __stdcall Acquire();
    virtual int __stdcall Unacquire();
    virtual int __stdcall GetDeviceState();
    virtual int __stdcall GetDeviceData();
    virtual int __stdcall SetDataFormat();
    virtual int __stdcall SetEventNotification();
    virtual int __stdcall SetCooperativeLevel();
    virtual int __stdcall GetObjectInfo(SDIDeviceObjectInstanceA* pInfo, unsigned int nObj, unsigned int nHow);
};

struct CGamepadMapper {
    int m_nPad00[22];

    void BindDefaultProfile(void* pProfile);
};

struct CGamepadSlot {
    int m_nPad00[22];
    CGamepadMapper m_cMapper;
    int m_nPadB0[358];
    char m_aszButtonNames[44][260];
    void* m_pKeyboardDevice;
    void* m_pKeyboardState;
    void* m_pMouseDevice;
    void* m_pMouseState;
    IDirectInputDevice8A* m_pJoyDevice;
    void* m_pJoyState;
    int m_nPad3310[38];

    void ResetVibration();
    void RefreshMapping(int nSlotIndex, int bForce);
};

extern unsigned int g_anGamepadObjectOffsets[44];

class CInputManager {
public:
    int m_nPad00[132];
    int m_aMouseState[79];
    int m_aDefaultProfile[72];
    int m_aJoyState[20];
    int m_nJoystickCount;
    int m_nPad4C0;
    void* m_pKeyboardDevice;
    void* m_pMouseDevice;
    IDirectInputDevice8A* m_pJoyDevice;
    CGamepadSlot m_aSlots[4];
    int m_nPadD370[3];
    int m_nActiveSlotCount;
    unsigned int m_nActiveSlotMask;

    int InitGamepadSlot(int nSlotIndex);
};

int CInputManager::InitGamepadSlot(int nSlotIndex) {
    m_aSlots[nSlotIndex].m_pKeyboardDevice = m_pKeyboardDevice;
    m_aSlots[nSlotIndex].m_pKeyboardState = this;
    m_aSlots[nSlotIndex].m_pMouseDevice = m_pMouseDevice;
    m_aSlots[nSlotIndex].m_pMouseState = m_aMouseState;
    if (m_nJoystickCount > 0) {
        m_aSlots[nSlotIndex].m_pJoyDevice = m_pJoyDevice;
        m_aSlots[nSlotIndex].m_pJoyState = m_aJoyState;
        for (int i = 0; i < 44; ++i) {
            SDIDeviceObjectInstanceA cObjInfo;
            memset(&cObjInfo, 0, sizeof(cObjInfo));
            cObjInfo.m_nSize = sizeof(cObjInfo);
            if (m_pJoyDevice->GetObjectInfo(&cObjInfo, g_anGamepadObjectOffsets[i], 1) >= 0) {
                strcpy(m_aSlots[nSlotIndex].m_aszButtonNames[i], cObjInfo.m_szName);
            } else {
                strcpy(m_aSlots[nSlotIndex].m_aszButtonNames[i], "-");
            }
        }
        m_aSlots[nSlotIndex].m_cMapper.BindDefaultProfile(m_aDefaultProfile);
    } else {
        m_aSlots[nSlotIndex].m_pJoyDevice = 0;
        m_aSlots[nSlotIndex].m_pJoyState = 0;
    }
    m_nActiveSlotMask |= (1 << nSlotIndex);
    m_aSlots[nSlotIndex].ResetVibration();
    m_aSlots[nSlotIndex].RefreshMapping(nSlotIndex, 0);
    ++m_nActiveSlotCount;
    return 1;
}
