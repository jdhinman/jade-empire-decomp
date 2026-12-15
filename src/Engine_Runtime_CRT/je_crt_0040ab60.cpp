// Function: je_crt_0040ab60
// Address:  0x0040ab60 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:29:41.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040ab60
/*
 * Notes:
 * CGuiTextControl::CGuiTextControl (Engine_Runtime_CRT.cpp) is the default constructor for a derived GUI control class (type ID 3) that initializes its base control state, constructs an embedded timer/handle subobject at offset 0x88, and assigns the default foreground color from global data.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): Pointer to the uninitialized object (returned in EAX per C++ constructor ABI).
 *   - `0x00` (`uint32_t m_nControlType`): Zeroed by the inlined base constructor, then overwritten with `3`.
 *   - `0x04`, `0x08`, `0x60` (`int32_t`): Base control IDs and state fields initialized to `-1`.
 *   - `0x0c` (`uint32_t m_nFlags`): Base flags initialized to `0`.
 *   - `0x10..0x20` (`CGuiSubElement`): Embedded subobject initialized first (`m_nId = -1`, three dwords and one trailing byte zeroed).
 *   - `0x88..0x93` (`CGuiTimerHandle`): 12-byte member constructed via non-inlined call to `0x00653480`.
 *   - `0x94` (`uint32_t m_nColor`): Initialized from global `g_nDefaultGuiColor` (`0x0076c58c`, default `0x00fefef3`).
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` constructor saving `esi` for `this`, using `xor eax, eax` for zeros and `or ecx, -1` for `-1` before calling the member constructor at `esi + 0x88`. No SEH frame is emitted because the embedded subobjects have trivial destructors.
 */

#include "je_common.h"

struct CGuiSubElement {
    int32_t m_nId;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0c;
    uint8_t m_bActive;

    CGuiSubElement() {
        m_nId = -1;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0c = 0;
        m_bActive = 0;
    }
};

struct CGuiTimerHandle {
    uint32_t m_nStartTime;
    uint32_t m_nDuration;
    int32_t m_nTimerId;

    CGuiTimerHandle();
};

extern uint32_t g_nDefaultGuiColor;

class CGuiBaseControl {
public:
    uint32_t m_nControlType;
    int32_t m_nParentId;
    int32_t m_nControlId;
    uint32_t m_nFlags;
    CGuiSubElement m_subElement;
    uint8_t m_pad24[0x3c];
    int32_t m_nState;
    uint8_t m_pad64[0x24];

    CGuiBaseControl() {
        m_nParentId = -1;
        m_nControlId = -1;
        m_nState = -1;
        m_nControlType = 0;
        m_nFlags = 0;
    }
};

class CGuiTextControl : public CGuiBaseControl {
public:
    CGuiTimerHandle m_timer;
    uint32_t m_nColor;

    CGuiTextControl();
};

CGuiTextControl::CGuiTextControl() {
    m_nColor = g_nDefaultGuiColor;
    m_nControlType = 3;
}
