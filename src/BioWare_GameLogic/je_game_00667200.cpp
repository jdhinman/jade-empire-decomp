// Function: je_game_00667200
// Address:  0x00667200 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:43:20.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667200
/*
 * Notes:
 * CDirectInputManager::CDirectInputManager() constructs the PC DirectInput8 input subsystem manager for Jade Empire (0x00667200, 532 bytes).
 * 
 * Sub-object Construction & EH State:
 * The constructor first initializes four embedded CGamepadState elements (0x33a8 bytes each at +0x4d0) via __ehvec_ctor, followed by six input binding map sub-objects at +0xd388, +0xd818, +0xddf8, +0xe410, +0xe6e0, and +0xe898. Because all seven sub-object groups carry non-trivial destructors, MSVC 7.1 emits a standard fs:[0] C++ EH unwind frame advancing unwind states 0 through 6.
 * 
 * DirectInput8 Device Initialization:
 * 1. Calls DirectInput8Create(GetModuleHandleA(NULL), 0x800, IID_IDirectInput8A, &m_pDirectInput, NULL) to obtain the root IDirectInput8 interface (+0x4c0).
 * 2. Creates the system keyboard device (+0x4c4), applies c_dfDIKeyboard via SetDataFormat, and zeroes the 256-byte m_aKeyState buffer at +0x000 (rep stosd of 0x40 dwords).
 * 3. Creates the system mouse device (+0x4c8), applies c_dfDIMouse, and queries DIPROP_GRANULARITY (property ID 3, DIPH_BYOFFSET=1, DIMOFS_Z=8) into a stack DIPROPDWORD struct; on SUCCEEDED(hr), stores prop.dwData into the global g_dwMouseWheelGranularity (0x00769d70).
 * 4. Resets state counters (+0x464, +0x468, +0x4bc), enumerates attached force-feedback gamepads (DIEDFL_ATTACHEDONLY | DIEDFL_FORCEFEEDBACK = 0x101), and falls back to all attached gamepads (0x1) if m_nGamepadCount remains zero. If no gamepads were found, resets m_nActiveGamepad (+0x4cc) to 0.
 * 5. Clears poll counters (+0xd37c, +0xd380), iterates over all 4 gamepad slots calling CGamepadState::Reset() and InitGamepad(0) for slot 0, and initializes tail device/flag fields (-1 at +0xd370/+0xd374; 0 at +0xeaa4/+0xeaa8).
 * 
 * Compiler Codegen Note:
 * Passing m_pMouse into an inlined static helper QueryWheelGranularity(IDirectInputDevice8*) reproduces MSVC 7.1's exact scheduling of the DIPROPDWORD header writes (dwSize/dwHeaderSize before vtable load, dwHow/dwObj after pushing GetProperty arguments).
 */

#include "je_common.h"

struct DIPROPHEADER {
    unsigned long dwSize;
    unsigned long dwHeaderSize;
    unsigned long dwObj;
    unsigned long dwHow;
};

struct DIPROPDWORD {
    DIPROPHEADER diph;
    unsigned long dwData;
};

struct IDirectInputDevice8 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCapabilities(void*) = 0;
    virtual long __stdcall EnumObjects(void*, void*, unsigned long) = 0;
    virtual long __stdcall GetProperty(const void* rguidProp, DIPROPHEADER* pdiph) = 0;
    virtual long __stdcall SetProperty(const void*, const DIPROPHEADER*) = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
    virtual long __stdcall GetDeviceState(unsigned long, void*) = 0;
    virtual long __stdcall GetDeviceData(unsigned long, void*, unsigned long*, unsigned long) = 0;
    virtual long __stdcall SetDataFormat(const void* lpdf) = 0;
};

struct IDirectInput8 {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateDevice(const void* rguid, IDirectInputDevice8** lplpDevice, void* pUnkOuter) = 0;
    virtual long __stdcall EnumDevices(unsigned long dwDevType, void* lpCallback, void* pvRef, unsigned long dwFlags) = 0;
};

extern "C" {
    __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* lpModuleName);
    long __stdcall DirectInput8Create(void* hinst, unsigned long dwVersion, const void* riidltf, void** ppvOut, void* punkOuter);
    int __stdcall EnumForceFeedbackGamepadsCallback(const void* lpddi, void* pvRef);
    int __stdcall EnumAttachedGamepadsCallback(const void* lpddi, void* pvRef);
}

extern const unsigned char g_IID_IDirectInput8A[16];
extern const unsigned char g_GUID_SysKeyboard[16];
extern const unsigned char g_GUID_SysMouse[16];
extern const unsigned char g_dfDIKeyboard[24];
extern const unsigned char g_dfDIMouse[24];
extern unsigned long g_dwMouseWheelGranularity;

class CGamepadState {
public:
    unsigned char m_data[0x33a8];
    CGamepadState();
    ~CGamepadState();
    void Reset();
};

class CInputBindingMapA {
public:
    unsigned char m_data[0x490];
    CInputBindingMapA();
    ~CInputBindingMapA();
};

class CInputBindingMapB {
public:
    unsigned char m_data[0x5e0];
    CInputBindingMapB();
    ~CInputBindingMapB();
};

class CInputBindingMapC {
public:
    unsigned char m_data[0x618];
    CInputBindingMapC();
    ~CInputBindingMapC();
};

class CInputBindingMapD {
public:
    unsigned char m_data[0x2d0];
    CInputBindingMapD();
    ~CInputBindingMapD();
};

class CInputBindingMapE {
public:
    unsigned char m_data[0x1b8];
    CInputBindingMapE();
    ~CInputBindingMapE();
};

class CInputBindingMapF {
public:
    unsigned char m_data[0x20c];
    CInputBindingMapF();
    ~CInputBindingMapF();
};

class CDirectInputManager {
public:
    unsigned char m_aKeyState[0x100];
    unsigned char m_pad100[0x364];
    int m_nState464;
    int m_nState468;
    unsigned char m_pad46c[0x50];
    int m_nGamepadCount;
    IDirectInput8* m_pDirectInput;
    IDirectInputDevice8* m_pKeyboard;
    IDirectInputDevice8* m_pMouse;
    int m_nActiveGamepad;
    CGamepadState m_aGamepads[4];
    int m_nLastDeviceA;
    int m_nLastDeviceB;
    int m_nPadD378;
    int m_nPollCounterA;
    int m_nPollCounterB;
    int m_nPadD384;
    CInputBindingMapA m_MapA;
    CInputBindingMapB m_MapB;
    CInputBindingMapC m_MapC;
    CInputBindingMapD m_MapD;
    CInputBindingMapE m_MapE;
    CInputBindingMapF m_MapF;
    int m_nTailFlagA;
    int m_nTailFlagB;

    CDirectInputManager();
    void InitGamepad(unsigned int nIndex);
    static __forceinline void QueryWheelGranularity(IDirectInputDevice8* pMouse) {
        DIPROPDWORD prop;
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwHow = 1;
        prop.diph.dwObj = 8;
        if (pMouse->GetProperty((const void*)3, &prop.diph) >= 0) {
            g_dwMouseWheelGranularity = prop.dwData;
        }
    }
};

CDirectInputManager::CDirectInputManager() {
    DirectInput8Create(GetModuleHandleA(NULL), 0x800, g_IID_IDirectInput8A, (void**)&m_pDirectInput, NULL);
    m_pDirectInput->CreateDevice(g_GUID_SysKeyboard, &m_pKeyboard, NULL);
    m_pKeyboard->SetDataFormat(g_dfDIKeyboard);
    memset(m_aKeyState, 0, sizeof(m_aKeyState));

    m_pDirectInput->CreateDevice(g_GUID_SysMouse, &m_pMouse, NULL);
    m_pMouse->SetDataFormat(g_dfDIMouse);

    QueryWheelGranularity(m_pMouse);

    m_nState468 = 0;
    m_nState464 = 0;
    m_nGamepadCount = 0;
    m_pDirectInput->EnumDevices(4, (void*)EnumForceFeedbackGamepadsCallback, this, 0x101);
    if (m_nGamepadCount == 0) {
        m_pDirectInput->EnumDevices(4, (void*)EnumAttachedGamepadsCallback, this, 1);
    }
    if (m_nGamepadCount <= 0) {
        m_nActiveGamepad = 0;
    }

    m_nPollCounterB = 0;
    m_nPollCounterA = 0;
    for (unsigned int i = 0; i < 4; ++i) {
        m_aGamepads[i].Reset();
        if ((1 << i) & 1) {
            InitGamepad(i);
        }
    }

    m_nLastDeviceA = -1;
    m_nLastDeviceB = -1;
    m_nTailFlagA = 0;
    m_nTailFlagB = 0;
}
