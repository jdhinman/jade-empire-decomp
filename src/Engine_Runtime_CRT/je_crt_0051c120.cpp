// Function: je_crt_0051c120
// Address:  0x0051c120 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:24:09.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c120
/*
 * Notes:
 * CGuiMouseInput::DispatchMouseEvents (VA 0x0051c120, Engine_Runtime_CRT.cpp) polls buffered mouse button/movement transition flags and dispatches virtual input events to the attached listener, including a 250 ms multi-phase left-button double-click recognizer.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiMouseInput instance (no stack parameters).
 * - +0x08 (uint32_t m_dwLastClickTick): GetTickCount() timestamp of the most recent left-click transition.
 * - +0x0C (int32_t m_nDoubleClickPhase): double-click state counter (-1 = idle, incremented on left press/release, triggers double-click on reaching 3).
 * - +0x28 (IInputEventListener* m_pListener): callback target; vtable +0x18 OnMouseEvent(int32_t nEventCode, CGuiMouseInput* pInput).
 * - +0x2C (uint32_t m_nDownFlags) and +0x30 (uint32_t m_nUpFlags): button/motion bitmasks (0x20 = pointer moved, 0x10 = wheel/aux, 0x01 = left button, 0x04 = right button, 0x02 = middle button).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pListener is null; otherwise samples dwNow = KERNEL32!GetTickCount().
 * 2. Dispatches 0x21 on down-flag 0x20 (resetting m_nDoubleClickPhase to -1) and 0x22 on down-flag 0x10.
 * 3. Handles left-button mutually exclusively: down (0x01) fires 0x23, increments m_nDoubleClickPhase, and records dwNow; up (0x01) fires 0x24 and, if m_nDoubleClickPhase >= 0, records dwNow and increments the phase, firing double-click event 0x2A and resetting to -1 when phase reaches 3; otherwise resets phase to -1 if dwNow - m_dwLastClickTick > 250 (0xFA).
 * 4. Independently dispatches right button down/up (0x25 / 0x26 for bit 0x04) and middle button down/up (0x27 / 0x28 for bit 0x02).
 * 
 * Compiler Codegen Notes:
 * Assigning m_dwLastClickTick = dwNow before m_nDoubleClickPhase++ matches MSVC 7.1 (/O2 /G7) store scheduling between cmp eax, 3 and jne, yielding an exact 95/95 instruction match.
 */

#include "je_common.h"
#include <windows.h>

class CGuiMouseInput;

class IInputEventListener {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void OnMouseEvent(int32_t nEventCode, CGuiMouseInput* pInput);
};

class CGuiMouseInput {
public:
    uint8_t m_pad00[0x8];
    uint32_t m_dwLastClickTick;
    int32_t m_nDoubleClickPhase;
    uint8_t m_pad10[0x18];
    IInputEventListener* m_pListener;
    uint32_t m_nDownFlags;
    uint32_t m_nUpFlags;

    void DispatchMouseEvents();
};

void CGuiMouseInput::DispatchMouseEvents() {
    if (!m_pListener) {
        return;
    }

    uint32_t dwNow = GetTickCount();

    if (m_nDownFlags & 0x20) {
        m_pListener->OnMouseEvent(0x21, this);
        m_nDoubleClickPhase = -1;
    }
    if (m_nDownFlags & 0x10) {
        m_pListener->OnMouseEvent(0x22, this);
    }

    if (m_nDownFlags & 0x01) {
        m_pListener->OnMouseEvent(0x23, this);
        m_nDoubleClickPhase++;
        m_dwLastClickTick = dwNow;
    } else if (m_nUpFlags & 0x01) {
        m_pListener->OnMouseEvent(0x24, this);
        if (m_nDoubleClickPhase >= 0) {
            m_dwLastClickTick = dwNow;
            m_nDoubleClickPhase++;
            if (m_nDoubleClickPhase == 3) {
                m_pListener->OnMouseEvent(0x2A, this);
                m_nDoubleClickPhase = -1;
            }
        }
    } else if (m_nDoubleClickPhase >= 0 && (dwNow - m_dwLastClickTick) > 250) {
        m_nDoubleClickPhase = -1;
    }

    if (m_nDownFlags & 0x04) {
        m_pListener->OnMouseEvent(0x25, this);
    }
    if (m_nUpFlags & 0x04) {
        m_pListener->OnMouseEvent(0x26, this);
    }
    if (m_nDownFlags & 0x02) {
        m_pListener->OnMouseEvent(0x27, this);
    }
    if (m_nUpFlags & 0x02) {
        m_pListener->OnMouseEvent(0x28, this);
    }
}
