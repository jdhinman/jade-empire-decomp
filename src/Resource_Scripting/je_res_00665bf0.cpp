// Function: je_res_00665bf0
// Address:  0x00665bf0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:09.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665bf0
/*
 * Notes:
 * Purpose: DirectInput LPDIENUMDEVICEOBJECTSCALLBACK (EnumObjects callback) that configures each enumerated device object's range to [-32767, 32767] and returns DIENUM_CONTINUE (1) to continue enumeration. Struct offsets: DIDEVICEOBJECTINSTANCE::dwType is read at +0x18 (following dwSize at +0x00, 16-byte guidType at +0x04, and dwOfs at +0x14). DIPROPRANGE occupies 0x18 (24) bytes on the stack: DIPROPHEADER at +0x00..+0x0f (dwSize=0x18 at +0x00, dwHeaderSize=0x10 at +0x04, dwObj=lpddoi->dwType at +0x08, dwHow=DIPH_BYID=2 at +0x0c), followed by lMin=-32767 (0xffff8001) at +0x10 and lMax=32767 (0x7fff) at +0x14. IDirectInputDevice8::SetProperty sits at vtable offset +0x18 (slot 6 after QueryInterface/AddRef/Release/GetCapabilities/EnumObjects/GetProperty) and receives DIPROP_RANGE (4) and &diprg.diph. ABI/codegen rationale: __stdcall with two 4-byte pointer arguments produces ret 0x8 and a 0x18-byte local frame. MSVC schedules the memory read lpddoi->dwType into ecx and stores it to [esp+0x8] prior to reusing ecx for lea ecx, [esp], pushing the three __stdcall arguments, and emitting the five constant field stores after the pushes. Edge cases: ignores the HRESULT returned by SetProperty, assumes non-null lpddoi and pvRef (IDirectInputDevice8*), and always returns 1 (DIENUM_CONTINUE).
 */

#include "je_common.h"

struct DIDEVICEOBJECTINSTANCE {
    uint32_t dwSize;
    uint8_t guidType[16];
    uint32_t dwOfs;
    uint32_t dwType;
};

struct DIPROPHEADER {
    uint32_t dwSize;
    uint32_t dwHeaderSize;
    uint32_t dwObj;
    uint32_t dwHow;
};

struct DIPROPRANGE {
    DIPROPHEADER diph;
    int32_t lMin;
    int32_t lMax;
};

struct IDirectInputDevice8 {
    virtual int32_t __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall GetCapabilities(void*) = 0;
    virtual int32_t __stdcall EnumObjects(void*, void*, uint32_t) = 0;
    virtual int32_t __stdcall GetProperty(const void*, DIPROPHEADER*) = 0;
    virtual int32_t __stdcall SetProperty(const void*, const DIPROPHEADER*) = 0;
};

int32_t __stdcall sub_00665bf0(const DIDEVICEOBJECTINSTANCE* lpddoi, void* pvRef) {
    IDirectInputDevice8* pDevice = static_cast<IDirectInputDevice8*>(pvRef);
    DIPROPRANGE diprg;
    diprg.diph.dwSize = sizeof(DIPROPRANGE);
    diprg.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    diprg.diph.dwObj = lpddoi->dwType;
    diprg.diph.dwHow = 2;
    diprg.lMin = -32767;
    diprg.lMax = 32767;
    pDevice->SetProperty(reinterpret_cast<const void*>(4), &diprg.diph);
    return 1;
}
