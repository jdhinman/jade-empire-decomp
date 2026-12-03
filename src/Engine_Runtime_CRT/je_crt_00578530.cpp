// Function: je_crt_00578530
// Address:  0x00578530 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:09.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578530
/*
 * Notes:
 * sub_00578530 (0x00578530, Engine_Runtime_CRT.cpp) is a 130-byte __thiscall UI panel event/click handler (this in ECX, 2 stack arguments cleaned via ret 0x8: Control* control at [esp+4] and int clickCount at [esp+8]). It first guards on clickCount < 1 before inspecting control->m_nControlId at offset 0x1C4 via a 3-case switch (0xB0, 0xB2, 0xB4). Each case selects a corresponding tab/state ID (0xB5, 0xB7, 0xB9) into EDI and invokes a dedicated member update helper (0x00578100, 0x005782e0, or the third sibling). On valid cases it then calls the embedded widget at this+0xBB8 (0x005292f0) with the selected ID, updates the embedded widget at this+0xCE0 (0x00526b70) with a pointer to this->m_pSubData (offset 0x4F84) + 0x0C and flag 0, and finally calls the UI focus helper (0x0051d530) with &this->m_focusTarget (offset 0xBF0). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, the sparse 3-case switch compiles to a subtraction chain (sub 0xB0, sub 2, sub 2) with fall-through case 0xB4 reusing live ECX while jumped cases reload mov ecx, esi.
 */

#include "je_common.h"

struct Control {
    uint8_t pad00[0x1C4];
    int m_nControlId;
};

struct SubData {
    uint8_t pad00[0x0C];
    int m_nValue;
};

struct TabWidget {
    void SetActiveTab(int tabId);
};

struct TextWidget {
    void SetText(const void* textData, int flags);
};

struct Panel {
    uint8_t pad00[0xBB8];
    TabWidget m_tabWidget;
    uint8_t padBC0[0x37];
    uint8_t m_focusTarget;
    uint8_t padBF1[0xEF];
    TextWidget m_textWidget;
    uint8_t padCE1[0x42A3];
    SubData* m_pSubData;

    void UpdateTabA();
    void UpdateTabB();
    void UpdateTabC();
    void SetFocus(void* target);

    void sub_00578530(Control* control, int clickCount);
};

void Panel::sub_00578530(Control* control, int clickCount) {
    if (clickCount < 1) {
        return;
    }

    int tabId;
    switch (control->m_nControlId) {
        case 0xB0:
            tabId = 0xB5;
            UpdateTabA();
            break;
        case 0xB2:
            tabId = 0xB7;
            UpdateTabB();
            break;
        case 0xB4:
            tabId = 0xB9;
            UpdateTabC();
            break;
        default:
            return;
    }

    m_tabWidget.SetActiveTab(tabId);
    m_textWidget.SetText(&m_pSubData->m_nValue, 0);
    SetFocus(&m_focusTarget);
}
