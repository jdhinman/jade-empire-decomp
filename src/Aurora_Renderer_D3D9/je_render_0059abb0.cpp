// Function: je_render_0059abb0
// Address:  0x0059abb0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:50:18.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059abb0
/*
 * Notes:
 * InvalidateAllDeviceResources() is a __cdecl free/static function in Aurora_Renderer_D3D9.cpp (VA 0x0059abb0, 70 B) within the D3D9 renderer subsystem. Called during device reset/loss (from 0x005e7400), it iterates over all registered D3D9 device resources and invalidates any currently active ones.
 * 
 * Globals & Key Offsets:
 * - g_DeviceResources (0x0076eca0): CExoArrayList-style container with CDeviceResource** m_pElements at 0x0076eca0 and int m_nCount at 0x0076eca4.
 * - CDeviceResource +0x2C: void* m_pHandle (underlying D3D9 resource pointer/handle).
 * - CDeviceResource +0xC0: uint8_t m_bCreated (non-zero when the resource currently holds a live device allocation).
 * - CDeviceResource vtable +0xDC (slot 55): virtual void OnLostDevice() — releases the underlying D3D9 object.
 * 
 * Algorithm & Edge Cases:
 * 1. If g_DeviceResources.m_nCount <= 0, returns immediately without pushing ESI.
 * 2. Otherwise iterates i from 0 to m_nCount - 1, reloading m_pElements and m_nCount each iteration (safe against list mutations during OnLostDevice callbacks).
 * 3. For each resource with m_bCreated != 0 and m_pHandle != NULL, invokes pRes->OnLostDevice() and clears pRes->m_bCreated = 0.
 * 
 * Codegen:
 * Compiled with MSVC 7.1 (/O2 /Oy /G7), the loop index lives in EDI, the current resource pointer in ESI, with `lea esp, [esp+0]` loop-head alignment and `add edi, 1` (/G7 tuning).
 */

#include "je_common.h"

class CDeviceResource {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual void VFunc36() = 0;
    virtual void VFunc37() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc41() = 0;
    virtual void VFunc42() = 0;
    virtual void VFunc43() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc45() = 0;
    virtual void VFunc46() = 0;
    virtual void VFunc47() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc49() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc51() = 0;
    virtual void VFunc52() = 0;
    virtual void VFunc53() = 0;
    virtual void VFunc54() = 0;
    virtual void OnLostDevice() = 0; // vtable + 0xDC (slot 55)

    uint8_t m_pad04[0x28];
    void* m_pHandle; // +0x2C
    uint8_t m_pad30[0x90];
    uint8_t m_bCreated; // +0xC0
};

struct CDeviceResourceList {
    CDeviceResource** m_pElements;
    int m_nCount;
};

extern CDeviceResourceList g_DeviceResources;

void InvalidateAllDeviceResources() {
    for (int i = 0; i < g_DeviceResources.m_nCount; ++i) {
        CDeviceResource* pRes = g_DeviceResources.m_pElements[i];
        if (pRes->m_bCreated != 0 && pRes->m_pHandle != 0) {
            pRes->OnLostDevice();
            pRes->m_bCreated = 0;
        }
    }
}
