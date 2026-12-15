// Function: je_game_00666920
// Address:  0x00666920 (384 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:40:46.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666920
/*
 * Notes:
 * Destructor for CInputManager (DirectInput 8 and controller subsystem teardown in BioWare_GameLogic.cpp).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CInputManager* instance.
 * - +0x04C0 m_pDirectInput (IDirectInput8A*), +0x04C4 m_pKeyboardDevice, +0x04C8 m_pMouseDevice, +0x04CC m_pGamepadDevice (IDirectInputDevice8A*).
 * - +0x04D0 m_aControllers[4]: four CInputController objects (stride 0x33A8 B; m_bConnected flag at +0x32F8 within each controller).
 * - +0xD37C m_nConnectedControllers (int), +0xD380 m_nControllerMask (uint32_t bitmask of active slots 0..3).
 * - +0xD6B4, +0xDC94, +0xE2AC, +0xE57C, +0xE734, +0xE940: six heap-backed input binding table subobjects destroyed via inline `delete[]`.
 * 
 * Algorithm & Side Effects:
 * - Loops over all 4 controller slots; for each connected controller, calls Disconnect(), decrements m_nConnectedControllers, and clears its bit in m_nControllerMask via XOR (`1 << i`).
 * - For each non-null DirectInput device (keyboard, mouse, gamepad), calls Unacquire() (vtable +0x20), Release() (vtable +0x08), and nulls the pointer; then releases and nulls m_pDirectInput.
 * - Under SEH unwind states 6 down to -1, frees the 6 binding table buffers in reverse order (batched `add esp, 0x18`) and tears down `m_aControllers[4]` via `__ehvec_dtor`.
 */

#include "je_common.h"

struct IDirectInputBase {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirectInputDeviceBase : public IDirectInputBase {
    virtual long __stdcall GetCapabilities(void*) = 0;
    virtual long __stdcall EnumObjects(void*, void*, unsigned long) = 0;
    virtual long __stdcall GetProperty(void*, void*) = 0;
    virtual long __stdcall SetProperty(void*, void*) = 0;
    virtual long __stdcall Acquire() = 0;
    virtual long __stdcall Unacquire() = 0;
};

class CInputController {
public:
    ~CInputController();
    void Disconnect();

    unsigned char m_pad0000[0x32f8];
    int m_bConnected;
    unsigned char m_pad32fc[0xac];
};

struct CInputBindingTable {
    unsigned char* m_pData;
    ~CInputBindingTable() {
        delete[] m_pData;
    }
};

class CInputManager {
public:
    ~CInputManager();

    unsigned char m_pad0000[0x4c0];
    IDirectInputBase* m_pDirectInput;
    IDirectInputDeviceBase* m_pKeyboardDevice;
    IDirectInputDeviceBase* m_pMouseDevice;
    IDirectInputDeviceBase* m_pGamepadDevice;
    CInputController m_aControllers[4];
    unsigned char m_padD370[0xc];
    int m_nConnectedControllers;
    unsigned int m_nControllerMask;
    unsigned char m_padD384[0x330];
    CInputBindingTable m_table0;
    unsigned char m_padD6B8[0x5dc];
    CInputBindingTable m_table1;
    unsigned char m_padDC98[0x614];
    CInputBindingTable m_table2;
    unsigned char m_padE2B0[0x2cc];
    CInputBindingTable m_table3;
    unsigned char m_padE580[0x1b4];
    CInputBindingTable m_table4;
    unsigned char m_padE738[0x208];
    CInputBindingTable m_table5;
};

CInputManager::~CInputManager() {
    for (int i = 0; i < 4; ++i) {
        if (m_aControllers[i].m_bConnected) {
            m_aControllers[i].Disconnect();
            --m_nConnectedControllers;
            m_nControllerMask ^= (1 << i);
        }
    }

    if (m_pKeyboardDevice) {
        m_pKeyboardDevice->Unacquire();
        m_pKeyboardDevice->Release();
        m_pKeyboardDevice = 0;
    }

    if (m_pMouseDevice) {
        m_pMouseDevice->Unacquire();
        m_pMouseDevice->Release();
        m_pMouseDevice = 0;
    }

    if (m_pGamepadDevice) {
        m_pGamepadDevice->Unacquire();
        m_pGamepadDevice->Release();
        m_pGamepadDevice = 0;
    }

    if (m_pDirectInput) {
        m_pDirectInput->Release();
        m_pDirectInput = 0;
    }
}
