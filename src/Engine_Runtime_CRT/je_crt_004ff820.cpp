// Function: je_crt_004ff820
// Address:  0x004ff820 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:48:17.707Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ff820
/*
 * Notes:
 * Role & Subsystem: Conditional sub-object teardown method in Engine_Runtime_CRT.cpp (VA 0x004FF820, 47 bytes), called from UI, animation, and runtime control paths (0x0046CDA0, 0x004AB050, 0x004F5E10, 0x00500B20, 0x00501000, 0x005011E0). Disables and deletes an owned polymorphic helper object when the caller passes the sentinel byte 0xFF.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, callee cleans 4 bytes via ret 4) with a single uint8_t parameter nMode at [esp+0x4] (accessed at [esp+0x8] after `push esi`). CGuiControl has a vtable at +0x00 with a virtual setter SetOverlayActive(int32_t) at vtable offset +0x08 (slot 2), and stores a polymorphic CGuiOverlay* pointer m_pOverlay at offset +0x40 whose vtable slot 0 is a virtual scalar deleting destructor.
 * 
 * Algorithm, Side Effects & Edge Cases: Checks that m_pOverlay (+0x40) is non-null and nMode == 0xFF; otherwise returns immediately without side effects. When both hold, invokes `this->SetOverlayActive(0)` via vtable+0x08, reloads m_pOverlay from [esi+0x40] (guarding against re-entrant nulling inside SetOverlayActive), invokes its virtual deleting destructor with flag 1 if still non-null, and clears m_pOverlay to 0.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 compares `[esi+0x40]` against 0 and `BYTE PTR [esp+0x8]` against `0xFF` directly in memory, reloads `[esi+0x40]` into ECX for C++ `delete m_pOverlay` (automatically emitting the null check and `push 1; call [edx]`), and writes 0 to `[esi+0x40]` before `pop esi; ret 4`.
 */

#include "je_common.h"

class CGuiOverlay {
public:
    virtual ~CGuiOverlay();
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void Slot1();
    virtual void SetOverlayActive(int32_t bActive);

    uint8_t m_pad04[0x3C];
    CGuiOverlay* m_pOverlay;

    void ClearOverlay(uint8_t nMode);
};

void CGuiControl::ClearOverlay(uint8_t nMode) {
    if (m_pOverlay != 0 && nMode == 0xFF) {
        SetOverlayActive(0);
        delete m_pOverlay;
        m_pOverlay = 0;
    }
}
