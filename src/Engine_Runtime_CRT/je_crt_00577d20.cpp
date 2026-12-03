// Function: je_crt_00577d20
// Address:  0x00577d20 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:57.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577d20
/*
 * Notes:
 * Purpose: Toggle handler in Engine_Runtime_CRT.cpp (VA 0x00577d20, 129 bytes), invoked by je_crt_005785c0. If the panel is not locked (m_isLocked != 1), it toggles m_toggleState between 1 and 0, updates an embedded label control with string reference 0x3aff (when switching 1->0) or 0x3a4a (when switching 0->1), and then pushes the corresponding value from an associated config object to an embedded display control.
 * Struct Layout (TogglePanel): +0x00d4 DisplayControl m_display (method je_crt_00523a40 taking value, 0); +0x0f98 LabelControl m_label (method je_crt_005292f0 taking strRef); +0x4f84 PanelConfig* m_config (+0x180 uint32_t m_modeOneValue, +0x184 uint32_t m_modeZeroValue); +0x4f88 int32_t m_toggleState; +0x4f8c int32_t m_isLocked.
 * Calling Convention: 32-bit x86 __thiscall (this in ECX, 0 stack args, callee preserves ESI). Subobject callees je_crt_005292f0 (1 stack arg) and je_crt_00523a40 (2 stack args) also use __thiscall.
 * VC7.1 Codegen Idioms: MSVC .NET 2003 (/O2 /Oy) caches this in ESI, tail-merges the common lea ecx,[esi+0xf98]; call sequence across the if/else-if branches, keeps the local PanelConfig* in EAX across the jne branch, evaluates the ternary value into EAX prior to pushing 0x0, and tail-duplicates the final SetValue + epilogue.
 */

#include "je_common.h"

struct LabelControl {
    void SetStrRef(uint32_t strRef);
};

struct DisplayControl {
    void SetValue(uint32_t value, uint32_t flags);
};

struct PanelConfig {
    uint8_t pad00[0x180];
    uint32_t m_modeOneValue;
    uint32_t m_modeZeroValue;
};

struct TogglePanel {
    uint8_t pad00[0xd4];
    DisplayControl m_display;
    uint8_t padD5[0xf98 - 0xd5];
    LabelControl m_label;
    uint8_t padF99[0x4f84 - 0xf99];
    PanelConfig* m_config;
    int32_t m_toggleState;
    int32_t m_isLocked;
};

void __fastcall sub_00577d20(TogglePanel* panel) {
    if (panel->m_isLocked == 1) {
        return;
    }

    int32_t state = panel->m_toggleState;
    if (state == 1) {
        panel->m_toggleState = 0;
        panel->m_label.SetStrRef(0x3aff);
    } else if (state == 0) {
        panel->m_toggleState = 1;
        panel->m_label.SetStrRef(0x3a4a);
    }

    PanelConfig* config = panel->m_config;
    uint32_t value = (panel->m_toggleState == 1)
        ? config->m_modeOneValue
        : config->m_modeZeroValue;
    panel->m_display.SetValue(value, 0);
}
