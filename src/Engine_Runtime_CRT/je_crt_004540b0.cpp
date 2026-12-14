// Function: je_crt_004540b0
// Address:  0x004540b0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:33:58.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004540b0
/*
 * Notes:
 * CGuiPanelBinding::CGuiPanelBinding is the default constructor of a polymorphic GUI panel-binding controller in Engine_Runtime_CRT.cpp (called from six panel setup sites including 0x00453850, 0x004ac1b0, 0x004f7300, 0x004f8aa0, 0x004f8ed0, and 0x004f9240). Adjacent methods (0x00454040 and 0x004540e0) bind named controls from a GUI panel into the controller's parallel control-pointer and control-name arrays.
 * 
 * Parameters and layout: uses __thiscall with the newly allocated CGuiPanelBinding pointer in ECX and zero stack arguments, returning this in EAX per the MSVC constructor ABI. Offset +0x00 holds the vtable pointer (0x006e685c); +0x04/+0x08/+0x0C store panel/owner/flags dwords; +0x10 stores bool m_bInitialized; +0x14 holds void** m_ppControls; +0x18 holds int32_t m_nControlCount; +0x1C/+0x20/+0x24 hold an auxiliary entry array triple (pointer, count, capacity); and +0x28 holds const char** m_ppControlNames.
 * 
 * Algorithm and invariants: installs the class vtable at +0x00 and zero-initializes all member fields in a straight-line sequence with no allocations or side effects, leaving the binding empty and uninitialized until control lookup runs.
 * 
 * Codegen: compiled as a 41-byte leaf __thiscall with zero stack frame and no callee-saved registers. MSVC 7.1 copies ECX into EAX for the return value, zeroes ECX via XOR ECX, ECX, writes the vtable pointer at [eax], and emits compact register-zero stores for all nine dwords and the final byte (cl) at [eax+0x10].
 */

#include "je_common.h"

class CGuiPanelBinding {
public:
    uint32_t m_pPanel;
    uint32_t m_pOwner;
    uint32_t m_nFlags;
    bool m_bInitialized;
    uint8_t m_pad11[3];
    void** m_ppControls;
    int32_t m_nControlCount;
    void* m_pEntryData;
    int32_t m_nEntryCount;
    int32_t m_nEntryCapacity;
    const char** m_ppControlNames;

    CGuiPanelBinding();
    virtual void Reset() {}
};

CGuiPanelBinding::CGuiPanelBinding() {
    m_pEntryData = 0;
    m_nEntryCount = 0;
    m_nEntryCapacity = 0;
    m_ppControls = 0;
    m_ppControlNames = 0;
    m_nControlCount = 0;
    m_pPanel = 0;
    m_pOwner = 0;
    m_nFlags = 0;
    m_bInitialized = false;
}
